#include "poolrad/batch16c_vm.h"

/* OVL_007D_09E7: canonical_seg=0x007D entry=0x09E7 reachable_end=0x0B0A (291 code B, 291 bound B) */
pr_vm_status pr_vm_body_ovl_007d_09e7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x09E7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x09E8u; break;
        case 0x09E8u:
            vm->cpu.ip = 0x09E8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x09EAu; break;
        case 0x09EAu:
            vm->cpu.ip = 0x09EAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x09EDu; break;
        case 0x09EDu:
            vm->cpu.ip = 0x09EDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x09F1u; break;
        case 0x09F1u:
            vm->cpu.ip = 0x09F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x09F9u; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x09FEu; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A07u; break;
        case 0x0A07u:
            vm->cpu.ip = 0x0A07u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0A0Au; break;
        case 0x0A0Au:
            vm->cpu.ip = 0x0A0Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A0Fu : 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pc = 0x0AFBu; break;
        case 0x0A0Fu:
            vm->cpu.ip = 0x0A0Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A13u; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A18u : 0x0A15u; break;
        case 0x0A15u:
            vm->cpu.ip = 0x0A15u;
            pc = 0x0AFBu; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0A1Cu; break;
        case 0x0A1Cu:
            vm->cpu.ip = 0x0A1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0A1Fu; break;
        case 0x0A1Fu:
            vm->cpu.ip = 0x0A1Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A22u; break;
        case 0x0A22u:
            vm->cpu.ip = 0x0A22u;
            st = pr_vm_call_far(vm, 0x0A27u, 0x0096u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0A29u; break;
        case 0x0A29u:
            vm->cpu.ip = 0x0A29u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A2Eu : 0x0A2Bu; break;
        case 0x0A2Bu:
            vm->cpu.ip = 0x0A2Bu;
            pc = 0x0AE7u; break;
        case 0x0A2Eu:
            vm->cpu.ip = 0x0A2Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            pc = pr_cc_be(&vm->cpu) ? 0x0A37u : 0x0A34u; break;
        case 0x0A34u:
            vm->cpu.ip = 0x0A34u;
            pc = 0x0AE7u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A40u : 0x0A3Du; break;
        case 0x0A3Du:
            vm->cpu.ip = 0x0A3Du;
            pc = 0x0AE7u; break;
        case 0x0A40u:
            vm->cpu.ip = 0x0A40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0A43u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A48u; break;
        case 0x0A48u:
            vm->cpu.ip = 0x0A48u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A4Au; break;
        case 0x0A4Au:
            vm->cpu.ip = 0x0A4Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x0A4Fu; break;
        case 0x0A4Fu:
            vm->cpu.ip = 0x0A4Fu;
            pc = pr_cc_a(&vm->cpu) ? 0x0A54u : 0x0A51u; break;
        case 0x0A51u:
            vm->cpu.ip = 0x0A51u;
            pc = 0x0AE1u; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A57u; break;
        case 0x0A57u:
            vm->cpu.ip = 0x0A57u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A5Bu; break;
        case 0x0A5Bu:
            vm->cpu.ip = 0x0A5Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A7Eu : 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0A60u; break;
        case 0x0A60u:
            vm->cpu.ip = 0x0A60u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A65u; break;
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A67u; break;
        case 0x0A67u:
            vm->cpu.ip = 0x0A67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu))));
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x0A6Du; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A6Fu; break;
        case 0x0A6Fu:
            vm->cpu.ip = 0x0A6Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A71u; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0A73u; break;
        case 0x0A73u:
            vm->cpu.ip = 0x0A73u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0A75u; break;
        case 0x0A75u:
            vm->cpu.ip = 0x0A75u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x31FBu))));
            pc = 0x0A79u; break;
        case 0x0A79u:
            vm->cpu.ip = 0x0A79u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A7Cu; break;
        case 0x0A7Cu:
            vm->cpu.ip = 0x0A7Cu;
            pc = 0x0AE1u; break;
        case 0x0A7Eu:
            vm->cpu.ip = 0x0A7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0A81u; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A83u; break;
        case 0x0A83u:
            vm->cpu.ip = 0x0A83u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A88u; break;
        case 0x0A88u:
            vm->cpu.ip = 0x0A88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu))));
            pc = 0x0A8Cu; break;
        case 0x0A8Cu:
            vm->cpu.ip = 0x0A8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x0A8Eu; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A96u; break;
        case 0x0A96u:
            vm->cpu.ip = 0x0A96u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A99u; break;
        case 0x0A99u:
            vm->cpu.ip = 0x0A99u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A9Bu; break;
        case 0x0A9Bu:
            vm->cpu.ip = 0x0A9Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(0x01u));
            pc = 0x0AA0u; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0AA6u; break;
        case 0x0AA6u:
            vm->cpu.ip = 0x0AA6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0AA9u; break;
        case 0x0AA9u:
            vm->cpu.ip = 0x0AA9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0AACu; break;
        case 0x0AACu:
            vm->cpu.ip = 0x0AACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0AAFu; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            st = pr_vm_call_far(vm, 0x0AB5u, 0x0096u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB5u:
            vm->cpu.ip = 0x0AB5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AB9u; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            st = pr_vm_call_near(vm, 0x0ABCu, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ABCu:
            vm->cpu.ip = 0x0ABCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0ABFu; break;
        case 0x0ABFu:
            vm->cpu.ip = 0x0ABFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0AC2u; break;
        case 0x0AC2u:
            vm->cpu.ip = 0x0AC2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x0AC5u; break;
        case 0x0AC5u:
            vm->cpu.ip = 0x0AC5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AC6u; break;
        case 0x0AC6u:
            vm->cpu.ip = 0x0AC6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AC7u; break;
        case 0x0AC7u:
            vm->cpu.ip = 0x0AC7u;
            vm->cpu.di = (uint16_t)(0x09DBu);
            pc = 0x0ACAu; break;
        case 0x0ACAu:
            vm->cpu.ip = 0x0ACAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0ACBu; break;
        case 0x0ACBu:
            vm->cpu.ip = 0x0ACBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0ACCu; break;
        case 0x0ACCu:
            vm->cpu.ip = 0x0ACCu;
            st = pr_vm_call_far(vm, 0x0AD1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AD1u:
            vm->cpu.ip = 0x0AD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0AD4u; break;
        case 0x0AD4u:
            vm->cpu.ip = 0x0AD4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AD5u; break;
        case 0x0AD5u:
            vm->cpu.ip = 0x0AD5u;
            st = pr_vm_call_far(vm, 0x0ADAu, 0x0096u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ADAu:
            vm->cpu.ip = 0x0ADAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0ADDu; break;
        case 0x0ADDu:
            vm->cpu.ip = 0x0ADDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0AE1u; break;
        case 0x0AE1u:
            vm->cpu.ip = 0x0AE1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0AE4u; break;
        case 0x0AE4u:
            vm->cpu.ip = 0x0AE4u;
            pc = 0x0A2Eu; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0AF2u; break;
        case 0x0AF2u:
            vm->cpu.ip = 0x0AF2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AF5u; break;
        case 0x0AF5u:
            vm->cpu.ip = 0x0AF5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pc = 0x0A04u; break;
        case 0x0AFBu:
            vm->cpu.ip = 0x0AFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0B04u; break;
        case 0x0B04u:
            vm->cpu.ip = 0x0B04u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0B06u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0B07u; break;
        case 0x0B07u:
            vm->cpu.ip = 0x0B07u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_09e7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x007Du };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_007d_09e7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
