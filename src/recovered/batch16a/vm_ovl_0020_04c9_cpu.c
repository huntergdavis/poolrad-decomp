#include "poolrad/batch16a_vm.h"

/* OVL_0020_04C9: canonical_seg=0x0020 entry=0x04C9 reachable_end=0x083C (883 code B, 1101 bound B) */
pr_vm_status pr_vm_body_ovl_0020_04c9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x04C9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x04CAu; break;
        case 0x04CAu:
            vm->cpu.ip = 0x04CAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84D5u), (uint8_t)(0x00u));
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FFu), (uint8_t)(0x01u));
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Bu), (uint8_t)(0x00u));
            pc = 0x04DEu; break;
        case 0x04DEu:
            vm->cpu.ip = 0x04DEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x04E1u; break;
        case 0x04E1u:
            vm->cpu.ip = 0x04E1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x04E5u; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x04EBu; break;
        case 0x04EBu:
            vm->cpu.ip = 0x04EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x04EEu; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x04F1u; break;
        case 0x04F1u:
            vm->cpu.ip = 0x04F1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0527u : 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x04F6u; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            pc = pr_cc_e(&vm->cpu) ? 0x0527u : 0x0502u; break;
        case 0x0502u:
            vm->cpu.ip = 0x0502u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0505u; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x050Bu; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0512u : 0x050Du; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Bu), (uint8_t)(0x01u));
            pc = 0x0512u; break;
        case 0x0512u:
            vm->cpu.ip = 0x0512u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0525u; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            pc = 0x04EBu; break;
        case 0x0527u:
            vm->cpu.ip = 0x0527u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x052Cu; break;
        case 0x052Cu:
            vm->cpu.ip = 0x052Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0533u : 0x052Eu; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FFu), (uint8_t)(0x00u));
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DAu), (uint8_t)(0x00u));
            pc = 0x0538u; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0542u; break;
        case 0x0542u:
            vm->cpu.ip = 0x0542u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0545u; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x054Au; break;
        case 0x054Au:
            vm->cpu.ip = 0x054Au;
            pc = pr_cc_e(&vm->cpu) ? 0x054Fu : 0x054Cu; break;
        case 0x054Cu:
            vm->cpu.ip = 0x054Cu;
            pc = 0x0776u; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0552u; break;
        case 0x0552u:
            vm->cpu.ip = 0x0552u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0555u; break;
        case 0x0555u:
            vm->cpu.ip = 0x0555u;
            pc = pr_cc_ne(&vm->cpu) ? 0x055Au : 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            pc = 0x0604u; break;
        case 0x055Au:
            vm->cpu.ip = 0x055Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x055Du; break;
        case 0x055Du:
            vm->cpu.ip = 0x055Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pc = pr_cc_ne(&vm->cpu) ? 0x056Cu : 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pc = 0x0604u; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            pc = pr_cc_e(&vm->cpu) ? 0x0599u : 0x0577u; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0580u; break;
        case 0x0580u:
            vm->cpu.ip = 0x0580u;
            pc = pr_cc_e(&vm->cpu) ? 0x0599u : 0x0582u; break;
        case 0x0582u:
            vm->cpu.ip = 0x0582u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x058Bu; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0599u : 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x05CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0001u); }
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05B4u : 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x059Cu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05A2u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05B4u : 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x05ADu; break;
        case 0x05ADu:
            vm->cpu.ip = 0x05ADu;
            pc = pr_cc_ae(&vm->cpu) ? 0x05B4u : 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FFu), (uint8_t)(0x00u));
            pc = 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x05B7u; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            pc = pr_cc_e(&vm->cpu) ? 0x05CAu : 0x05BFu; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05D4u : 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DAu), (uint8_t)(0x01u));
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Bu), (uint8_t)(0x00u));
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x05D7u; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05DDu; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            pc = pr_cc_e(&vm->cpu) ? 0x05EAu : 0x05DFu; break;
        case 0x05DFu:
            vm->cpu.ip = 0x05DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x05E8u; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05EEu : 0x05EAu; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0601u; break;
        case 0x0601u:
            vm->cpu.ip = 0x0601u;
            pc = 0x054Fu; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84DAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0609u; break;
        case 0x0609u:
            vm->cpu.ip = 0x0609u;
            pc = pr_cc_e(&vm->cpu) ? 0x0620u : 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            vm->cpu.di = (uint16_t)(0x84D6u);
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0611u; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            st = pr_vm_call_near(vm, 0x0614u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84D8u)));
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84D6u)));
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x061Du; break;
        case 0x061Du:
            vm->cpu.ip = 0x061Du;
            st = pr_vm_call_near(vm, 0x0620u, 0x0355u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0623u; break;
        case 0x0623u:
            vm->cpu.ip = 0x0623u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0627u; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pc = pr_cc_e(&vm->cpu) ? 0x0637u : 0x0634u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            pc = 0x0707u; break;
        case 0x0637u:
            vm->cpu.ip = 0x0637u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0642u : 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            pc = 0x0705u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0645u; break;
        case 0x0645u:
            vm->cpu.ip = 0x0645u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0654u : 0x0651u; break;
        case 0x0651u:
            vm->cpu.ip = 0x0651u;
            pc = 0x0705u; break;
        case 0x0654u:
            vm->cpu.ip = 0x0654u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x443Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06ADu : 0x065Bu; break;
        case 0x065Bu:
            vm->cpu.ip = 0x065Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu))));
            pc = 0x0663u; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x0665u; break;
        case 0x0665u:
            vm->cpu.ip = 0x0665u;
            pc = pr_cc_ne(&vm->cpu) ? 0x067Bu : 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x066Au; break;
        case 0x066Au:
            vm->cpu.ip = 0x066Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x00u));
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x0679u; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            pc = 0x06ABu; break;
        case 0x067Bu:
            vm->cpu.ip = 0x067Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x067Du; break;
        case 0x067Du:
            vm->cpu.ip = 0x067Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x068Au : 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x04u));
            pc = 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pc = 0x06ABu; break;
        case 0x068Au:
            vm->cpu.ip = 0x068Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06ABu : 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pc = pr_cc_be(&vm->cpu) ? 0x06ABu : 0x0699u; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x069Cu; break;
        case 0x069Cu:
            vm->cpu.ip = 0x069Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x00u));
            pc = 0x06A2u; break;
        case 0x06A2u:
            vm->cpu.ip = 0x06A2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            pc = 0x06EFu; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x058Eu), (uint16_t)(0x0081u));
            pc = 0x06B8u; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06BBu; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06D7u : 0x06C3u; break;
        case 0x06C3u:
            vm->cpu.ip = 0x06C3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06C6u; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x00u));
            pc = 0x06CCu; break;
        case 0x06CCu:
            vm->cpu.ip = 0x06CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x06D5u; break;
        case 0x06D5u:
            vm->cpu.ip = 0x06D5u;
            pc = 0x06EFu; break;
        case 0x06D7u:
            vm->cpu.ip = 0x06D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06DAu; break;
        case 0x06DAu:
            vm->cpu.ip = 0x06DAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x06E0u; break;
        case 0x06E0u:
            vm->cpu.ip = 0x06E0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x06E4u; break;
        case 0x06E4u:
            vm->cpu.ip = 0x06E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E7u; break;
        case 0x06E7u:
            vm->cpu.ip = 0x06E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06EAu; break;
        case 0x06EAu:
            vm->cpu.ip = 0x06EAu;
            st = pr_vm_call_far(vm, 0x06EFu, 0x0078u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x06FCu; break;
        case 0x06FCu:
            vm->cpu.ip = 0x06FCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x06FFu; break;
        case 0x06FFu:
            vm->cpu.ip = 0x06FFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0702u; break;
        case 0x0702u:
            vm->cpu.ip = 0x0702u;
            pc = 0x0637u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            pc = 0x0773u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x070Au; break;
        case 0x070Au:
            vm->cpu.ip = 0x070Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0711u; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0714u; break;
        case 0x0714u:
            vm->cpu.ip = 0x0714u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x0718u; break;
        case 0x0718u:
            vm->cpu.ip = 0x0718u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x071Bu; break;
        case 0x071Bu:
            vm->cpu.ip = 0x071Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0768u : 0x0720u; break;
        case 0x0720u:
            vm->cpu.ip = 0x0720u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0768u : 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x072Eu; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0733u; break;
        case 0x0733u:
            vm->cpu.ip = 0x0733u;
            pc = pr_cc_e(&vm->cpu) ? 0x074Fu : 0x0735u; break;
        case 0x0735u:
            vm->cpu.ip = 0x0735u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0738u; break;
        case 0x0738u:
            vm->cpu.ip = 0x0738u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0744u; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0745u; break;
        case 0x0745u:
            vm->cpu.ip = 0x0745u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0748u; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            st = pr_vm_call_far(vm, 0x074Du, 0x0078u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x074Du:
            vm->cpu.ip = 0x074Du;
            pc = 0x0753u; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0753u; break;
        case 0x0753u:
            vm->cpu.ip = 0x0753u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0756u; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x0760u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0763u; break;
        case 0x0763u:
            vm->cpu.ip = 0x0763u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0766u; break;
        case 0x0766u:
            vm->cpu.ip = 0x0766u;
            pc = 0x0718u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x076Cu; break;
        case 0x076Cu:
            vm->cpu.ip = 0x076Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x076Eu; break;
        case 0x076Eu:
            vm->cpu.ip = 0x076Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x0773u; break;
        case 0x0773u:
            vm->cpu.ip = 0x0773u;
            pc = 0x0838u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x077Du; break;
        case 0x077Du:
            vm->cpu.ip = 0x077Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0783u; break;
        case 0x0783u:
            vm->cpu.ip = 0x0783u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0789u; break;
        case 0x0789u:
            vm->cpu.ip = 0x0789u;
            pc = pr_cc_e(&vm->cpu) ? 0x07DBu : 0x078Bu; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x078Eu; break;
        case 0x078Eu:
            vm->cpu.ip = 0x078Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0794u; break;
        case 0x0794u:
            vm->cpu.ip = 0x0794u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07C6u : 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x079Fu; break;
        case 0x079Fu:
            vm->cpu.ip = 0x079Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x07C6u : 0x07A1u; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x07AAu; break;
        case 0x07AAu:
            vm->cpu.ip = 0x07AAu;
            pc = pr_cc_e(&vm->cpu) ? 0x07C6u : 0x07ACu; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DAu), (uint8_t)(0x01u));
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            vm->cpu.di = (uint16_t)(0x84D6u);
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x07B5u; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            st = pr_vm_call_near(vm, 0x07BAu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84D8u)));
            pc = 0x07BEu; break;
        case 0x07BEu:
            vm->cpu.ip = 0x07BEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84D6u)));
            pc = 0x07C2u; break;
        case 0x07C2u:
            vm->cpu.ip = 0x07C2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07C3u; break;
        case 0x07C3u:
            vm->cpu.ip = 0x07C3u;
            st = pr_vm_call_near(vm, 0x07C6u, 0x0355u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07C9u; break;
        case 0x07C9u:
            vm->cpu.ip = 0x07C9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x07D6u; break;
        case 0x07D6u:
            vm->cpu.ip = 0x07D6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x07D9u; break;
        case 0x07D9u:
            vm->cpu.ip = 0x07D9u;
            pc = 0x0783u; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x07E8u; break;
        case 0x07E8u:
            vm->cpu.ip = 0x07E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07EBu; break;
        case 0x07EBu:
            vm->cpu.ip = 0x07EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x07EEu; break;
        case 0x07EEu:
            vm->cpu.ip = 0x07EEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0838u : 0x07F0u; break;
        case 0x07F0u:
            vm->cpu.ip = 0x07F0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07F3u; break;
        case 0x07F3u:
            vm->cpu.ip = 0x07F3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pc = pr_cc_e(&vm->cpu) ? 0x0806u : 0x07FBu; break;
        case 0x07FBu:
            vm->cpu.ip = 0x07FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07FEu; break;
        case 0x07FEu:
            vm->cpu.ip = 0x07FEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0804u; break;
        case 0x0804u:
            vm->cpu.ip = 0x0804u;
            pc = pr_cc_ne(&vm->cpu) ? 0x080Fu : 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0812u; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0818u; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0823u : 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x081Du; break;
        case 0x081Du:
            vm->cpu.ip = 0x081Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x04u));
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0826u; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x082Bu; break;
        case 0x082Bu:
            vm->cpu.ip = 0x082Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pc = 0x07E8u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x083Au; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x083Bu; break;
        case 0x083Bu:
            vm->cpu.ip = 0x083Bu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_04c9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0020_04c9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
