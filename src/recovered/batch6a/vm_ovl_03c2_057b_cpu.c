#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C2_057B: canonical_seg=0x03C2 entry=0x057B reachable_end=0x0909 (910 code B, 910 bound B) */
pr_vm_status pr_vm_body_ovl_03c2_057b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x057Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x057Cu; break;
        case 0x057Cu:
            vm->cpu.ip = 0x057Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x057Eu; break;
        case 0x057Eu:
            vm->cpu.ip = 0x057Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pc = pr_cc_l(&vm->cpu) ? 0x05B1u : 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x31u); }
            pc = 0x058Bu; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            pc = pr_cc_g(&vm->cpu) ? 0x05B1u : 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pc = pr_cc_l(&vm->cpu) ? 0x05B1u : 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x18u); }
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pc = pr_cc_g(&vm->cpu) ? 0x05B1u : 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            pc = pr_cc_l(&vm->cpu) ? 0x05B1u : 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x31u); }
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pc = pr_cc_g(&vm->cpu) ? 0x05B1u : 0x05A5u; break;
        case 0x05A5u:
            vm->cpu.ip = 0x05A5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05A9u; break;
        case 0x05A9u:
            vm->cpu.ip = 0x05A9u;
            pc = pr_cc_l(&vm->cpu) ? 0x05B1u : 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x18u); }
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            pc = pr_cc_le(&vm->cpu) ? 0x05B8u : 0x05B1u; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x05B5u; break;
        case 0x05B5u:
            vm->cpu.ip = 0x05B5u;
            pc = 0x0900u; break;
        case 0x05B8u:
            vm->cpu.ip = 0x05B8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x05BCu; break;
        case 0x05BCu:
            vm->cpu.ip = 0x05BCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x05C2u : 0x05BEu; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u), (uint8_t)(0x08u));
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
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pr_vm_cbw(vm);
            pc = 0x05CEu; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x05D3u; break;
        case 0x05D3u:
            vm->cpu.ip = 0x05D3u;
            pr_vm_cbw(vm);
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x05D6u; break;
        case 0x05D6u:
            vm->cpu.ip = 0x05D6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05DEu; break;
        case 0x05DEu:
            vm->cpu.ip = 0x05DEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x05E4u; break;
        case 0x05E4u:
            vm->cpu.ip = 0x05E4u;
            pr_vm_cbw(vm);
            pc = 0x05E5u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05E7u; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x05EAu; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            pr_vm_cbw(vm);
            pc = 0x05EBu; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05F0u; break;
        case 0x05F0u:
            vm->cpu.ip = 0x05F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0600u : 0x05F8u; break;
        case 0x05F8u:
            vm->cpu.ip = 0x05F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0610u : 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0617u : 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0617u : 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0614u; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pc = 0x0900u; break;
        case 0x0617u:
            vm->cpu.ip = 0x0617u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0676u : 0x061Eu; break;
        case 0x061Eu:
            vm->cpu.ip = 0x061Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0621u; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0624u; break;
        case 0x0624u:
            vm->cpu.ip = 0x0624u;
            pc = pr_cc_l(&vm->cpu) ? 0x0644u : 0x0626u; break;
        case 0x0626u:
            vm->cpu.ip = 0x0626u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0629u; break;
        case 0x0629u:
            vm->cpu.ip = 0x0629u;
            pr_vm_cbw(vm);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x062Cu; break;
        case 0x062Cu:
            vm->cpu.ip = 0x062Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            pr_vm_cbw(vm);
            pc = 0x0630u; break;
        case 0x0630u:
            vm->cpu.ip = 0x0630u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0635u; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            pr_vm_cbw(vm);
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x063Cu; break;
        case 0x063Cu:
            vm->cpu.ip = 0x063Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            pr_vm_cbw(vm);
            pc = 0x0640u; break;
        case 0x0640u:
            vm->cpu.ip = 0x0640u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            pc = pr_cc_le(&vm->cpu) ? 0x066Eu : 0x0644u; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0647u; break;
        case 0x0647u:
            vm->cpu.ip = 0x0647u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            pc = pr_cc_g(&vm->cpu) ? 0x066Au : 0x064Cu; break;
        case 0x064Cu:
            vm->cpu.ip = 0x064Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pr_vm_cbw(vm);
            pc = 0x0650u; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            pr_vm_cbw(vm);
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0658u; break;
        case 0x0658u:
            vm->cpu.ip = 0x0658u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x065Bu; break;
        case 0x065Bu:
            vm->cpu.ip = 0x065Bu;
            pr_vm_cbw(vm);
            pc = 0x065Cu; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0660u; break;
        case 0x0660u:
            vm->cpu.ip = 0x0660u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0662u; break;
        case 0x0662u:
            vm->cpu.ip = 0x0662u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0665u; break;
        case 0x0665u:
            vm->cpu.ip = 0x0665u;
            pr_vm_cbw(vm);
            pc = 0x0666u; break;
        case 0x0666u:
            vm->cpu.ip = 0x0666u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0668u; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            pc = pr_cc_le(&vm->cpu) ? 0x066Eu : 0x066Au; break;
        case 0x066Au:
            vm->cpu.ip = 0x066Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            pc = 0x0670u; break;
        case 0x066Eu:
            vm->cpu.ip = 0x066Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pc = 0x0900u; break;
        case 0x0676u:
            vm->cpu.ip = 0x0676u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0678u; break;
        case 0x0678u:
            vm->cpu.ip = 0x0678u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06D2u : 0x067Au; break;
        case 0x067Au:
            vm->cpu.ip = 0x067Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x067Du; break;
        case 0x067Du:
            vm->cpu.ip = 0x067Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0680u; break;
        case 0x0680u:
            vm->cpu.ip = 0x0680u;
            pc = pr_cc_l(&vm->cpu) ? 0x06A0u : 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0685u; break;
        case 0x0685u:
            vm->cpu.ip = 0x0685u;
            pr_vm_cbw(vm);
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_cbw(vm);
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            pr_vm_cbw(vm);
            pc = 0x0692u; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0696u; break;
        case 0x0696u:
            vm->cpu.ip = 0x0696u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            pr_vm_cbw(vm);
            pc = 0x069Cu; break;
        case 0x069Cu:
            vm->cpu.ip = 0x069Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pc = pr_cc_le(&vm->cpu) ? 0x06CAu : 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            pr_vm_cbw(vm);
            pc = 0x06A4u; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x06A6u; break;
        case 0x06A6u:
            vm->cpu.ip = 0x06A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            pr_vm_cbw(vm);
            pc = 0x06AAu; break;
        case 0x06AAu:
            vm->cpu.ip = 0x06AAu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x06ACu; break;
        case 0x06ACu:
            vm->cpu.ip = 0x06ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x06AFu; break;
        case 0x06AFu:
            vm->cpu.ip = 0x06AFu;
            pr_vm_cbw(vm);
            pc = 0x06B0u; break;
        case 0x06B0u:
            vm->cpu.ip = 0x06B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x06B4u; break;
        case 0x06B4u:
            vm->cpu.ip = 0x06B4u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x06B9u; break;
        case 0x06B9u:
            vm->cpu.ip = 0x06B9u;
            pr_vm_cbw(vm);
            pc = 0x06BAu; break;
        case 0x06BAu:
            vm->cpu.ip = 0x06BAu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pc = pr_cc_l(&vm->cpu) ? 0x06C6u : 0x06BEu; break;
        case 0x06BEu:
            vm->cpu.ip = 0x06BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x06C4u; break;
        case 0x06C4u:
            vm->cpu.ip = 0x06C4u;
            pc = pr_cc_le(&vm->cpu) ? 0x06CAu : 0x06C6u; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06C8u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            pc = 0x06CCu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x06CCu; break;
        case 0x06CCu:
            vm->cpu.ip = 0x06CCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pc = 0x0900u; break;
        case 0x06D2u:
            vm->cpu.ip = 0x06D2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x06D4u; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x072Eu : 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            pr_vm_cbw(vm);
            pc = 0x06DAu; break;
        case 0x06DAu:
            vm->cpu.ip = 0x06DAu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x06DFu; break;
        case 0x06DFu:
            vm->cpu.ip = 0x06DFu;
            pr_vm_cbw(vm);
            pc = 0x06E0u; break;
        case 0x06E0u:
            vm->cpu.ip = 0x06E0u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x06E2u; break;
        case 0x06E2u:
            vm->cpu.ip = 0x06E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x06E5u; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            pr_vm_cbw(vm);
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x06E8u; break;
        case 0x06E8u:
            vm->cpu.ip = 0x06E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x06EAu; break;
        case 0x06EAu:
            vm->cpu.ip = 0x06EAu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x06ECu; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            pr_vm_cbw(vm);
            pc = 0x06F0u; break;
        case 0x06F0u:
            vm->cpu.ip = 0x06F0u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pc = pr_cc_l(&vm->cpu) ? 0x06FCu : 0x06F4u; break;
        case 0x06F4u:
            vm->cpu.ip = 0x06F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x06FAu; break;
        case 0x06FAu:
            vm->cpu.ip = 0x06FAu;
            pc = pr_cc_le(&vm->cpu) ? 0x0726u : 0x06FCu; break;
        case 0x06FCu:
            vm->cpu.ip = 0x06FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x06FFu; break;
        case 0x06FFu:
            vm->cpu.ip = 0x06FFu;
            pr_vm_cbw(vm);
            pc = 0x0700u; break;
        case 0x0700u:
            vm->cpu.ip = 0x0700u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0702u; break;
        case 0x0702u:
            vm->cpu.ip = 0x0702u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            pr_vm_cbw(vm);
            pc = 0x0706u; break;
        case 0x0706u:
            vm->cpu.ip = 0x0706u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0708u; break;
        case 0x0708u:
            vm->cpu.ip = 0x0708u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pr_vm_cbw(vm);
            pc = 0x070Cu; break;
        case 0x070Cu:
            vm->cpu.ip = 0x070Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0710u; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0712u; break;
        case 0x0712u:
            vm->cpu.ip = 0x0712u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            pr_vm_cbw(vm);
            pc = 0x0716u; break;
        case 0x0716u:
            vm->cpu.ip = 0x0716u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0718u; break;
        case 0x0718u:
            vm->cpu.ip = 0x0718u;
            pc = pr_cc_l(&vm->cpu) ? 0x0722u : 0x071Au; break;
        case 0x071Au:
            vm->cpu.ip = 0x071Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x071Du; break;
        case 0x071Du:
            vm->cpu.ip = 0x071Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x0720u; break;
        case 0x0720u:
            vm->cpu.ip = 0x0720u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0726u : 0x0722u; break;
        case 0x0722u:
            vm->cpu.ip = 0x0722u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            pc = 0x0728u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0728u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x072Bu; break;
        case 0x072Bu:
            vm->cpu.ip = 0x072Bu;
            pc = 0x0900u; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x0730u; break;
        case 0x0730u:
            vm->cpu.ip = 0x0730u;
            pc = pr_cc_ne(&vm->cpu) ? 0x078Au : 0x0732u; break;
        case 0x0732u:
            vm->cpu.ip = 0x0732u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0735u; break;
        case 0x0735u:
            vm->cpu.ip = 0x0735u;
            pr_vm_cbw(vm);
            pc = 0x0736u; break;
        case 0x0736u:
            vm->cpu.ip = 0x0736u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0738u; break;
        case 0x0738u:
            vm->cpu.ip = 0x0738u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_cbw(vm);
            pc = 0x073Cu; break;
        case 0x073Cu:
            vm->cpu.ip = 0x073Cu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0741u; break;
        case 0x0741u:
            vm->cpu.ip = 0x0741u;
            pr_vm_cbw(vm);
            pc = 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0744u; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0746u; break;
        case 0x0746u:
            vm->cpu.ip = 0x0746u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0748u; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x074Bu; break;
        case 0x074Bu:
            vm->cpu.ip = 0x074Bu;
            pr_vm_cbw(vm);
            pc = 0x074Cu; break;
        case 0x074Cu:
            vm->cpu.ip = 0x074Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x074Eu; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            pc = pr_cc_l(&vm->cpu) ? 0x0758u : 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0753u; break;
        case 0x0753u:
            vm->cpu.ip = 0x0753u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x0756u; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0782u : 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            pc = pr_cc_l(&vm->cpu) ? 0x077Eu : 0x0760u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0763u; break;
        case 0x0763u:
            vm->cpu.ip = 0x0763u;
            pr_vm_cbw(vm);
            pc = 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0766u; break;
        case 0x0766u:
            vm->cpu.ip = 0x0766u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0769u; break;
        case 0x0769u:
            vm->cpu.ip = 0x0769u;
            pr_vm_cbw(vm);
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x076Cu; break;
        case 0x076Cu:
            vm->cpu.ip = 0x076Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            pr_vm_cbw(vm);
            pc = 0x0770u; break;
        case 0x0770u:
            vm->cpu.ip = 0x0770u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0774u; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0776u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            pr_vm_cbw(vm);
            pc = 0x077Au; break;
        case 0x077Au:
            vm->cpu.ip = 0x077Au;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0782u : 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            pc = 0x0784u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0784u; break;
        case 0x0784u:
            vm->cpu.ip = 0x0784u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0787u; break;
        case 0x0787u:
            vm->cpu.ip = 0x0787u;
            pc = 0x0900u; break;
        case 0x078Au:
            vm->cpu.ip = 0x078Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x07E6u : 0x078Eu; break;
        case 0x078Eu:
            vm->cpu.ip = 0x078Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0791u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0794u; break;
        case 0x0794u:
            vm->cpu.ip = 0x0794u;
            pc = pr_cc_l(&vm->cpu) ? 0x07B4u : 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            pr_vm_cbw(vm);
            pc = 0x079Au; break;
        case 0x079Au:
            vm->cpu.ip = 0x079Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x079Cu; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x079Fu; break;
        case 0x079Fu:
            vm->cpu.ip = 0x079Fu;
            pr_vm_cbw(vm);
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07A2u; break;
        case 0x07A2u:
            vm->cpu.ip = 0x07A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x07A5u; break;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            pr_vm_cbw(vm);
            pc = 0x07A6u; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07A8u; break;
        case 0x07A8u:
            vm->cpu.ip = 0x07A8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x07AAu; break;
        case 0x07AAu:
            vm->cpu.ip = 0x07AAu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07ACu; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_cbw(vm);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pc = pr_cc_ge(&vm->cpu) ? 0x07DEu : 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x07BAu; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pc = pr_cc_g(&vm->cpu) ? 0x07DAu : 0x07BCu; break;
        case 0x07BCu:
            vm->cpu.ip = 0x07BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x07BFu; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            pr_vm_cbw(vm);
            pc = 0x07C0u; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x07C2u; break;
        case 0x07C2u:
            vm->cpu.ip = 0x07C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x07C5u; break;
        case 0x07C5u:
            vm->cpu.ip = 0x07C5u;
            pr_vm_cbw(vm);
            pc = 0x07C6u; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07C8u; break;
        case 0x07C8u:
            vm->cpu.ip = 0x07C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x07CBu; break;
        case 0x07CBu:
            vm->cpu.ip = 0x07CBu;
            pr_vm_cbw(vm);
            pc = 0x07CCu; break;
        case 0x07CCu:
            vm->cpu.ip = 0x07CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x07D0u; break;
        case 0x07D0u:
            vm->cpu.ip = 0x07D0u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07D2u; break;
        case 0x07D2u:
            vm->cpu.ip = 0x07D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x07D5u; break;
        case 0x07D5u:
            vm->cpu.ip = 0x07D5u;
            pr_vm_cbw(vm);
            pc = 0x07D6u; break;
        case 0x07D6u:
            vm->cpu.ip = 0x07D6u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x07D8u; break;
        case 0x07D8u:
            vm->cpu.ip = 0x07D8u;
            pc = pr_cc_ge(&vm->cpu) ? 0x07DEu : 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x07DCu; break;
        case 0x07DCu:
            vm->cpu.ip = 0x07DCu;
            pc = 0x07E0u; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            pc = 0x0900u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x07E8u; break;
        case 0x07E8u:
            vm->cpu.ip = 0x07E8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0842u : 0x07EAu; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x07F0u; break;
        case 0x07F0u:
            vm->cpu.ip = 0x07F0u;
            pc = pr_cc_g(&vm->cpu) ? 0x0810u : 0x07F2u; break;
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_vm_cbw(vm);
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x07F8u; break;
        case 0x07F8u:
            vm->cpu.ip = 0x07F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x07FBu; break;
        case 0x07FBu:
            vm->cpu.ip = 0x07FBu;
            pr_vm_cbw(vm);
            pc = 0x07FCu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07FEu; break;
        case 0x07FEu:
            vm->cpu.ip = 0x07FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0801u; break;
        case 0x0801u:
            vm->cpu.ip = 0x0801u;
            pr_vm_cbw(vm);
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0804u; break;
        case 0x0804u:
            vm->cpu.ip = 0x0804u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x080Bu; break;
        case 0x080Bu:
            vm->cpu.ip = 0x080Bu;
            pr_vm_cbw(vm);
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            pc = pr_cc_ge(&vm->cpu) ? 0x083Au : 0x0810u; break;
        case 0x0810u:
            vm->cpu.ip = 0x0810u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            pr_vm_cbw(vm);
            pc = 0x0814u; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0816u; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            pr_vm_cbw(vm);
            pc = 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            pr_vm_cbw(vm);
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0822u; break;
        case 0x0822u:
            vm->cpu.ip = 0x0822u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0826u; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0829u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            pr_vm_cbw(vm);
            pc = 0x082Au; break;
        case 0x082Au:
            vm->cpu.ip = 0x082Au;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x082Cu; break;
        case 0x082Cu:
            vm->cpu.ip = 0x082Cu;
            pc = pr_cc_g(&vm->cpu) ? 0x0836u : 0x082Eu; break;
        case 0x082Eu:
            vm->cpu.ip = 0x082Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0831u; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x0834u; break;
        case 0x0834u:
            vm->cpu.ip = 0x0834u;
            pc = pr_cc_ge(&vm->cpu) ? 0x083Au : 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            pc = 0x083Cu; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x083Cu; break;
        case 0x083Cu:
            vm->cpu.ip = 0x083Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            pc = 0x0900u; break;
        case 0x0842u:
            vm->cpu.ip = 0x0842u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x0844u; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            pc = pr_cc_ne(&vm->cpu) ? 0x089Du : 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            pr_vm_cbw(vm);
            pc = 0x084Au; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x084Cu; break;
        case 0x084Cu:
            vm->cpu.ip = 0x084Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x084Fu; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            pr_vm_cbw(vm);
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0855u; break;
        case 0x0855u:
            vm->cpu.ip = 0x0855u;
            pr_vm_cbw(vm);
            pc = 0x0856u; break;
        case 0x0856u:
            vm->cpu.ip = 0x0856u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0858u; break;
        case 0x0858u:
            vm->cpu.ip = 0x0858u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x085Au; break;
        case 0x085Au:
            vm->cpu.ip = 0x085Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x085Cu; break;
        case 0x085Cu:
            vm->cpu.ip = 0x085Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x085Fu; break;
        case 0x085Fu:
            vm->cpu.ip = 0x085Fu;
            pr_vm_cbw(vm);
            pc = 0x0860u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0862u; break;
        case 0x0862u:
            vm->cpu.ip = 0x0862u;
            pc = pr_cc_g(&vm->cpu) ? 0x086Cu : 0x0864u; break;
        case 0x0864u:
            vm->cpu.ip = 0x0864u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0867u; break;
        case 0x0867u:
            vm->cpu.ip = 0x0867u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x086Au; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            pc = pr_cc_ge(&vm->cpu) ? 0x0896u : 0x086Cu; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x086Fu; break;
        case 0x086Fu:
            vm->cpu.ip = 0x086Fu;
            pr_vm_cbw(vm);
            pc = 0x0870u; break;
        case 0x0870u:
            vm->cpu.ip = 0x0870u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0875u; break;
        case 0x0875u:
            vm->cpu.ip = 0x0875u;
            pr_vm_cbw(vm);
            pc = 0x0876u; break;
        case 0x0876u:
            vm->cpu.ip = 0x0876u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0878u; break;
        case 0x0878u:
            vm->cpu.ip = 0x0878u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            pr_vm_cbw(vm);
            pc = 0x087Cu; break;
        case 0x087Cu:
            vm->cpu.ip = 0x087Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x087Eu; break;
        case 0x087Eu:
            vm->cpu.ip = 0x087Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0880u; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0885u; break;
        case 0x0885u:
            vm->cpu.ip = 0x0885u;
            pr_vm_cbw(vm);
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            pc = pr_cc_g(&vm->cpu) ? 0x0892u : 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x088Du; break;
        case 0x088Du:
            vm->cpu.ip = 0x088Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            pc = pr_cc_le(&vm->cpu) ? 0x0896u : 0x0892u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0894u; break;
        case 0x0894u:
            vm->cpu.ip = 0x0894u;
            pc = 0x0898u; break;
        case 0x0896u:
            vm->cpu.ip = 0x0896u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0898u; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x089Bu; break;
        case 0x089Bu:
            vm->cpu.ip = 0x089Bu;
            pc = 0x0900u; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x08F8u : 0x08A1u; break;
        case 0x08A1u:
            vm->cpu.ip = 0x08A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x08A4u; break;
        case 0x08A4u:
            vm->cpu.ip = 0x08A4u;
            pr_vm_cbw(vm);
            pc = 0x08A5u; break;
        case 0x08A5u:
            vm->cpu.ip = 0x08A5u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x08AAu; break;
        case 0x08AAu:
            vm->cpu.ip = 0x08AAu;
            pr_vm_cbw(vm);
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x08ADu; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x08B0u; break;
        case 0x08B0u:
            vm->cpu.ip = 0x08B0u;
            pr_vm_cbw(vm);
            pc = 0x08B1u; break;
        case 0x08B1u:
            vm->cpu.ip = 0x08B1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x08BAu; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            pr_vm_cbw(vm);
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            pc = pr_cc_g(&vm->cpu) ? 0x08C7u : 0x08BFu; break;
        case 0x08BFu:
            vm->cpu.ip = 0x08BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x08C2u; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x08C5u; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            pc = pr_cc_le(&vm->cpu) ? 0x08F1u : 0x08C7u; break;
        case 0x08C7u:
            vm->cpu.ip = 0x08C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x08CAu; break;
        case 0x08CAu:
            vm->cpu.ip = 0x08CAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pc = pr_cc_g(&vm->cpu) ? 0x08EDu : 0x08CFu; break;
        case 0x08CFu:
            vm->cpu.ip = 0x08CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x08D2u; break;
        case 0x08D2u:
            vm->cpu.ip = 0x08D2u;
            pr_vm_cbw(vm);
            pc = 0x08D3u; break;
        case 0x08D3u:
            vm->cpu.ip = 0x08D3u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x08D8u; break;
        case 0x08D8u:
            vm->cpu.ip = 0x08D8u;
            pr_vm_cbw(vm);
            pc = 0x08D9u; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x08DEu; break;
        case 0x08DEu:
            vm->cpu.ip = 0x08DEu;
            pr_vm_cbw(vm);
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x08E8u; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            pr_vm_cbw(vm);
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x08EBu; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            pc = pr_cc_le(&vm->cpu) ? 0x08F1u : 0x08EDu; break;
        case 0x08EDu:
            vm->cpu.ip = 0x08EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08EFu; break;
        case 0x08EFu:
            vm->cpu.ip = 0x08EFu;
            pc = 0x08F3u; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08F3u; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08F6u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            pc = 0x0900u; break;
        case 0x08F8u:
            vm->cpu.ip = 0x08F8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0900u : 0x08FCu; break;
        case 0x08FCu:
            vm->cpu.ip = 0x08FCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0900u; break;
        case 0x0900u:
            vm->cpu.ip = 0x0900u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0905u; break;
        case 0x0905u:
            vm->cpu.ip = 0x0905u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c2_057b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03c2_057b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
