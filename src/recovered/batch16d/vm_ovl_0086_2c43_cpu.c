#include "poolrad/batch16d_vm.h"

/* OVL_0086_2C43: canonical_seg=0x0086 entry=0x2C43 reachable_end=0x2DF8 (437 code B, 447 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2c43(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2C43u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2C43u:
            vm->cpu.ip = 0x2C43u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2C44u; break;
        case 0x2C44u:
            vm->cpu.ip = 0x2C44u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2C46u; break;
        case 0x2C46u:
            vm->cpu.ip = 0x2C46u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Au));
            pc = 0x2C49u; break;
        case 0x2C49u:
            vm->cpu.ip = 0x2C49u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2C4Cu; break;
        case 0x2C4Cu:
            vm->cpu.ip = 0x2C4Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2C50u; break;
        case 0x2C50u:
            vm->cpu.ip = 0x2C50u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x2C53u; break;
        case 0x2C53u:
            vm->cpu.ip = 0x2C53u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2C56u; break;
        case 0x2C56u:
            vm->cpu.ip = 0x2C56u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2C59u; break;
        case 0x2C59u:
            vm->cpu.ip = 0x2C59u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0074u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2C5Eu; break;
        case 0x2C5Eu:
            vm->cpu.ip = 0x2C5Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x2C63u : 0x2C60u; break;
        case 0x2C60u:
            vm->cpu.ip = 0x2C60u;
            pc = 0x2DF4u; break;
        case 0x2C63u:
            vm->cpu.ip = 0x2C63u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2C66u; break;
        case 0x2C66u:
            vm->cpu.ip = 0x2C66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0074u))));
            pc = 0x2C6Au; break;
        case 0x2C6Au:
            vm->cpu.ip = 0x2C6Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2C6Cu; break;
        case 0x2C6Cu:
            vm->cpu.ip = 0x2C6Cu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2C6Eu; break;
        case 0x2C6Eu:
            vm->cpu.ip = 0x2C6Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2C71u; break;
        case 0x2C71u:
            vm->cpu.ip = 0x2C71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0075u))));
            pc = 0x2C75u; break;
        case 0x2C75u:
            vm->cpu.ip = 0x2C75u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2C77u; break;
        case 0x2C77u:
            vm->cpu.ip = 0x2C77u;
            pr_vm_cwd(vm);
            pc = 0x2C78u; break;
        case 0x2C78u:
            vm->cpu.ip = 0x2C78u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x2C7Au; break;
        case 0x2C7Au:
            vm->cpu.ip = 0x2C7Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2C7Du; break;
        case 0x2C7Du:
            vm->cpu.ip = 0x2C7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2C80u; break;
        case 0x2C80u:
            vm->cpu.ip = 0x2C80u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2C83u; break;
        case 0x2C83u:
            vm->cpu.ip = 0x2C83u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2C87u; break;
        case 0x2C87u:
            vm->cpu.ip = 0x2C87u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2C8Au; break;
        case 0x2C8Au:
            vm->cpu.ip = 0x2C8Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2C8Du; break;
        case 0x2C8Du:
            vm->cpu.ip = 0x2C8Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2C92u; break;
        case 0x2C92u:
            vm->cpu.ip = 0x2C92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2C95u; break;
        case 0x2C95u:
            vm->cpu.ip = 0x2C95u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2C98u; break;
        case 0x2C98u:
            vm->cpu.ip = 0x2C98u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B1u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2C9Du; break;
        case 0x2C9Du:
            vm->cpu.ip = 0x2C9Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2CA0u; break;
        case 0x2CA0u:
            vm->cpu.ip = 0x2CA0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2CA3u; break;
        case 0x2CA3u:
            vm->cpu.ip = 0x2CA3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0075u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2CA7u; break;
        case 0x2CA7u:
            vm->cpu.ip = 0x2CA7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2CAAu; break;
        case 0x2CAAu:
            vm->cpu.ip = 0x2CAAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0074u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2CAEu; break;
        case 0x2CAEu:
            vm->cpu.ip = 0x2CAEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x0Du));
            pc = 0x2CB2u; break;
        case 0x2CB2u:
            vm->cpu.ip = 0x2CB2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(0x9680u));
            pc = 0x2CB7u; break;
        case 0x2CB7u:
            vm->cpu.ip = 0x2CB7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(0x0098u));
            pc = 0x2CBCu; break;
        case 0x2CBCu:
            vm->cpu.ip = 0x2CBCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x2CC0u; break;
        case 0x2CC0u:
            vm->cpu.ip = 0x2CC0u;
            pc = 0x2CC5u; break;
        case 0x2CC2u:
            vm->cpu.ip = 0x2CC2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2CC5u; break;
        case 0x2CC5u:
            vm->cpu.ip = 0x2CC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2CC8u; break;
        case 0x2CC8u:
            vm->cpu.ip = 0x2CC8u;
            pr_vm_cbw(vm);
            pc = 0x2CC9u; break;
        case 0x2CC9u:
            vm->cpu.ip = 0x2CC9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2CCCu; break;
        case 0x2CCCu:
            vm->cpu.ip = 0x2CCCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2CCEu; break;
        case 0x2CCEu:
            vm->cpu.ip = 0x2CCEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x2CD3u; break;
        case 0x2CD3u:
            vm->cpu.ip = 0x2CD3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2CD6u; break;
        case 0x2CD6u:
            vm->cpu.ip = 0x2CD6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2CDAu; break;
        case 0x2CDAu:
            vm->cpu.ip = 0x2CDAu;
            pc = pr_cc_g(&vm->cpu) ? 0x2CDFu : 0x2CDCu; break;
        case 0x2CDCu:
            vm->cpu.ip = 0x2CDCu;
            pc = 0x2D86u; break;
        case 0x2CDFu:
            vm->cpu.ip = 0x2CDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x2CE2u; break;
        case 0x2CE2u:
            vm->cpu.ip = 0x2CE2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x2CE5u; break;
        case 0x2CE5u:
            vm->cpu.ip = 0x2CE5u;
            pc = pr_cc_le(&vm->cpu) ? 0x2CEAu : 0x2CE7u; break;
        case 0x2CE7u:
            vm->cpu.ip = 0x2CE7u;
            pc = 0x2D86u; break;
        case 0x2CEAu:
            vm->cpu.ip = 0x2CEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x2CEDu; break;
        case 0x2CEDu:
            vm->cpu.ip = 0x2CEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x2CEFu; break;
        case 0x2CEFu:
            vm->cpu.ip = 0x2CEFu;
            pr_vm_cbw(vm);
            pc = 0x2CF0u; break;
        case 0x2CF0u:
            vm->cpu.ip = 0x2CF0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2CF2u; break;
        case 0x2CF2u:
            vm->cpu.ip = 0x2CF2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2CF4u; break;
        case 0x2CF4u:
            vm->cpu.ip = 0x2CF4u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2CF6u; break;
        case 0x2CF6u:
            vm->cpu.ip = 0x2CF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2CF9u; break;
        case 0x2CF9u:
            vm->cpu.ip = 0x2CF9u;
            pr_vm_cbw(vm);
            pc = 0x2CFAu; break;
        case 0x2CFAu:
            vm->cpu.ip = 0x2CFAu;
            vm->cpu.dx = (uint16_t)(0x0038u);
            pc = 0x2CFDu; break;
        case 0x2CFDu:
            vm->cpu.ip = 0x2CFDu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2CFFu; break;
        case 0x2CFFu:
            vm->cpu.ip = 0x2CFFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2D01u; break;
        case 0x2D01u:
            vm->cpu.ip = 0x2D01u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x2D03u; break;
        case 0x2D03u:
            vm->cpu.ip = 0x2D03u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x409Du);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2D08u; break;
        case 0x2D08u:
            vm->cpu.ip = 0x2D08u;
            pc = pr_cc_g(&vm->cpu) ? 0x2D13u : 0x2D0Au; break;
        case 0x2D0Au:
            vm->cpu.ip = 0x2D0Au;
            pc = pr_cc_l(&vm->cpu) ? 0x2D86u : 0x2D0Cu; break;
        case 0x2D0Cu:
            vm->cpu.ip = 0x2D0Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x409Bu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2D11u; break;
        case 0x2D11u:
            vm->cpu.ip = 0x2D11u;
            pc = pr_cc_be(&vm->cpu) ? 0x2D86u : 0x2D13u; break;
        case 0x2D13u:
            vm->cpu.ip = 0x2D13u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x2D16u; break;
        case 0x2D16u:
            vm->cpu.ip = 0x2D16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x2D18u; break;
        case 0x2D18u:
            vm->cpu.ip = 0x2D18u;
            pr_vm_cbw(vm);
            pc = 0x2D19u; break;
        case 0x2D19u:
            vm->cpu.ip = 0x2D19u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2D1Bu; break;
        case 0x2D1Bu:
            vm->cpu.ip = 0x2D1Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2D1Du; break;
        case 0x2D1Du:
            vm->cpu.ip = 0x2D1Du;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2D1Fu; break;
        case 0x2D1Fu:
            vm->cpu.ip = 0x2D1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2D22u; break;
        case 0x2D22u:
            vm->cpu.ip = 0x2D22u;
            pr_vm_cbw(vm);
            pc = 0x2D23u; break;
        case 0x2D23u:
            vm->cpu.ip = 0x2D23u;
            vm->cpu.dx = (uint16_t)(0x0038u);
            pc = 0x2D26u; break;
        case 0x2D26u:
            vm->cpu.ip = 0x2D26u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2D28u; break;
        case 0x2D28u:
            vm->cpu.ip = 0x2D28u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2D2Au; break;
        case 0x2D2Au:
            vm->cpu.ip = 0x2D2Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x2D2Cu; break;
        case 0x2D2Cu:
            vm->cpu.ip = 0x2D2Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Bu)));
            pc = 0x2D30u; break;
        case 0x2D30u:
            vm->cpu.ip = 0x2D30u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Du)));
            pc = 0x2D34u; break;
        case 0x2D34u:
            vm->cpu.ip = 0x2D34u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2D37u; break;
        case 0x2D37u:
            vm->cpu.ip = 0x2D37u;
            pc = pr_cc_l(&vm->cpu) ? 0x2D40u : 0x2D39u; break;
        case 0x2D39u:
            vm->cpu.ip = 0x2D39u;
            pc = pr_cc_g(&vm->cpu) ? 0x2D86u : 0x2D3Bu; break;
        case 0x2D3Bu:
            vm->cpu.ip = 0x2D3Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x2D3Eu; break;
        case 0x2D3Eu:
            vm->cpu.ip = 0x2D3Eu;
            pc = pr_cc_ae(&vm->cpu) ? 0x2D86u : 0x2D40u; break;
        case 0x2D40u:
            vm->cpu.ip = 0x2D40u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2D43u; break;
        case 0x2D43u:
            vm->cpu.ip = 0x2D43u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2D46u; break;
        case 0x2D46u:
            vm->cpu.ip = 0x2D46u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2D49u; break;
        case 0x2D49u:
            vm->cpu.ip = 0x2D49u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D4Au; break;
        case 0x2D4Au:
            vm->cpu.ip = 0x2D4Au;
            st = pr_vm_call_far(vm, 0x2D4Fu, 0x00BAu, 0x2F57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D4Fu:
            vm->cpu.ip = 0x2D4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2D51u; break;
        case 0x2D51u:
            vm->cpu.ip = 0x2D51u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D86u : 0x2D53u; break;
        case 0x2D53u:
            vm->cpu.ip = 0x2D53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x2D56u; break;
        case 0x2D56u:
            vm->cpu.ip = 0x2D56u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2D59u; break;
        case 0x2D59u:
            vm->cpu.ip = 0x2D59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2D5Cu; break;
        case 0x2D5Cu:
            vm->cpu.ip = 0x2D5Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2D5Fu; break;
        case 0x2D5Fu:
            vm->cpu.ip = 0x2D5Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x2D62u; break;
        case 0x2D62u:
            vm->cpu.ip = 0x2D62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x2D64u; break;
        case 0x2D64u:
            vm->cpu.ip = 0x2D64u;
            pr_vm_cbw(vm);
            pc = 0x2D65u; break;
        case 0x2D65u:
            vm->cpu.ip = 0x2D65u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2D67u; break;
        case 0x2D67u:
            vm->cpu.ip = 0x2D67u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2D69u; break;
        case 0x2D69u:
            vm->cpu.ip = 0x2D69u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2D6Bu; break;
        case 0x2D6Bu:
            vm->cpu.ip = 0x2D6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2D6Eu; break;
        case 0x2D6Eu:
            vm->cpu.ip = 0x2D6Eu;
            pr_vm_cbw(vm);
            pc = 0x2D6Fu; break;
        case 0x2D6Fu:
            vm->cpu.ip = 0x2D6Fu;
            vm->cpu.dx = (uint16_t)(0x0038u);
            pc = 0x2D72u; break;
        case 0x2D72u:
            vm->cpu.ip = 0x2D72u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2D74u; break;
        case 0x2D74u:
            vm->cpu.ip = 0x2D74u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2D76u; break;
        case 0x2D76u:
            vm->cpu.ip = 0x2D76u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x2D78u; break;
        case 0x2D78u:
            vm->cpu.ip = 0x2D78u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Bu)));
            pc = 0x2D7Cu; break;
        case 0x2D7Cu:
            vm->cpu.ip = 0x2D7Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Du)));
            pc = 0x2D80u; break;
        case 0x2D80u:
            vm->cpu.ip = 0x2D80u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x2D83u; break;
        case 0x2D83u:
            vm->cpu.ip = 0x2D83u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.dx));
            pc = 0x2D86u; break;
        case 0x2D86u:
            vm->cpu.ip = 0x2D86u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2D8Au; break;
        case 0x2D8Au:
            vm->cpu.ip = 0x2D8Au;
            pc = pr_cc_e(&vm->cpu) ? 0x2D8Fu : 0x2D8Cu; break;
        case 0x2D8Cu:
            vm->cpu.ip = 0x2D8Cu;
            pc = 0x2CC2u; break;
        case 0x2D8Fu:
            vm->cpu.ip = 0x2D8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x2D92u; break;
        case 0x2D92u:
            vm->cpu.ip = 0x2D92u;
            pr_vm_cbw(vm);
            pc = 0x2D93u; break;
        case 0x2D93u:
            vm->cpu.ip = 0x2D93u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2D96u; break;
        case 0x2D96u:
            vm->cpu.ip = 0x2D96u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2D98u; break;
        case 0x2D98u:
            vm->cpu.ip = 0x2D98u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2D9Du; break;
        case 0x2D9Du:
            vm->cpu.ip = 0x2D9Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2DA0u; break;
        case 0x2DA0u:
            vm->cpu.ip = 0x2DA0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ACu)));
            pc = 0x2DA5u; break;
        case 0x2DA5u:
            vm->cpu.ip = 0x2DA5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AEu)));
            pc = 0x2DAAu; break;
        case 0x2DAAu:
            vm->cpu.ip = 0x2DAAu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2DADu; break;
        case 0x2DADu:
            vm->cpu.ip = 0x2DADu;
            pc = pr_cc_l(&vm->cpu) ? 0x2DB6u : 0x2DAFu; break;
        case 0x2DAFu:
            vm->cpu.ip = 0x2DAFu;
            pc = pr_cc_g(&vm->cpu) ? 0x2DC9u : 0x2DB1u; break;
        case 0x2DB1u:
            vm->cpu.ip = 0x2DB1u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x2DB4u; break;
        case 0x2DB4u:
            vm->cpu.ip = 0x2DB4u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2DC9u : 0x2DB6u; break;
        case 0x2DB6u:
            vm->cpu.ip = 0x2DB6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x2DB9u; break;
        case 0x2DB9u:
            vm->cpu.ip = 0x2DB9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2DBCu; break;
        case 0x2DBCu:
            vm->cpu.ip = 0x2DBCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2DBFu; break;
        case 0x2DBFu:
            vm->cpu.ip = 0x2DBFu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ACu), (uint16_t)(vm->cpu.ax));
            pc = 0x2DC4u; break;
        case 0x2DC4u:
            vm->cpu.ip = 0x2DC4u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2DC9u; break;
        case 0x2DC9u:
            vm->cpu.ip = 0x2DC9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2DCCu; break;
        case 0x2DCCu:
            vm->cpu.ip = 0x2DCCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2DCFu; break;
        case 0x2DCFu:
            vm->cpu.ip = 0x2DCFu;
            st = pr_vm_call_far(vm, 0x2DD4u, 0x00ACu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DD4u:
            vm->cpu.ip = 0x2DD4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2DD7u; break;
        case 0x2DD7u:
            vm->cpu.ip = 0x2DD7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2DDAu; break;
        case 0x2DDAu:
            vm->cpu.ip = 0x2DDAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE7u));
            pc = 0x2DDDu; break;
        case 0x2DDDu:
            vm->cpu.ip = 0x2DDDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2DDEu; break;
        case 0x2DDEu:
            vm->cpu.ip = 0x2DDEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2DDFu; break;
        case 0x2DDFu:
            vm->cpu.ip = 0x2DDFu;
            vm->cpu.di = (uint16_t)(0x2C37u);
            pc = 0x2DE2u; break;
        case 0x2DE2u:
            vm->cpu.ip = 0x2DE2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2DE3u; break;
        case 0x2DE3u:
            vm->cpu.ip = 0x2DE3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2DE4u; break;
        case 0x2DE4u:
            vm->cpu.ip = 0x2DE4u;
            st = pr_vm_call_far(vm, 0x2DE9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DE9u:
            vm->cpu.ip = 0x2DE9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2DEBu; break;
        case 0x2DEBu:
            vm->cpu.ip = 0x2DEBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DECu; break;
        case 0x2DECu:
            vm->cpu.ip = 0x2DECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2DEEu; break;
        case 0x2DEEu:
            vm->cpu.ip = 0x2DEEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DEFu; break;
        case 0x2DEFu:
            vm->cpu.ip = 0x2DEFu;
            st = pr_vm_call_far(vm, 0x2DF4u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DF4u:
            vm->cpu.ip = 0x2DF4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2DF6u; break;
        case 0x2DF6u:
            vm->cpu.ip = 0x2DF6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2DF7u; break;
        case 0x2DF7u:
            vm->cpu.ip = 0x2DF7u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2c43(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_2c43(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
