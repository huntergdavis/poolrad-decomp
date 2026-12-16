#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C6_052B: canonical_seg=0x03C6 entry=0x052B reachable_end=0x06E9 (446 code B, 446 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_052b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x052Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x052Bu:
            vm->cpu.ip = 0x052Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x052Cu; break;
        case 0x052Cu:
            vm->cpu.ip = 0x052Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x052Eu; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0575u : 0x0537u; break;
        case 0x0537u:
            vm->cpu.ip = 0x0537u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            pr_vm_cbw(vm);
            pc = 0x0540u; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0542u; break;
        case 0x0542u:
            vm->cpu.ip = 0x0542u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0545u; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            pr_vm_cbw(vm);
            pc = 0x0546u; break;
        case 0x0546u:
            vm->cpu.ip = 0x0546u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0548u; break;
        case 0x0548u:
            vm->cpu.ip = 0x0548u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_cbw(vm);
            pc = 0x0554u; break;
        case 0x0554u:
            vm->cpu.ip = 0x0554u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0556u; break;
        case 0x0556u:
            vm->cpu.ip = 0x0556u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pr_vm_cbw(vm);
            pc = 0x055Au; break;
        case 0x055Au:
            vm->cpu.ip = 0x055Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x055Cu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x055Fu; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0563u; break;
        case 0x0563u:
            vm->cpu.ip = 0x0563u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0566u; break;
        case 0x0566u:
            vm->cpu.ip = 0x0566u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0x0006u));
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x056Bu; break;
        case 0x056Bu:
            vm->cpu.ip = 0x056Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0570u; break;
        case 0x0570u:
            vm->cpu.ip = 0x0570u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0572u; break;
        case 0x0572u:
            vm->cpu.ip = 0x0572u;
            st = pr_vm_call_near(vm, 0x0575u, 0x04BEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0579u; break;
        case 0x0579u:
            vm->cpu.ip = 0x0579u;
            pc = pr_cc_a(&vm->cpu) ? 0x057Eu : 0x057Bu; break;
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            pc = 0x068Du; break;
        case 0x057Eu:
            vm->cpu.ip = 0x057Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0583u; break;
        case 0x0583u:
            vm->cpu.ip = 0x0583u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x604Au))));
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6092u))));
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x059Au; break;
        case 0x059Au:
            vm->cpu.ip = 0x059Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x059Eu; break;
        case 0x059Eu:
            vm->cpu.ip = 0x059Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x05A2u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            pr_vm_cbw(vm);
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05A5u; break;
        case 0x05A5u:
            vm->cpu.ip = 0x05A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pr_vm_cbw(vm);
            pc = 0x05A9u; break;
        case 0x05A9u:
            vm->cpu.ip = 0x05A9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x05B6u; break;
        case 0x05B6u:
            vm->cpu.ip = 0x05B6u;
            pr_vm_cbw(vm);
            pc = 0x05B7u; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x05BCu; break;
        case 0x05BCu:
            vm->cpu.ip = 0x05BCu;
            pr_vm_cbw(vm);
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x05BFu; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x05C5u; break;
        case 0x05C5u:
            vm->cpu.ip = 0x05C5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05C9u; break;
        case 0x05C9u:
            vm->cpu.ip = 0x05C9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x05CBu; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au))));
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x05D8u; break;
        case 0x05D8u:
            vm->cpu.ip = 0x05D8u;
            pc = 0x05DDu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05DDu; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x05E4u; break;
        case 0x05E4u:
            vm->cpu.ip = 0x05E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E5u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x05E8u; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05EAu; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05EFu; break;
        case 0x05EFu:
            vm->cpu.ip = 0x05EFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05F0u; break;
        case 0x05F0u:
            vm->cpu.ip = 0x05F0u;
            st = pr_vm_call_near(vm, 0x05F3u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05FAu : 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            pc = 0x0682u; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x05FDu; break;
        case 0x05FDu:
            vm->cpu.ip = 0x05FDu;
            pr_vm_cbw(vm);
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pr_vm_cbw(vm);
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0607u; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            pr_vm_cbw(vm);
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x060Du; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            pr_vm_cbw(vm);
            pc = 0x0611u; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0613u; break;
        case 0x0613u:
            vm->cpu.ip = 0x0613u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0614u; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            st = pr_vm_call_near(vm, 0x0618u, 0x06E9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0682u : 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x061Fu; break;
        case 0x061Fu:
            vm->cpu.ip = 0x061Fu;
            pr_vm_cbw(vm);
            pc = 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0625u; break;
        case 0x0625u:
            vm->cpu.ip = 0x0625u;
            pr_vm_cbw(vm);
            pc = 0x0626u; break;
        case 0x0626u:
            vm->cpu.ip = 0x0626u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0628u; break;
        case 0x0628u:
            vm->cpu.ip = 0x0628u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x062Cu; break;
        case 0x062Cu:
            vm->cpu.ip = 0x062Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x062Eu; break;
        case 0x062Eu:
            vm->cpu.ip = 0x062Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_vm_cbw(vm);
            pc = 0x0633u; break;
        case 0x0633u:
            vm->cpu.ip = 0x0633u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0635u; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            pr_vm_cbw(vm);
            pc = 0x0639u; break;
        case 0x0639u:
            vm->cpu.ip = 0x0639u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x063Bu; break;
        case 0x063Bu:
            vm->cpu.ip = 0x063Bu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x0641u; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0645u; break;
        case 0x0645u:
            vm->cpu.ip = 0x0645u;
            pr_vm_cbw(vm);
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0648u; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            pr_vm_cbw(vm);
            pc = 0x064Cu; break;
        case 0x064Cu:
            vm->cpu.ip = 0x064Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0650u; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            pr_vm_cbw(vm);
            pc = 0x0654u; break;
        case 0x0654u:
            vm->cpu.ip = 0x0654u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            pr_vm_cbw(vm);
            pc = 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x065Cu; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x065Fu; break;
        case 0x065Fu:
            vm->cpu.ip = 0x065Fu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0665u; break;
        case 0x0665u:
            vm->cpu.ip = 0x0665u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x066Du; break;
        case 0x066Du:
            vm->cpu.ip = 0x066Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0675u; break;
        case 0x0675u:
            vm->cpu.ip = 0x0675u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2747u))));
            pc = 0x0679u; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x067Au; break;
        case 0x067Au:
            vm->cpu.ip = 0x067Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x067Cu; break;
        case 0x067Cu:
            vm->cpu.ip = 0x067Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x067Du; break;
        case 0x067Du:
            vm->cpu.ip = 0x067Du;
            st = pr_vm_call_far(vm, 0x0682u, 0x03E9u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            pc = pr_cc_e(&vm->cpu) ? 0x068Bu : 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pc = 0x05DAu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pc = 0x06E3u; break;
        case 0x068Du:
            vm->cpu.ip = 0x068Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0690u; break;
        case 0x0690u:
            vm->cpu.ip = 0x0690u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0695u; break;
        case 0x0695u:
            vm->cpu.ip = 0x0695u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0696u; break;
        case 0x0696u:
            vm->cpu.ip = 0x0696u;
            st = pr_vm_call_near(vm, 0x0699u, 0x06E9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x06E3u : 0x069Du; break;
        case 0x069Du:
            vm->cpu.ip = 0x069Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            pr_vm_cbw(vm);
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x06A7u; break;
        case 0x06A7u:
            vm->cpu.ip = 0x06A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A8u; break;
        case 0x06A8u:
            vm->cpu.ip = 0x06A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            pr_vm_cbw(vm);
            pc = 0x06ACu; break;
        case 0x06ACu:
            vm->cpu.ip = 0x06ACu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x06AEu; break;
        case 0x06AEu:
            vm->cpu.ip = 0x06AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x06B0u; break;
        case 0x06B0u:
            vm->cpu.ip = 0x06B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B3u; break;
        case 0x06B3u:
            vm->cpu.ip = 0x06B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            pr_vm_cbw(vm);
            pc = 0x06B7u; break;
        case 0x06B7u:
            vm->cpu.ip = 0x06B7u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x06B9u; break;
        case 0x06B9u:
            vm->cpu.ip = 0x06B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pr_vm_cbw(vm);
            pc = 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x06C2u; break;
        case 0x06C2u:
            vm->cpu.ip = 0x06C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x06C6u; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x06C8u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x06CEu; break;
        case 0x06CEu:
            vm->cpu.ip = 0x06CEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06D0u; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x06D2u; break;
        case 0x06D2u:
            vm->cpu.ip = 0x06D2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x06D4u; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2747u))));
            pc = 0x06DAu; break;
        case 0x06DAu:
            vm->cpu.ip = 0x06DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DBu; break;
        case 0x06DBu:
            vm->cpu.ip = 0x06DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DEu; break;
        case 0x06DEu:
            vm->cpu.ip = 0x06DEu;
            st = pr_vm_call_far(vm, 0x06E3u, 0x03E9u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x06E5u; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_052b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_052b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
