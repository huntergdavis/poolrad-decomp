#include "poolrad/batch16a_vm.h"

/* OVL_002F_031A: canonical_seg=0x002F entry=0x031A reachable_end=0x05F9 (735 code B, 844 bound B) */
pr_vm_status pr_vm_body_ovl_002f_031a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x031Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x031Bu; break;
        case 0x031Bu:
            vm->cpu.ip = 0x031Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x031Du; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0020u));
            pc = 0x0320u; break;
        case 0x0320u:
            vm->cpu.ip = 0x0320u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0329u; break;
        case 0x0329u:
            vm->cpu.ip = 0x0329u;
            pc = pr_cc_ne(&vm->cpu) ? 0x032Eu : 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pc = 0x05E5u; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0336u; break;
        case 0x0336u:
            vm->cpu.ip = 0x0336u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x033Au; break;
        case 0x033Au:
            vm->cpu.ip = 0x033Au;
            pc = pr_cc_be(&vm->cpu) ? 0x037Bu : 0x033Cu; break;
        case 0x033Cu:
            vm->cpu.ip = 0x033Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x033Fu; break;
        case 0x033Fu:
            vm->cpu.ip = 0x033Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0344u; break;
        case 0x0344u:
            vm->cpu.ip = 0x0344u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0347u; break;
        case 0x0347u:
            vm->cpu.ip = 0x0347u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0352u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x035Au; break;
        case 0x035Au:
            vm->cpu.ip = 0x035Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x035Cu; break;
        case 0x035Cu:
            vm->cpu.ip = 0x035Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x035Fu; break;
        case 0x035Fu:
            vm->cpu.ip = 0x035Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0360u; break;
        case 0x0360u:
            vm->cpu.ip = 0x0360u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0364u; break;
        case 0x0364u:
            vm->cpu.ip = 0x0364u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0365u; break;
        case 0x0365u:
            vm->cpu.ip = 0x0365u;
            st = pr_vm_call_far(vm, 0x036Au, 0x0096u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x036Au:
            vm->cpu.ip = 0x036Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0370u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            st = pr_vm_call_far(vm, 0x0375u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0375u:
            vm->cpu.ip = 0x0375u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pc = 0x05E3u; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0383u; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            pc = pr_cc_e(&vm->cpu) ? 0x0388u : 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            pc = 0x05E3u; break;
        case 0x0388u:
            vm->cpu.ip = 0x0388u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0392u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0394u; break;
        case 0x0394u:
            vm->cpu.ip = 0x0394u;
            st = pr_vm_call_near(vm, 0x0397u, 0x0666u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x03B0u : 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03A4u; break;
        case 0x03A4u:
            vm->cpu.ip = 0x03A4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x03A7u; break;
        case 0x03A7u:
            vm->cpu.ip = 0x03A7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03A9u; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            st = pr_vm_call_near(vm, 0x03ADu, 0x09DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            pc = 0x05BEu; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x03B2u; break;
        case 0x03B2u:
            vm->cpu.ip = 0x03B2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03D7u : 0x03B4u; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03B8u; break;
        case 0x03B8u:
            vm->cpu.ip = 0x03B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03B9u; break;
        case 0x03B9u:
            vm->cpu.ip = 0x03B9u;
            st = pr_vm_call_far(vm, 0x03BEu, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            st = pr_vm_call_far(vm, 0x03C9u, 0x0068u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03C9u:
            vm->cpu.ip = 0x03C9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x03D4u : 0x03CFu; break;
        case 0x03CFu:
            vm->cpu.ip = 0x03CFu;
            st = pr_vm_call_far(vm, 0x03D4u, 0x00BAu, 0x2B88u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03D4u:
            vm->cpu.ip = 0x03D4u;
            pc = 0x05BEu; break;
        case 0x03D7u:
            vm->cpu.ip = 0x03D7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03FCu : 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x03E3u; break;
        case 0x03E3u:
            vm->cpu.ip = 0x03E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03E4u; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x03E6u; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03E7u; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03E9u; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03EAu; break;
        case 0x03EAu:
            vm->cpu.ip = 0x03EAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03EEu; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03EFu; break;
        case 0x03EFu:
            vm->cpu.ip = 0x03EFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x03F2u; break;
        case 0x03F2u:
            vm->cpu.ip = 0x03F2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            st = pr_vm_call_far(vm, 0x03F9u, 0x0068u, 0x0075u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pc = 0x05BEu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x55u);
            pc = 0x03FEu; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0423u : 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0403u; break;
        case 0x0403u:
            vm->cpu.ip = 0x0403u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0404u; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            st = pr_vm_call_far(vm, 0x040Au, 0x0085u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x040Du; break;
        case 0x040Du:
            vm->cpu.ip = 0x040Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            st = pr_vm_call_far(vm, 0x0415u, 0x0068u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0420u : 0x041Bu; break;
        case 0x041Bu:
            vm->cpu.ip = 0x041Bu;
            st = pr_vm_call_far(vm, 0x0420u, 0x00BAu, 0x2B88u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            pc = 0x05BEu; break;
        case 0x0423u:
            vm->cpu.ip = 0x0423u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x43u);
            pc = 0x0425u; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            pc = pr_cc_ne(&vm->cpu) ? 0x043Au : 0x0427u; break;
        case 0x0427u:
            vm->cpu.ip = 0x0427u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0429u; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x042Au; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x042Cu; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x042Du; break;
        case 0x042Du:
            vm->cpu.ip = 0x042Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0431u; break;
        case 0x0431u:
            vm->cpu.ip = 0x0431u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0432u; break;
        case 0x0432u:
            vm->cpu.ip = 0x0432u;
            st = pr_vm_call_far(vm, 0x0437u, 0x0068u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0437u:
            vm->cpu.ip = 0x0437u;
            pc = 0x05BEu; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x043Cu; break;
        case 0x043Cu:
            vm->cpu.ip = 0x043Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x045Au : 0x043Eu; break;
        case 0x043Eu:
            vm->cpu.ip = 0x043Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0441u; break;
        case 0x0441u:
            vm->cpu.ip = 0x0441u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            st = pr_vm_call_far(vm, 0x0449u, 0x0068u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x044Fu; break;
        case 0x044Fu:
            vm->cpu.ip = 0x044Fu;
            st = pr_vm_call_far(vm, 0x0454u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0454u:
            vm->cpu.ip = 0x0454u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            pc = 0x05BEu; break;
        case 0x045Au:
            vm->cpu.ip = 0x045Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x51u);
            pc = 0x045Cu; break;
        case 0x045Cu:
            vm->cpu.ip = 0x045Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x048Du : 0x045Eu; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0461u; break;
        case 0x0461u:
            vm->cpu.ip = 0x0461u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0465u; break;
        case 0x0465u:
            vm->cpu.ip = 0x0465u;
            st = pr_vm_call_near(vm, 0x0468u, 0x122Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            st = pr_vm_call_far(vm, 0x046Du, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            st = pr_vm_call_far(vm, 0x0472u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0472u:
            vm->cpu.ip = 0x0472u;
            vm->cpu.ax = (uint16_t)(0x00C8u);
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0476u; break;
        case 0x0476u:
            vm->cpu.ip = 0x0476u;
            st = pr_vm_call_far(vm, 0x047Bu, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x047Bu:
            vm->cpu.ip = 0x047Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0482u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            st = pr_vm_call_far(vm, 0x048Au, 0x0038u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x048Au:
            vm->cpu.ip = 0x048Au;
            pc = 0x05BEu; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x04A3u : 0x0491u; break;
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0497u; break;
        case 0x0497u:
            vm->cpu.ip = 0x0497u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x049Au; break;
        case 0x049Au:
            vm->cpu.ip = 0x049Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x049Bu; break;
        case 0x049Bu:
            vm->cpu.ip = 0x049Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x049Cu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x049Du; break;
        case 0x049Du:
            vm->cpu.ip = 0x049Du;
            st = pr_vm_call_near(vm, 0x04A0u, 0x0E45u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A0u:
            vm->cpu.ip = 0x04A0u;
            pc = 0x05BEu; break;
        case 0x04A3u:
            vm->cpu.ip = 0x04A3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04E8u : 0x04A7u; break;
        case 0x04A7u:
            vm->cpu.ip = 0x04A7u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6E30u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04ACu; break;
        case 0x04ACu:
            vm->cpu.ip = 0x04ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04AEu; break;
        case 0x04AEu:
            vm->cpu.ip = 0x04AEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x04B1u : 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6E30u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04B4u; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6E30u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pc = pr_cc_e(&vm->cpu) ? 0x04D1u : 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x04BEu; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04BFu; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C0u; break;
        case 0x04C0u:
            vm->cpu.ip = 0x04C0u;
            vm->cpu.di = (uint16_t)(0x02F5u);
            pc = 0x04C3u; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04C4u; break;
        case 0x04C4u:
            vm->cpu.ip = 0x04C4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            st = pr_vm_call_far(vm, 0x04CAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04CAu:
            vm->cpu.ip = 0x04CAu;
            st = pr_vm_call_far(vm, 0x04CFu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pc = 0x04E5u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            vm->cpu.di = (uint16_t)(0x02FEu);
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04DAu; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            st = pr_vm_call_far(vm, 0x04E0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04E0u:
            vm->cpu.ip = 0x04E0u;
            st = pr_vm_call_far(vm, 0x04E5u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            pc = 0x05BEu; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x20u);
            pc = 0x04EAu; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x052Du : 0x04ECu; break;
        case 0x04ECu:
            vm->cpu.ip = 0x04ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x04EFu; break;
        case 0x04EFu:
            vm->cpu.ip = 0x04EFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x04F6u; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x04F9u; break;
        case 0x04F9u:
            vm->cpu.ip = 0x04F9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x04FCu; break;
        case 0x04FCu:
            vm->cpu.ip = 0x04FCu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pc = pr_cc_e(&vm->cpu) ? 0x052Au : 0x0501u; break;
        case 0x0501u:
            vm->cpu.ip = 0x0501u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x050Au; break;
        case 0x050Au:
            vm->cpu.ip = 0x050Au;
            pc = pr_cc_ae(&vm->cpu) ? 0x0515u : 0x050Cu; break;
        case 0x050Cu:
            vm->cpu.ip = 0x050Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x050Fu; break;
        case 0x050Fu:
            vm->cpu.ip = 0x050Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Fu), (uint8_t)(0x00u));
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0518u; break;
        case 0x0518u:
            vm->cpu.ip = 0x0518u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x051Du; break;
        case 0x051Du:
            vm->cpu.ip = 0x051Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0525u; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pc = 0x04F9u; break;
        case 0x052Au:
            vm->cpu.ip = 0x052Au;
            pc = 0x05BEu; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x052Fu; break;
        case 0x052Fu:
            vm->cpu.ip = 0x052Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0586u : 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0534u; break;
        case 0x0534u:
            vm->cpu.ip = 0x0534u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x14u));
            pc = 0x053Eu; break;
        case 0x053Eu:
            vm->cpu.ip = 0x053Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0545u; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0548u; break;
        case 0x0548u:
            vm->cpu.ip = 0x0548u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x054Eu; break;
        case 0x054Eu:
            vm->cpu.ip = 0x054Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0551u; break;
        case 0x0551u:
            vm->cpu.ip = 0x0551u;
            pc = pr_cc_e(&vm->cpu) ? 0x0572u : 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0556u; break;
        case 0x0556u:
            vm->cpu.ip = 0x0556u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x055Au; break;
        case 0x055Au:
            vm->cpu.ip = 0x055Au;
            st = pr_vm_call_near(vm, 0x055Du, 0x122Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x055Du:
            vm->cpu.ip = 0x055Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0560u; break;
        case 0x0560u:
            vm->cpu.ip = 0x0560u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0565u; break;
        case 0x0565u:
            vm->cpu.ip = 0x0565u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x056Du; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0570u; break;
        case 0x0570u:
            vm->cpu.ip = 0x0570u;
            pc = 0x054Bu; break;
        case 0x0572u:
            vm->cpu.ip = 0x0572u;
            st = pr_vm_call_far(vm, 0x0577u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            vm->cpu.ax = (uint16_t)(0x00C8u);
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x057Bu; break;
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            st = pr_vm_call_far(vm, 0x0580u, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0580u:
            vm->cpu.ip = 0x0580u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0584u; break;
        case 0x0584u:
            vm->cpu.ip = 0x0584u;
            pc = 0x05BEu; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Du);
            pc = 0x0588u; break;
        case 0x0588u:
            vm->cpu.ip = 0x0588u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05BEu : 0x058Au; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            st = pr_vm_call_far(vm, 0x058Fu, 0x0068u, 0x0098u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pc = pr_cc_e(&vm->cpu) ? 0x05AAu : 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x059Bu; break;
        case 0x059Bu:
            vm->cpu.ip = 0x059Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x059Cu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x059Eu; break;
        case 0x059Eu:
            vm->cpu.ip = 0x059Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            st = pr_vm_call_far(vm, 0x05A4u, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pc = 0x05BEu; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE0u));
            pc = 0x05ADu; break;
        case 0x05ADu:
            vm->cpu.ip = 0x05ADu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            vm->cpu.di = (uint16_t)(0x0308u);
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            st = pr_vm_call_far(vm, 0x05B9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            st = pr_vm_call_far(vm, 0x05BEu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05E0u : 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            st = pr_vm_call_far(vm, 0x05D5u, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05D5u:
            vm->cpu.ip = 0x05D5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05D8u; break;
        case 0x05D8u:
            vm->cpu.ip = 0x05D8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05DBu; break;
        case 0x05DBu:
            vm->cpu.ip = 0x05DBu;
            st = pr_vm_call_far(vm, 0x05E0u, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            pc = 0x037Fu; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            pc = 0x05F3u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05E8u; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05EBu; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            st = pr_vm_call_far(vm, 0x05F0u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05F0u:
            vm->cpu.ip = 0x05F0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_031a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x002Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_002f_031a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
