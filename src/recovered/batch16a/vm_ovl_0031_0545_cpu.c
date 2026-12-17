#include "poolrad/batch16a_vm.h"

/* OVL_0031_0545: canonical_seg=0x0031 entry=0x0545 reachable_end=0x0675 (304 code B, 304 bound B) */
pr_vm_status pr_vm_body_ovl_0031_0545(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0545u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0546u; break;
        case 0x0546u:
            vm->cpu.ip = 0x0546u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0548u; break;
        case 0x0548u:
            vm->cpu.ip = 0x0548u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0024u));
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint8_t)(0x00u));
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0552u; break;
        case 0x0552u:
            vm->cpu.ip = 0x0552u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x055Cu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0599u : 0x055Eu; break;
        case 0x055Eu:
            vm->cpu.ip = 0x055Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint8_t)(0x00u));
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            pc = 0x0567u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu))));
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pc = pr_cc_be(&vm->cpu) ? 0x0593u : 0x0578u; break;
        case 0x0578u:
            vm->cpu.ip = 0x0578u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu))));
            pc = 0x057Bu; break;
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x057Du; break;
        case 0x057Du:
            vm->cpu.ip = 0x057Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0580u; break;
        case 0x0580u:
            vm->cpu.ip = 0x0580u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0582u; break;
        case 0x0582u:
            vm->cpu.ip = 0x0582u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x058Bu; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFEAu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0590u; break;
        case 0x0590u:
            vm->cpu.ip = 0x0590u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0564u : 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint8_t)(0x00u));
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(0x07u));
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x05A6u; break;
        case 0x05A6u:
            vm->cpu.ip = 0x05A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            st = pr_vm_call_far(vm, 0x05ACu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u), (uint8_t)(0x01u));
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05B7u; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            pc = pr_cc_a(&vm->cpu) ? 0x05BCu : 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            pc = 0x0649u; break;
        case 0x05BCu:
            vm->cpu.ip = 0x05BCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05BFu; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x05C5u; break;
        case 0x05C5u:
            vm->cpu.ip = 0x05C5u;
            pc = pr_cc_a(&vm->cpu) ? 0x05CEu : 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6E30u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            pc = pr_cc_e(&vm->cpu) ? 0x0649u : 0x05CEu; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            st = pr_vm_call_far(vm, 0x05D9u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            pr_vm_cbw(vm);
            pc = 0x05DAu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6814u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            pc = pr_cc_be(&vm->cpu) ? 0x0649u : 0x05E3u; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u))));
            pc = 0x05E6u; break;
        case 0x05E6u:
            vm->cpu.ip = 0x05E6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u)));
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            pc = pr_cc_a(&vm->cpu) ? 0x0649u : 0x05EBu; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05EFu; break;
        case 0x05EFu:
            vm->cpu.ip = 0x05EFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0649u : 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint8_t)(0x01u));
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x05F9u; break;
        case 0x05F9u:
            vm->cpu.ip = 0x05F9u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0641u : 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05FFu; break;
        case 0x05FFu:
            vm->cpu.ip = 0x05FFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0641u : 0x0601u; break;
        case 0x0601u:
            vm->cpu.ip = 0x0601u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x0607u; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            st = pr_vm_call_far(vm, 0x060Du, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0613u; break;
        case 0x0613u:
            vm->cpu.ip = 0x0613u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu))));
            pc = 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFEAu))));
            pc = 0x061Du; break;
        case 0x061Du:
            vm->cpu.ip = 0x061Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0623u; break;
        case 0x0623u:
            vm->cpu.ip = 0x0623u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0626u; break;
        case 0x0626u:
            vm->cpu.ip = 0x0626u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu))));
            pc = 0x0629u; break;
        case 0x0629u:
            vm->cpu.ip = 0x0629u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x062Eu; break;
        case 0x062Eu:
            vm->cpu.ip = 0x062Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            st = pr_vm_call_near(vm, 0x0632u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0634u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            pc = pr_cc_e(&vm->cpu) ? 0x063Cu : 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu))));
            pc = 0x0639u; break;
        case 0x0639u:
            vm->cpu.ip = 0x0639u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x063Cu; break;
        case 0x063Cu:
            vm->cpu.ip = 0x063Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            pc = 0x05F5u; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0644u; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0647u; break;
        case 0x0647u:
            vm->cpu.ip = 0x0647u;
            pc = 0x05E3u; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x064Du; break;
        case 0x064Du:
            vm->cpu.ip = 0x064Du;
            pc = pr_cc_be(&vm->cpu) ? 0x0662u : 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu))));
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE3u));
            pc = 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x065Bu; break;
        case 0x065Bu:
            vm->cpu.ip = 0x065Bu;
            st = pr_vm_call_far(vm, 0x0660u, 0x0068u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0660u:
            vm->cpu.ip = 0x0660u;
            pc = 0x0666u; break;
        case 0x0662u:
            vm->cpu.ip = 0x0662u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint8_t)(0x00u));
            pc = 0x0666u; break;
        case 0x0666u:
            vm->cpu.ip = 0x0666u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u))));
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_0545(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_0545(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
