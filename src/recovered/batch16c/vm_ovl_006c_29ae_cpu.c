#include "poolrad/batch16c_vm.h"

/* OVL_006C_29AE: canonical_seg=0x006C entry=0x29AE reachable_end=0x304F (1697 code B, 1727 bound B) */
pr_vm_status pr_vm_body_ovl_006c_29ae(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x29AEu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x29AEu:
            vm->cpu.ip = 0x29AEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x29AFu; break;
        case 0x29AFu:
            vm->cpu.ip = 0x29AFu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x29B1u; break;
        case 0x29B1u:
            vm->cpu.ip = 0x29B1u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0222u));
            pc = 0x29B5u; break;
        case 0x29B5u:
            vm->cpu.ip = 0x29B5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x29B9u; break;
        case 0x29B9u:
            vm->cpu.ip = 0x29B9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x29BFu; break;
        case 0x29BFu:
            vm->cpu.ip = 0x29BFu;
            pc = pr_cc_e(&vm->cpu) ? 0x29E2u : 0x29C1u; break;
        case 0x29C1u:
            vm->cpu.ip = 0x29C1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x470Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x29C6u; break;
        case 0x29C6u:
            vm->cpu.ip = 0x29C6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x29E2u : 0x29C8u; break;
        case 0x29C8u:
            vm->cpu.ip = 0x29C8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC4u));
            pc = 0x29CBu; break;
        case 0x29CBu:
            vm->cpu.ip = 0x29CBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x29CCu; break;
        case 0x29CCu:
            vm->cpu.ip = 0x29CCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29CDu; break;
        case 0x29CDu:
            vm->cpu.ip = 0x29CDu;
            vm->cpu.di = (uint16_t)(0x28EEu);
            pc = 0x29D0u; break;
        case 0x29D0u:
            vm->cpu.ip = 0x29D0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x29D1u; break;
        case 0x29D1u:
            vm->cpu.ip = 0x29D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29D2u; break;
        case 0x29D2u:
            vm->cpu.ip = 0x29D2u;
            st = pr_vm_call_far(vm, 0x29D7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29D7u:
            vm->cpu.ip = 0x29D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x29D9u; break;
        case 0x29D9u:
            vm->cpu.ip = 0x29D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29DAu; break;
        case 0x29DAu:
            vm->cpu.ip = 0x29DAu;
            st = pr_vm_call_far(vm, 0x29DFu, 0x0709u, 0x0D68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29DFu:
            vm->cpu.ip = 0x29DFu;
            pc = 0x304Bu; break;
        case 0x29E2u:
            vm->cpu.ip = 0x29E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x29E6u; break;
        case 0x29E6u:
            vm->cpu.ip = 0x29E6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x29EAu; break;
        case 0x29EAu:
            vm->cpu.ip = 0x29EAu;
            st = pr_vm_call_far(vm, 0x29EFu, 0x0085u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29EFu:
            vm->cpu.ip = 0x29EFu;
            pr_vm_cmp16(vm, vm->cpu.dx, 0x0000u);
            pc = 0x29F2u; break;
        case 0x29F2u:
            vm->cpu.ip = 0x29F2u;
            pc = pr_cc_l(&vm->cpu) ? 0x29FBu : 0x29F4u; break;
        case 0x29F4u:
            vm->cpu.ip = 0x29F4u;
            pc = pr_cc_g(&vm->cpu) ? 0x2A1Cu : 0x29F6u; break;
        case 0x29F6u:
            vm->cpu.ip = 0x29F6u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x03E8u);
            pc = 0x29F9u; break;
        case 0x29F9u:
            vm->cpu.ip = 0x29F9u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2A1Cu : 0x29FBu; break;
        case 0x29FBu:
            vm->cpu.ip = 0x29FBu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x470Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2A00u; break;
        case 0x2A00u:
            vm->cpu.ip = 0x2A00u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A1Cu : 0x2A02u; break;
        case 0x2A02u:
            vm->cpu.ip = 0x2A02u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCBu));
            pc = 0x2A05u; break;
        case 0x2A05u:
            vm->cpu.ip = 0x2A05u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A06u; break;
        case 0x2A06u:
            vm->cpu.ip = 0x2A06u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A07u; break;
        case 0x2A07u:
            vm->cpu.ip = 0x2A07u;
            vm->cpu.di = (uint16_t)(0x290Du);
            pc = 0x2A0Au; break;
        case 0x2A0Au:
            vm->cpu.ip = 0x2A0Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A0Bu; break;
        case 0x2A0Bu:
            vm->cpu.ip = 0x2A0Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A0Cu; break;
        case 0x2A0Cu:
            vm->cpu.ip = 0x2A0Cu;
            st = pr_vm_call_far(vm, 0x2A11u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A11u:
            vm->cpu.ip = 0x2A11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x2A13u; break;
        case 0x2A13u:
            vm->cpu.ip = 0x2A13u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A14u; break;
        case 0x2A14u:
            vm->cpu.ip = 0x2A14u;
            st = pr_vm_call_far(vm, 0x2A19u, 0x0709u, 0x0D68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A19u:
            vm->cpu.ip = 0x2A19u;
            pc = 0x304Bu; break;
        case 0x2A1Cu:
            vm->cpu.ip = 0x2A1Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x00u));
            pc = 0x2A20u; break;
        case 0x2A20u:
            vm->cpu.ip = 0x2A20u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x00u));
            pc = 0x2A24u; break;
        case 0x2A24u:
            vm->cpu.ip = 0x2A24u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2A28u; break;
        case 0x2A28u:
            vm->cpu.ip = 0x2A28u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint16_t)(vm->cpu.di));
            pc = 0x2A2Bu; break;
        case 0x2A2Bu:
            vm->cpu.ip = 0x2A2Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(vm->cpu.es));
            pc = 0x2A2Eu; break;
        case 0x2A2Eu:
            vm->cpu.ip = 0x2A2Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2A30u; break;
        case 0x2A30u:
            vm->cpu.ip = 0x2A30u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A33u; break;
        case 0x2A33u:
            vm->cpu.ip = 0x2A33u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A36u; break;
        case 0x2A36u:
            vm->cpu.ip = 0x2A36u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x00u));
            pc = 0x2A3Au; break;
        case 0x2A3Au:
            vm->cpu.ip = 0x2A3Au;
            pc = 0x2A3Fu; break;
        case 0x2A3Cu:
            vm->cpu.ip = 0x2A3Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2A3Fu; break;
        case 0x2A3Fu:
            vm->cpu.ip = 0x2A3Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2A42u; break;
        case 0x2A42u:
            vm->cpu.ip = 0x2A42u;
            pr_vm_cbw(vm);
            pc = 0x2A43u; break;
        case 0x2A43u:
            vm->cpu.ip = 0x2A43u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2A46u; break;
        case 0x2A46u:
            vm->cpu.ip = 0x2A46u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2A48u; break;
        case 0x2A48u:
            vm->cpu.ip = 0x2A48u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2A4Eu; break;
        case 0x2A4Eu:
            vm->cpu.ip = 0x2A4Eu;
            pc = pr_cc_g(&vm->cpu) ? 0x2A53u : 0x2A50u; break;
        case 0x2A50u:
            vm->cpu.ip = 0x2A50u;
            pc = 0x2C7Du; break;
        case 0x2A53u:
            vm->cpu.ip = 0x2A53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2A56u; break;
        case 0x2A56u:
            vm->cpu.ip = 0x2A56u;
            pr_vm_cbw(vm);
            pc = 0x2A57u; break;
        case 0x2A57u:
            vm->cpu.ip = 0x2A57u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2A59u; break;
        case 0x2A59u:
            vm->cpu.ip = 0x2A59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x05DEu))));
            pc = 0x2A5Du; break;
        case 0x2A5Du:
            vm->cpu.ip = 0x2A5Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2A60u; break;
        case 0x2A60u:
            vm->cpu.ip = 0x2A60u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x2A64u; break;
        case 0x2A64u:
            vm->cpu.ip = 0x2A64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2A67u; break;
        case 0x2A67u:
            vm->cpu.ip = 0x2A67u;
            pr_vm_cbw(vm);
            pc = 0x2A68u; break;
        case 0x2A68u:
            vm->cpu.ip = 0x2A68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2A6Bu; break;
        case 0x2A6Bu:
            vm->cpu.ip = 0x2A6Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2A6Du; break;
        case 0x2A6Du:
            vm->cpu.ip = 0x2A6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x2A72u; break;
        case 0x2A72u:
            vm->cpu.ip = 0x2A72u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2A75u; break;
        case 0x2A75u:
            vm->cpu.ip = 0x2A75u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2A78u; break;
        case 0x2A78u:
            vm->cpu.ip = 0x2A78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2A7Cu; break;
        case 0x2A7Cu:
            vm->cpu.ip = 0x2A7Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x2A7Eu; break;
        case 0x2A7Eu:
            vm->cpu.ip = 0x2A7Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AADu : 0x2A80u; break;
        case 0x2A80u:
            vm->cpu.ip = 0x2A80u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x2A84u; break;
        case 0x2A84u:
            vm->cpu.ip = 0x2A84u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AAAu : 0x2A86u; break;
        case 0x2A86u:
            vm->cpu.ip = 0x2A86u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x2A8Au; break;
        case 0x2A8Au:
            vm->cpu.ip = 0x2A8Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A96u : 0x2A8Cu; break;
        case 0x2A8Cu:
            vm->cpu.ip = 0x2A8Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2A8Fu; break;
        case 0x2A8Fu:
            vm->cpu.ip = 0x2A8Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2A94u; break;
        case 0x2A94u:
            vm->cpu.ip = 0x2A94u;
            pc = pr_cc_e(&vm->cpu) ? 0x2AA6u : 0x2A96u; break;
        case 0x2A96u:
            vm->cpu.ip = 0x2A96u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2A9Au; break;
        case 0x2A9Au:
            vm->cpu.ip = 0x2A9Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AAAu : 0x2A9Cu; break;
        case 0x2A9Cu:
            vm->cpu.ip = 0x2A9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2A9Fu; break;
        case 0x2A9Fu:
            vm->cpu.ip = 0x2A9Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2AA4u; break;
        case 0x2AA4u:
            vm->cpu.ip = 0x2AA4u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2AAAu : 0x2AA6u; break;
        case 0x2AA6u:
            vm->cpu.ip = 0x2AA6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2AAAu; break;
        case 0x2AAAu:
            vm->cpu.ip = 0x2AAAu;
            pc = 0x2B86u; break;
        case 0x2AADu:
            vm->cpu.ip = 0x2AADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x2AAFu; break;
        case 0x2AAFu:
            vm->cpu.ip = 0x2AAFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AE4u : 0x2AB1u; break;
        case 0x2AB1u:
            vm->cpu.ip = 0x2AB1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x2AB5u; break;
        case 0x2AB5u:
            vm->cpu.ip = 0x2AB5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AE1u : 0x2AB7u; break;
        case 0x2AB7u:
            vm->cpu.ip = 0x2AB7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2ABBu; break;
        case 0x2ABBu:
            vm->cpu.ip = 0x2ABBu;
            pc = pr_cc_e(&vm->cpu) ? 0x2ADDu : 0x2ABDu; break;
        case 0x2ABDu:
            vm->cpu.ip = 0x2ABDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x2AC1u; break;
        case 0x2AC1u:
            vm->cpu.ip = 0x2AC1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2ACDu : 0x2AC3u; break;
        case 0x2AC3u:
            vm->cpu.ip = 0x2AC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2AC6u; break;
        case 0x2AC6u:
            vm->cpu.ip = 0x2AC6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2ACBu; break;
        case 0x2ACBu:
            vm->cpu.ip = 0x2ACBu;
            pc = pr_cc_e(&vm->cpu) ? 0x2ADDu : 0x2ACDu; break;
        case 0x2ACDu:
            vm->cpu.ip = 0x2ACDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2AD1u; break;
        case 0x2AD1u:
            vm->cpu.ip = 0x2AD1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AE1u : 0x2AD3u; break;
        case 0x2AD3u:
            vm->cpu.ip = 0x2AD3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2AD6u; break;
        case 0x2AD6u:
            vm->cpu.ip = 0x2AD6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2ADBu; break;
        case 0x2ADBu:
            vm->cpu.ip = 0x2ADBu;
            pc = pr_cc_ae(&vm->cpu) ? 0x2AE1u : 0x2ADDu; break;
        case 0x2ADDu:
            vm->cpu.ip = 0x2ADDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2AE1u; break;
        case 0x2AE1u:
            vm->cpu.ip = 0x2AE1u;
            pc = 0x2B86u; break;
        case 0x2AE4u:
            vm->cpu.ip = 0x2AE4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x2AE6u; break;
        case 0x2AE6u:
            vm->cpu.ip = 0x2AE6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B0Au : 0x2AE8u; break;
        case 0x2AE8u:
            vm->cpu.ip = 0x2AE8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x2AECu; break;
        case 0x2AECu:
            vm->cpu.ip = 0x2AECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B08u : 0x2AEEu; break;
        case 0x2AEEu:
            vm->cpu.ip = 0x2AEEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x2AF2u; break;
        case 0x2AF2u:
            vm->cpu.ip = 0x2AF2u;
            pc = pr_cc_e(&vm->cpu) ? 0x2B04u : 0x2AF4u; break;
        case 0x2AF4u:
            vm->cpu.ip = 0x2AF4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2AF8u; break;
        case 0x2AF8u:
            vm->cpu.ip = 0x2AF8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B08u : 0x2AFAu; break;
        case 0x2AFAu:
            vm->cpu.ip = 0x2AFAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2AFDu; break;
        case 0x2AFDu:
            vm->cpu.ip = 0x2AFDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x12u); }
            pc = 0x2B02u; break;
        case 0x2B02u:
            vm->cpu.ip = 0x2B02u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2B08u : 0x2B04u; break;
        case 0x2B04u:
            vm->cpu.ip = 0x2B04u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2B08u; break;
        case 0x2B08u:
            vm->cpu.ip = 0x2B08u;
            pc = 0x2B86u; break;
        case 0x2B0Au:
            vm->cpu.ip = 0x2B0Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2B0Cu; break;
        case 0x2B0Cu:
            vm->cpu.ip = 0x2B0Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B52u : 0x2B0Eu; break;
        case 0x2B0Eu:
            vm->cpu.ip = 0x2B0Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2B12u; break;
        case 0x2B12u:
            vm->cpu.ip = 0x2B12u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B20u : 0x2B14u; break;
        case 0x2B14u:
            vm->cpu.ip = 0x2B14u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2B18u; break;
        case 0x2B18u:
            vm->cpu.ip = 0x2B18u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B20u : 0x2B1Au; break;
        case 0x2B1Au:
            vm->cpu.ip = 0x2B1Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2B1Eu; break;
        case 0x2B1Eu:
            vm->cpu.ip = 0x2B1Eu;
            pc = 0x2B50u; break;
        case 0x2B20u:
            vm->cpu.ip = 0x2B20u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x2B24u; break;
        case 0x2B24u:
            vm->cpu.ip = 0x2B24u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B50u : 0x2B26u; break;
        case 0x2B26u:
            vm->cpu.ip = 0x2B26u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x2B2Au; break;
        case 0x2B2Au:
            vm->cpu.ip = 0x2B2Au;
            pc = pr_cc_e(&vm->cpu) ? 0x2B4Cu : 0x2B2Cu; break;
        case 0x2B2Cu:
            vm->cpu.ip = 0x2B2Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2B30u; break;
        case 0x2B30u:
            vm->cpu.ip = 0x2B30u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B3Cu : 0x2B32u; break;
        case 0x2B32u:
            vm->cpu.ip = 0x2B32u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2B35u; break;
        case 0x2B35u:
            vm->cpu.ip = 0x2B35u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2B3Au; break;
        case 0x2B3Au:
            vm->cpu.ip = 0x2B3Au;
            pc = pr_cc_e(&vm->cpu) ? 0x2B4Cu : 0x2B3Cu; break;
        case 0x2B3Cu:
            vm->cpu.ip = 0x2B3Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x2B40u; break;
        case 0x2B40u:
            vm->cpu.ip = 0x2B40u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B50u : 0x2B42u; break;
        case 0x2B42u:
            vm->cpu.ip = 0x2B42u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2B45u; break;
        case 0x2B45u:
            vm->cpu.ip = 0x2B45u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2B4Au; break;
        case 0x2B4Au:
            vm->cpu.ip = 0x2B4Au;
            pc = pr_cc_ae(&vm->cpu) ? 0x2B50u : 0x2B4Cu; break;
        case 0x2B4Cu:
            vm->cpu.ip = 0x2B4Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2B50u; break;
        case 0x2B50u:
            vm->cpu.ip = 0x2B50u;
            pc = 0x2B86u; break;
        case 0x2B52u:
            vm->cpu.ip = 0x2B52u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x2B54u; break;
        case 0x2B54u:
            vm->cpu.ip = 0x2B54u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B86u : 0x2B56u; break;
        case 0x2B56u:
            vm->cpu.ip = 0x2B56u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x2B5Au; break;
        case 0x2B5Au:
            vm->cpu.ip = 0x2B5Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B86u : 0x2B5Cu; break;
        case 0x2B5Cu:
            vm->cpu.ip = 0x2B5Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x2B60u; break;
        case 0x2B60u:
            vm->cpu.ip = 0x2B60u;
            pc = pr_cc_e(&vm->cpu) ? 0x2B82u : 0x2B62u; break;
        case 0x2B62u:
            vm->cpu.ip = 0x2B62u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2B66u; break;
        case 0x2B66u:
            vm->cpu.ip = 0x2B66u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B72u : 0x2B68u; break;
        case 0x2B68u:
            vm->cpu.ip = 0x2B68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2B6Bu; break;
        case 0x2B6Bu:
            vm->cpu.ip = 0x2B6Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2B70u; break;
        case 0x2B70u:
            vm->cpu.ip = 0x2B70u;
            pc = pr_cc_e(&vm->cpu) ? 0x2B82u : 0x2B72u; break;
        case 0x2B72u:
            vm->cpu.ip = 0x2B72u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x2B76u; break;
        case 0x2B76u:
            vm->cpu.ip = 0x2B76u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B86u : 0x2B78u; break;
        case 0x2B78u:
            vm->cpu.ip = 0x2B78u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2B7Bu; break;
        case 0x2B7Bu:
            vm->cpu.ip = 0x2B7Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x2B80u; break;
        case 0x2B80u:
            vm->cpu.ip = 0x2B80u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2B86u : 0x2B82u; break;
        case 0x2B82u:
            vm->cpu.ip = 0x2B82u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2B86u; break;
        case 0x2B86u:
            vm->cpu.ip = 0x2B86u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2B8Au; break;
        case 0x2B8Au:
            vm->cpu.ip = 0x2B8Au;
            pc = pr_cc_e(&vm->cpu) ? 0x2B8Fu : 0x2B8Cu; break;
        case 0x2B8Cu:
            vm->cpu.ip = 0x2B8Cu;
            pc = 0x2C7Du; break;
        case 0x2B8Fu:
            vm->cpu.ip = 0x2B8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x2B92u; break;
        case 0x2B92u:
            vm->cpu.ip = 0x2B92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x2B94u; break;
        case 0x2B94u:
            vm->cpu.ip = 0x2B94u;
            pr_vm_cbw(vm);
            pc = 0x2B95u; break;
        case 0x2B95u:
            vm->cpu.ip = 0x2B95u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2B97u; break;
        case 0x2B97u:
            vm->cpu.ip = 0x2B97u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2B99u; break;
        case 0x2B99u:
            vm->cpu.ip = 0x2B99u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2B9Bu; break;
        case 0x2B9Bu:
            vm->cpu.ip = 0x2B9Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2B9Eu; break;
        case 0x2B9Eu:
            vm->cpu.ip = 0x2B9Eu;
            pr_vm_cbw(vm);
            pc = 0x2B9Fu; break;
        case 0x2B9Fu:
            vm->cpu.ip = 0x2B9Fu;
            vm->cpu.dx = (uint16_t)(0x0038u);
            pc = 0x2BA2u; break;
        case 0x2BA2u:
            vm->cpu.ip = 0x2BA2u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2BA4u; break;
        case 0x2BA4u:
            vm->cpu.ip = 0x2BA4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2BA6u; break;
        case 0x2BA6u:
            vm->cpu.ip = 0x2BA6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x2BA8u; break;
        case 0x2BA8u:
            vm->cpu.ip = 0x2BA8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Bu)));
            pc = 0x2BACu; break;
        case 0x2BACu:
            vm->cpu.ip = 0x2BACu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Du)));
            pc = 0x2BB0u; break;
        case 0x2BB0u:
            vm->cpu.ip = 0x2BB0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2BB3u; break;
        case 0x2BB3u:
            vm->cpu.ip = 0x2BB3u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AEu)));
            pc = 0x2BB8u; break;
        case 0x2BB8u:
            vm->cpu.ip = 0x2BB8u;
            pc = pr_cc_l(&vm->cpu) ? 0x2BCDu : 0x2BBAu; break;
        case 0x2BBAu:
            vm->cpu.ip = 0x2BBAu;
            pc = pr_cc_g(&vm->cpu) ? 0x2BC3u : 0x2BBCu; break;
        case 0x2BBCu:
            vm->cpu.ip = 0x2BBCu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ACu)));
            pc = 0x2BC1u; break;
        case 0x2BC1u:
            vm->cpu.ip = 0x2BC1u;
            pc = pr_cc_be(&vm->cpu) ? 0x2BCDu : 0x2BC3u; break;
        case 0x2BC3u:
            vm->cpu.ip = 0x2BC3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x470Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2BC8u; break;
        case 0x2BC8u:
            vm->cpu.ip = 0x2BC8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2BCDu : 0x2BCAu; break;
        case 0x2BCAu:
            vm->cpu.ip = 0x2BCAu;
            pc = 0x2C7Du; break;
        case 0x2BCDu:
            vm->cpu.ip = 0x2BCDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x2BD0u; break;
        case 0x2BD0u:
            vm->cpu.ip = 0x2BD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x2BD2u; break;
        case 0x2BD2u:
            vm->cpu.ip = 0x2BD2u;
            pr_vm_cbw(vm);
            pc = 0x2BD3u; break;
        case 0x2BD3u:
            vm->cpu.ip = 0x2BD3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2BD5u; break;
        case 0x2BD5u:
            vm->cpu.ip = 0x2BD5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2BD7u; break;
        case 0x2BD7u:
            vm->cpu.ip = 0x2BD7u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2BD9u; break;
        case 0x2BD9u:
            vm->cpu.ip = 0x2BD9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2BDCu; break;
        case 0x2BDCu:
            vm->cpu.ip = 0x2BDCu;
            pr_vm_cbw(vm);
            pc = 0x2BDDu; break;
        case 0x2BDDu:
            vm->cpu.ip = 0x2BDDu;
            vm->cpu.dx = (uint16_t)(0x0038u);
            pc = 0x2BE0u; break;
        case 0x2BE0u:
            vm->cpu.ip = 0x2BE0u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2BE2u; break;
        case 0x2BE2u:
            vm->cpu.ip = 0x2BE2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2BE4u; break;
        case 0x2BE4u:
            vm->cpu.ip = 0x2BE4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x2BE6u; break;
        case 0x2BE6u:
            vm->cpu.ip = 0x2BE6u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x409Du);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2BEBu; break;
        case 0x2BEBu:
            vm->cpu.ip = 0x2BEBu;
            pc = pr_cc_g(&vm->cpu) ? 0x2BFCu : 0x2BEDu; break;
        case 0x2BEDu:
            vm->cpu.ip = 0x2BEDu;
            pc = pr_cc_ge(&vm->cpu) ? 0x2BF2u : 0x2BEFu; break;
        case 0x2BEFu:
            vm->cpu.ip = 0x2BEFu;
            pc = 0x2C7Du; break;
        case 0x2BF2u:
            vm->cpu.ip = 0x2BF2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x409Bu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2BF7u; break;
        case 0x2BF7u:
            vm->cpu.ip = 0x2BF7u;
            pc = pr_cc_a(&vm->cpu) ? 0x2BFCu : 0x2BF9u; break;
        case 0x2BF9u:
            vm->cpu.ip = 0x2BF9u;
            pc = 0x2C7Du; break;
        case 0x2BFCu:
            vm->cpu.ip = 0x2BFCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2BFFu; break;
        case 0x2BFFu:
            vm->cpu.ip = 0x2BFFu;
            pr_vm_cbw(vm);
            pc = 0x2C00u; break;
        case 0x2C00u:
            vm->cpu.ip = 0x2C00u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2C02u; break;
        case 0x2C02u:
            vm->cpu.ip = 0x2C02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x05DEu))));
            pc = 0x2C06u; break;
        case 0x2C06u:
            vm->cpu.ip = 0x2C06u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2C09u; break;
        case 0x2C09u:
            vm->cpu.ip = 0x2C09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x2C0Cu; break;
        case 0x2C0Cu:
            vm->cpu.ip = 0x2C0Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x2C0Eu; break;
        case 0x2C0Eu:
            vm->cpu.ip = 0x2C0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x2C10u; break;
        case 0x2C10u:
            vm->cpu.ip = 0x2C10u;
            pr_vm_cbw(vm);
            pc = 0x2C11u; break;
        case 0x2C11u:
            vm->cpu.ip = 0x2C11u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2C13u; break;
        case 0x2C13u:
            vm->cpu.ip = 0x2C13u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2C15u; break;
        case 0x2C15u:
            vm->cpu.ip = 0x2C15u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2C17u; break;
        case 0x2C17u:
            vm->cpu.ip = 0x2C17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2C1Au; break;
        case 0x2C1Au:
            vm->cpu.ip = 0x2C1Au;
            pr_vm_cbw(vm);
            pc = 0x2C1Bu; break;
        case 0x2C1Bu:
            vm->cpu.ip = 0x2C1Bu;
            vm->cpu.dx = (uint16_t)(0x0038u);
            pc = 0x2C1Eu; break;
        case 0x2C1Eu:
            vm->cpu.ip = 0x2C1Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2C20u; break;
        case 0x2C20u:
            vm->cpu.ip = 0x2C20u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2C22u; break;
        case 0x2C22u:
            vm->cpu.ip = 0x2C22u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x2C24u; break;
        case 0x2C24u:
            vm->cpu.ip = 0x2C24u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Bu)));
            pc = 0x2C28u; break;
        case 0x2C28u:
            vm->cpu.ip = 0x2C28u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x409Du)));
            pc = 0x2C2Cu; break;
        case 0x2C2Cu:
            vm->cpu.ip = 0x2C2Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x2C2Fu; break;
        case 0x2C2Fu:
            vm->cpu.ip = 0x2C2Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x2C32u; break;
        case 0x2C32u:
            vm->cpu.ip = 0x2C32u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2C36u; break;
        case 0x2C36u:
            vm->cpu.ip = 0x2C36u;
            pc = pr_cc_g(&vm->cpu) ? 0x2C40u : 0x2C38u; break;
        case 0x2C38u:
            vm->cpu.ip = 0x2C38u;
            pc = pr_cc_l(&vm->cpu) ? 0x2C7Du : 0x2C3Au; break;
        case 0x2C3Au:
            vm->cpu.ip = 0x2C3Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2C3Eu; break;
        case 0x2C3Eu:
            vm->cpu.ip = 0x2C3Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x2C7Du : 0x2C40u; break;
        case 0x2C40u:
            vm->cpu.ip = 0x2C40u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2C43u; break;
        case 0x2C43u:
            vm->cpu.ip = 0x2C43u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ACu)));
            pc = 0x2C48u; break;
        case 0x2C48u:
            vm->cpu.ip = 0x2C48u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AEu)));
            pc = 0x2C4Du; break;
        case 0x2C4Du:
            vm->cpu.ip = 0x2C4Du;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2C50u; break;
        case 0x2C50u:
            vm->cpu.ip = 0x2C50u;
            pc = pr_cc_g(&vm->cpu) ? 0x2C59u : 0x2C52u; break;
        case 0x2C52u:
            vm->cpu.ip = 0x2C52u;
            pc = pr_cc_l(&vm->cpu) ? 0x2C7Du : 0x2C54u; break;
        case 0x2C54u:
            vm->cpu.ip = 0x2C54u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2C57u; break;
        case 0x2C57u:
            vm->cpu.ip = 0x2C57u;
            pc = pr_cc_b(&vm->cpu) ? 0x2C7Du : 0x2C59u; break;
        case 0x2C59u:
            vm->cpu.ip = 0x2C59u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2C5Cu; break;
        case 0x2C5Cu:
            vm->cpu.ip = 0x2C5Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2C5Fu; break;
        case 0x2C5Fu:
            vm->cpu.ip = 0x2C5Fu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x2C62u; break;
        case 0x2C62u:
            vm->cpu.ip = 0x2C62u;
            pc = pr_cc_g(&vm->cpu) ? 0x2C6Bu : 0x2C64u; break;
        case 0x2C64u:
            vm->cpu.ip = 0x2C64u;
            pc = pr_cc_l(&vm->cpu) ? 0x2C7Du : 0x2C66u; break;
        case 0x2C66u:
            vm->cpu.ip = 0x2C66u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2C69u; break;
        case 0x2C69u:
            vm->cpu.ip = 0x2C69u;
            pc = pr_cc_be(&vm->cpu) ? 0x2C7Du : 0x2C6Bu; break;
        case 0x2C6Bu:
            vm->cpu.ip = 0x2C6Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2C6Eu; break;
        case 0x2C6Eu:
            vm->cpu.ip = 0x2C6Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2C71u; break;
        case 0x2C71u:
            vm->cpu.ip = 0x2C71u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x2C74u; break;
        case 0x2C74u:
            vm->cpu.ip = 0x2C74u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x2C77u; break;
        case 0x2C77u:
            vm->cpu.ip = 0x2C77u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x2C7Au; break;
        case 0x2C7Au:
            vm->cpu.ip = 0x2C7Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x2C7Du; break;
        case 0x2C7Du:
            vm->cpu.ip = 0x2C7Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2C81u; break;
        case 0x2C81u:
            vm->cpu.ip = 0x2C81u;
            pc = pr_cc_e(&vm->cpu) ? 0x2C86u : 0x2C83u; break;
        case 0x2C83u:
            vm->cpu.ip = 0x2C83u;
            pc = 0x2A3Cu; break;
        case 0x2C86u:
            vm->cpu.ip = 0x2C86u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2C8Au; break;
        case 0x2C8Au:
            vm->cpu.ip = 0x2C8Au;
            pc = pr_cc_g(&vm->cpu) ? 0x2C94u : 0x2C8Cu; break;
        case 0x2C8Cu:
            vm->cpu.ip = 0x2C8Cu;
            pc = pr_cc_l(&vm->cpu) ? 0x2CA7u : 0x2C8Eu; break;
        case 0x2C8Eu:
            vm->cpu.ip = 0x2C8Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2C92u; break;
        case 0x2C92u:
            vm->cpu.ip = 0x2C92u;
            pc = pr_cc_be(&vm->cpu) ? 0x2CA7u : 0x2C94u; break;
        case 0x2C94u:
            vm->cpu.ip = 0x2C94u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2C97u; break;
        case 0x2C97u:
            vm->cpu.ip = 0x2C97u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x2C9Au; break;
        case 0x2C9Au:
            vm->cpu.ip = 0x2C9Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2C9Du; break;
        case 0x2C9Du:
            vm->cpu.ip = 0x2C9Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ACu), (uint16_t)(vm->cpu.ax));
            pc = 0x2CA2u; break;
        case 0x2CA2u:
            vm->cpu.ip = 0x2CA2u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2CA7u; break;
        case 0x2CA7u:
            vm->cpu.ip = 0x2CA7u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x470Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2CACu; break;
        case 0x2CACu:
            vm->cpu.ip = 0x2CACu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D08u : 0x2CAEu; break;
        case 0x2CAEu:
            vm->cpu.ip = 0x2CAEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x2CB1u; break;
        case 0x2CB1u:
            vm->cpu.ip = 0x2CB1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2CB3u; break;
        case 0x2CB3u:
            vm->cpu.ip = 0x2CB3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2CB7u; break;
        case 0x2CB7u:
            vm->cpu.ip = 0x2CB7u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0550u))));
            pc = 0x2CBCu; break;
        case 0x2CBCu:
            vm->cpu.ip = 0x2CBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2CBEu; break;
        case 0x2CBEu:
            vm->cpu.ip = 0x2CBEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2CDCu : 0x2CC0u; break;
        case 0x2CC0u:
            vm->cpu.ip = 0x2CC0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x2CC3u; break;
        case 0x2CC3u:
            vm->cpu.ip = 0x2CC3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2CC4u; break;
        case 0x2CC4u:
            vm->cpu.ip = 0x2CC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2CC5u; break;
        case 0x2CC5u:
            vm->cpu.ip = 0x2CC5u;
            vm->cpu.di = (uint16_t)(0x2925u);
            pc = 0x2CC8u; break;
        case 0x2CC8u:
            vm->cpu.ip = 0x2CC8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2CC9u; break;
        case 0x2CC9u:
            vm->cpu.ip = 0x2CC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2CCAu; break;
        case 0x2CCAu:
            vm->cpu.ip = 0x2CCAu;
            st = pr_vm_call_far(vm, 0x2CCFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CCFu:
            vm->cpu.ip = 0x2CCFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x2CD1u; break;
        case 0x2CD1u:
            vm->cpu.ip = 0x2CD1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CD2u; break;
        case 0x2CD2u:
            vm->cpu.ip = 0x2CD2u;
            st = pr_vm_call_far(vm, 0x2CD7u, 0x0709u, 0x0D68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CD7u:
            vm->cpu.ip = 0x2CD7u;
            pc = 0x304Bu; break;
        case 0x2CDCu:
            vm->cpu.ip = 0x2CDCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2CDFu; break;
        case 0x2CDFu:
            vm->cpu.ip = 0x2CDFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2CE1u; break;
        case 0x2CE1u:
            vm->cpu.ip = 0x2CE1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2CE5u; break;
        case 0x2CE5u:
            vm->cpu.ip = 0x2CE5u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0550u))));
            pc = 0x2CEAu; break;
        case 0x2CEAu:
            vm->cpu.ip = 0x2CEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2CECu; break;
        case 0x2CECu:
            vm->cpu.ip = 0x2CECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D08u : 0x2CEEu; break;
        case 0x2CEEu:
            vm->cpu.ip = 0x2CEEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC9u));
            pc = 0x2CF1u; break;
        case 0x2CF1u:
            vm->cpu.ip = 0x2CF1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2CF2u; break;
        case 0x2CF2u:
            vm->cpu.ip = 0x2CF2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2CF3u; break;
        case 0x2CF3u:
            vm->cpu.ip = 0x2CF3u;
            vm->cpu.di = (uint16_t)(0x2944u);
            pc = 0x2CF6u; break;
        case 0x2CF6u:
            vm->cpu.ip = 0x2CF6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2CF7u; break;
        case 0x2CF7u:
            vm->cpu.ip = 0x2CF7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2CF8u; break;
        case 0x2CF8u:
            vm->cpu.ip = 0x2CF8u;
            st = pr_vm_call_far(vm, 0x2CFDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CFDu:
            vm->cpu.ip = 0x2CFDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x2CFFu; break;
        case 0x2CFFu:
            vm->cpu.ip = 0x2CFFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D00u; break;
        case 0x2D00u:
            vm->cpu.ip = 0x2D00u;
            st = pr_vm_call_far(vm, 0x2D05u, 0x0709u, 0x0D68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D05u:
            vm->cpu.ip = 0x2D05u;
            pc = 0x304Bu; break;
        case 0x2D08u:
            vm->cpu.ip = 0x2D08u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x470Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D0Du; break;
        case 0x2D0Du:
            vm->cpu.ip = 0x2D0Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D22u : 0x2D0Fu; break;
        case 0x2D0Fu:
            vm->cpu.ip = 0x2D0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2D12u; break;
        case 0x2D12u:
            vm->cpu.ip = 0x2D12u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2D14u; break;
        case 0x2D14u:
            vm->cpu.ip = 0x2D14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2D18u; break;
        case 0x2D18u:
            vm->cpu.ip = 0x2D18u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0550u))));
            pc = 0x2D1Du; break;
        case 0x2D1Du:
            vm->cpu.ip = 0x2D1Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2D20u; break;
        case 0x2D20u:
            vm->cpu.ip = 0x2D20u;
            pc = 0x2D28u; break;
        case 0x2D22u:
            vm->cpu.ip = 0x2D22u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2D25u; break;
        case 0x2D25u:
            vm->cpu.ip = 0x2D25u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2D28u; break;
        case 0x2D28u:
            vm->cpu.ip = 0x2D28u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2D2Au; break;
        case 0x2D2Au:
            vm->cpu.ip = 0x2D2Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D2Bu; break;
        case 0x2D2Bu:
            vm->cpu.ip = 0x2D2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2D2Du; break;
        case 0x2D2Du:
            vm->cpu.ip = 0x2D2Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D2Eu; break;
        case 0x2D2Eu:
            vm->cpu.ip = 0x2D2Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2D30u; break;
        case 0x2D30u:
            vm->cpu.ip = 0x2D30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D31u; break;
        case 0x2D31u:
            vm->cpu.ip = 0x2D31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2D33u; break;
        case 0x2D33u:
            vm->cpu.ip = 0x2D33u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D34u; break;
        case 0x2D34u:
            vm->cpu.ip = 0x2D34u;
            st = pr_vm_call_far(vm, 0x2D39u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D39u:
            vm->cpu.ip = 0x2D39u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x04u));
            pc = 0x2D3Du; break;
        case 0x2D3Du:
            vm->cpu.ip = 0x2D3Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2D41u; break;
        case 0x2D41u:
            vm->cpu.ip = 0x2D41u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2D45u; break;
        case 0x2D45u:
            vm->cpu.ip = 0x2D45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2D47u; break;
        case 0x2D47u:
            vm->cpu.ip = 0x2D47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D48u; break;
        case 0x2D48u:
            vm->cpu.ip = 0x2D48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x2D4Bu; break;
        case 0x2D4Bu:
            vm->cpu.ip = 0x2D4Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D4Cu; break;
        case 0x2D4Cu:
            vm->cpu.ip = 0x2D4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2D4Eu; break;
        case 0x2D4Eu:
            vm->cpu.ip = 0x2D4Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D4Fu; break;
        case 0x2D4Fu:
            vm->cpu.ip = 0x2D4Fu;
            st = pr_vm_call_far(vm, 0x2D54u, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D54u:
            vm->cpu.ip = 0x2D54u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2D57u; break;
        case 0x2D57u:
            vm->cpu.ip = 0x2D57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x2D5Au; break;
        case 0x2D5Au:
            vm->cpu.ip = 0x2D5Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2D5Cu; break;
        case 0x2D5Cu:
            vm->cpu.ip = 0x2D5Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x2D5Fu; break;
        case 0x2D5Fu:
            vm->cpu.ip = 0x2D5Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D60u; break;
        case 0x2D60u:
            vm->cpu.ip = 0x2D60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x2D63u; break;
        case 0x2D63u:
            vm->cpu.ip = 0x2D63u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D64u; break;
        case 0x2D64u:
            vm->cpu.ip = 0x2D64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2D66u; break;
        case 0x2D66u:
            vm->cpu.ip = 0x2D66u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D67u; break;
        case 0x2D67u:
            vm->cpu.ip = 0x2D67u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD1u));
            pc = 0x2D6Au; break;
        case 0x2D6Au:
            vm->cpu.ip = 0x2D6Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2D6Bu; break;
        case 0x2D6Bu:
            vm->cpu.ip = 0x2D6Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2D6Cu; break;
        case 0x2D6Cu:
            vm->cpu.ip = 0x2D6Cu;
            vm->cpu.di = (uint16_t)(0x295Au);
            pc = 0x2D6Fu; break;
        case 0x2D6Fu:
            vm->cpu.ip = 0x2D6Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2D70u; break;
        case 0x2D70u:
            vm->cpu.ip = 0x2D70u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2D71u; break;
        case 0x2D71u:
            vm->cpu.ip = 0x2D71u;
            st = pr_vm_call_far(vm, 0x2D76u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D76u:
            vm->cpu.ip = 0x2D76u;
            st = pr_vm_call_far(vm, 0x2D7Bu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D7Bu:
            vm->cpu.ip = 0x2D7Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x00u));
            pc = 0x2D7Fu; break;
        case 0x2D7Fu:
            vm->cpu.ip = 0x2D7Fu;
            pc = 0x2D84u; break;
        case 0x2D81u:
            vm->cpu.ip = 0x2D81u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2D84u; break;
        case 0x2D84u:
            vm->cpu.ip = 0x2D84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2D87u; break;
        case 0x2D87u:
            vm->cpu.ip = 0x2D87u;
            pr_vm_cbw(vm);
            pc = 0x2D88u; break;
        case 0x2D88u:
            vm->cpu.ip = 0x2D88u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2D8Bu; break;
        case 0x2D8Bu:
            vm->cpu.ip = 0x2D8Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2D8Du; break;
        case 0x2D8Du:
            vm->cpu.ip = 0x2D8Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D93u; break;
        case 0x2D93u:
            vm->cpu.ip = 0x2D93u;
            pc = pr_cc_g(&vm->cpu) ? 0x2D98u : 0x2D95u; break;
        case 0x2D95u:
            vm->cpu.ip = 0x2D95u;
            pc = 0x2E77u; break;
        case 0x2D98u:
            vm->cpu.ip = 0x2D98u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2D9Bu; break;
        case 0x2D9Bu:
            vm->cpu.ip = 0x2D9Bu;
            pr_vm_cbw(vm);
            pc = 0x2D9Cu; break;
        case 0x2D9Cu:
            vm->cpu.ip = 0x2D9Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2D9Eu; break;
        case 0x2D9Eu:
            vm->cpu.ip = 0x2D9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x05DEu))));
            pc = 0x2DA2u; break;
        case 0x2DA2u:
            vm->cpu.ip = 0x2DA2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)))));
            pc = 0x2DA5u; break;
        case 0x2DA5u:
            vm->cpu.ip = 0x2DA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2DA7u; break;
        case 0x2DA7u:
            vm->cpu.ip = 0x2DA7u;
            pc = pr_cc_a(&vm->cpu) ? 0x2DACu : 0x2DA9u; break;
        case 0x2DA9u:
            vm->cpu.ip = 0x2DA9u;
            pc = 0x2E77u; break;
        case 0x2DACu:
            vm->cpu.ip = 0x2DACu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2DAFu; break;
        case 0x2DAFu:
            vm->cpu.ip = 0x2DAFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2DB3u; break;
        case 0x2DB3u:
            vm->cpu.ip = 0x2DB3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2E17u : 0x2DB5u; break;
        case 0x2DB5u:
            vm->cpu.ip = 0x2DB5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x2DB7u; break;
        case 0x2DB7u:
            vm->cpu.ip = 0x2DB7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DB8u; break;
        case 0x2DB8u:
            vm->cpu.ip = 0x2DB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x2DBBu; break;
        case 0x2DBBu:
            vm->cpu.ip = 0x2DBBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DBCu; break;
        case 0x2DBCu:
            vm->cpu.ip = 0x2DBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2DBEu; break;
        case 0x2DBEu:
            vm->cpu.ip = 0x2DBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DBFu; break;
        case 0x2DBFu:
            vm->cpu.ip = 0x2DBFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDDFu));
            pc = 0x2DC3u; break;
        case 0x2DC3u:
            vm->cpu.ip = 0x2DC3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2DC4u; break;
        case 0x2DC4u:
            vm->cpu.ip = 0x2DC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2DC5u; break;
        case 0x2DC5u:
            vm->cpu.ip = 0x2DC5u;
            vm->cpu.di = (uint16_t)(0x2968u);
            pc = 0x2DC8u; break;
        case 0x2DC8u:
            vm->cpu.ip = 0x2DC8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2DC9u; break;
        case 0x2DC9u:
            vm->cpu.ip = 0x2DC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2DCAu; break;
        case 0x2DCAu:
            vm->cpu.ip = 0x2DCAu;
            st = pr_vm_call_far(vm, 0x2DCFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DCFu:
            vm->cpu.ip = 0x2DCFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDFu));
            pc = 0x2DD3u; break;
        case 0x2DD3u:
            vm->cpu.ip = 0x2DD3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2DD4u; break;
        case 0x2DD4u:
            vm->cpu.ip = 0x2DD4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2DD5u; break;
        case 0x2DD5u:
            vm->cpu.ip = 0x2DD5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2DD8u; break;
        case 0x2DD8u:
            vm->cpu.ip = 0x2DD8u;
            pr_vm_cbw(vm);
            pc = 0x2DD9u; break;
        case 0x2DD9u:
            vm->cpu.ip = 0x2DD9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2DDCu; break;
        case 0x2DDCu:
            vm->cpu.ip = 0x2DDCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2DDEu; break;
        case 0x2DDEu:
            vm->cpu.ip = 0x2DDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x2DE3u; break;
        case 0x2DE3u:
            vm->cpu.ip = 0x2DE3u;
            pr_vm_cbw(vm);
            pc = 0x2DE4u; break;
        case 0x2DE4u:
            vm->cpu.ip = 0x2DE4u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2DE5u; break;
        case 0x2DE5u:
            vm->cpu.ip = 0x2DE5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DE6u; break;
        case 0x2DE6u:
            vm->cpu.ip = 0x2DE6u;
            st = pr_vm_call_far(vm, 0x2DEBu, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DEBu:
            vm->cpu.ip = 0x2DEBu;
            st = pr_vm_call_far(vm, 0x2DF0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DF0u:
            vm->cpu.ip = 0x2DF0u;
            vm->cpu.di = (uint16_t)(0x2975u);
            pc = 0x2DF3u; break;
        case 0x2DF3u:
            vm->cpu.ip = 0x2DF3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2DF4u; break;
        case 0x2DF4u:
            vm->cpu.ip = 0x2DF4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2DF5u; break;
        case 0x2DF5u:
            vm->cpu.ip = 0x2DF5u;
            st = pr_vm_call_far(vm, 0x2DFAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DFAu:
            vm->cpu.ip = 0x2DFAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2DFDu; break;
        case 0x2DFDu:
            vm->cpu.ip = 0x2DFDu;
            pr_vm_cbw(vm);
            pc = 0x2DFEu; break;
        case 0x2DFEu:
            vm->cpu.ip = 0x2DFEu;
            vm->cpu.dx = (uint16_t)(0x001Bu);
            pc = 0x2E01u; break;
        case 0x2E01u:
            vm->cpu.ip = 0x2E01u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2E03u; break;
        case 0x2E03u:
            vm->cpu.ip = 0x2E03u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2E05u; break;
        case 0x2E05u:
            vm->cpu.ip = 0x2E05u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0D38u));
            pc = 0x2E09u; break;
        case 0x2E09u:
            vm->cpu.ip = 0x2E09u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2E0Au; break;
        case 0x2E0Au:
            vm->cpu.ip = 0x2E0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E0Bu; break;
        case 0x2E0Bu:
            vm->cpu.ip = 0x2E0Bu;
            st = pr_vm_call_far(vm, 0x2E10u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E10u:
            vm->cpu.ip = 0x2E10u;
            st = pr_vm_call_far(vm, 0x2E15u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E15u:
            vm->cpu.ip = 0x2E15u;
            pc = 0x2E77u; break;
        case 0x2E17u:
            vm->cpu.ip = 0x2E17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x2E19u; break;
        case 0x2E19u:
            vm->cpu.ip = 0x2E19u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E1Au; break;
        case 0x2E1Au:
            vm->cpu.ip = 0x2E1Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x2E1Du; break;
        case 0x2E1Du:
            vm->cpu.ip = 0x2E1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E1Eu; break;
        case 0x2E1Eu:
            vm->cpu.ip = 0x2E1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2E20u; break;
        case 0x2E20u:
            vm->cpu.ip = 0x2E20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E21u; break;
        case 0x2E21u:
            vm->cpu.ip = 0x2E21u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDDFu));
            pc = 0x2E25u; break;
        case 0x2E25u:
            vm->cpu.ip = 0x2E25u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2E26u; break;
        case 0x2E26u:
            vm->cpu.ip = 0x2E26u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E27u; break;
        case 0x2E27u:
            vm->cpu.ip = 0x2E27u;
            vm->cpu.di = (uint16_t)(0x2977u);
            pc = 0x2E2Au; break;
        case 0x2E2Au:
            vm->cpu.ip = 0x2E2Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E2Bu; break;
        case 0x2E2Bu:
            vm->cpu.ip = 0x2E2Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E2Cu; break;
        case 0x2E2Cu:
            vm->cpu.ip = 0x2E2Cu;
            st = pr_vm_call_far(vm, 0x2E31u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E31u:
            vm->cpu.ip = 0x2E31u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDFu));
            pc = 0x2E35u; break;
        case 0x2E35u:
            vm->cpu.ip = 0x2E35u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2E36u; break;
        case 0x2E36u:
            vm->cpu.ip = 0x2E36u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E37u; break;
        case 0x2E37u:
            vm->cpu.ip = 0x2E37u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2E3Au; break;
        case 0x2E3Au:
            vm->cpu.ip = 0x2E3Au;
            pr_vm_cbw(vm);
            pc = 0x2E3Bu; break;
        case 0x2E3Bu:
            vm->cpu.ip = 0x2E3Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2E3Eu; break;
        case 0x2E3Eu:
            vm->cpu.ip = 0x2E3Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2E40u; break;
        case 0x2E40u:
            vm->cpu.ip = 0x2E40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x2E45u; break;
        case 0x2E45u:
            vm->cpu.ip = 0x2E45u;
            pr_vm_cbw(vm);
            pc = 0x2E46u; break;
        case 0x2E46u:
            vm->cpu.ip = 0x2E46u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2E47u; break;
        case 0x2E47u:
            vm->cpu.ip = 0x2E47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E48u; break;
        case 0x2E48u:
            vm->cpu.ip = 0x2E48u;
            st = pr_vm_call_far(vm, 0x2E4Du, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E4Du:
            vm->cpu.ip = 0x2E4Du;
            st = pr_vm_call_far(vm, 0x2E52u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E52u:
            vm->cpu.ip = 0x2E52u;
            vm->cpu.di = (uint16_t)(0x2975u);
            pc = 0x2E55u; break;
        case 0x2E55u:
            vm->cpu.ip = 0x2E55u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E56u; break;
        case 0x2E56u:
            vm->cpu.ip = 0x2E56u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E57u; break;
        case 0x2E57u:
            vm->cpu.ip = 0x2E57u;
            st = pr_vm_call_far(vm, 0x2E5Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E5Cu:
            vm->cpu.ip = 0x2E5Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2E5Fu; break;
        case 0x2E5Fu:
            vm->cpu.ip = 0x2E5Fu;
            pr_vm_cbw(vm);
            pc = 0x2E60u; break;
        case 0x2E60u:
            vm->cpu.ip = 0x2E60u;
            vm->cpu.dx = (uint16_t)(0x001Bu);
            pc = 0x2E63u; break;
        case 0x2E63u:
            vm->cpu.ip = 0x2E63u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2E65u; break;
        case 0x2E65u:
            vm->cpu.ip = 0x2E65u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2E67u; break;
        case 0x2E67u:
            vm->cpu.ip = 0x2E67u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0D38u));
            pc = 0x2E6Bu; break;
        case 0x2E6Bu:
            vm->cpu.ip = 0x2E6Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2E6Cu; break;
        case 0x2E6Cu:
            vm->cpu.ip = 0x2E6Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E6Du; break;
        case 0x2E6Du:
            vm->cpu.ip = 0x2E6Du;
            st = pr_vm_call_far(vm, 0x2E72u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E72u:
            vm->cpu.ip = 0x2E72u;
            st = pr_vm_call_far(vm, 0x2E77u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E77u:
            vm->cpu.ip = 0x2E77u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2E7Bu; break;
        case 0x2E7Bu:
            vm->cpu.ip = 0x2E7Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x2E80u : 0x2E7Du; break;
        case 0x2E7Du:
            vm->cpu.ip = 0x2E7Du;
            pc = 0x2D81u; break;
        case 0x2E80u:
            vm->cpu.ip = 0x2E80u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x2E83u; break;
        case 0x2E83u:
            vm->cpu.ip = 0x2E83u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2E84u; break;
        case 0x2E84u:
            vm->cpu.ip = 0x2E84u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E85u; break;
        case 0x2E85u:
            vm->cpu.ip = 0x2E85u;
            vm->cpu.di = (uint16_t)(0x2984u);
            pc = 0x2E88u; break;
        case 0x2E88u:
            vm->cpu.ip = 0x2E88u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E89u; break;
        case 0x2E89u:
            vm->cpu.ip = 0x2E89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E8Au; break;
        case 0x2E8Au:
            vm->cpu.ip = 0x2E8Au;
            st = pr_vm_call_far(vm, 0x2E8Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E8Fu:
            vm->cpu.ip = 0x2E8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x2E91u; break;
        case 0x2E91u:
            vm->cpu.ip = 0x2E91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E92u; break;
        case 0x2E92u:
            vm->cpu.ip = 0x2E92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2E94u; break;
        case 0x2E94u:
            vm->cpu.ip = 0x2E94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E95u; break;
        case 0x2E95u:
            vm->cpu.ip = 0x2E95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x2E97u; break;
        case 0x2E97u:
            vm->cpu.ip = 0x2E97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E98u; break;
        case 0x2E98u:
            vm->cpu.ip = 0x2E98u;
            st = pr_vm_call_far(vm, 0x2E9Du, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E9Du:
            vm->cpu.ip = 0x2E9Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x2E9Fu; break;
        case 0x2E9Fu:
            vm->cpu.ip = 0x2E9Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x2EA4u : 0x2EA1u; break;
        case 0x2EA1u:
            vm->cpu.ip = 0x2EA1u;
            pc = 0x304Bu; break;
        case 0x2EA4u:
            vm->cpu.ip = 0x2EA4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x2EA7u; break;
        case 0x2EA7u:
            vm->cpu.ip = 0x2EA7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2EA8u; break;
        case 0x2EA8u:
            vm->cpu.ip = 0x2EA8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2EA9u; break;
        case 0x2EA9u:
            vm->cpu.ip = 0x2EA9u;
            vm->cpu.di = (uint16_t)(0x299Bu);
            pc = 0x2EACu; break;
        case 0x2EACu:
            vm->cpu.ip = 0x2EACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2EADu; break;
        case 0x2EADu:
            vm->cpu.ip = 0x2EADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2EAEu; break;
        case 0x2EAEu:
            vm->cpu.ip = 0x2EAEu;
            st = pr_vm_call_far(vm, 0x2EB3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2EB3u:
            vm->cpu.ip = 0x2EB3u;
            st = pr_vm_call_far(vm, 0x2EB8u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2EB8u:
            vm->cpu.ip = 0x2EB8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x470Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2EBDu; break;
        case 0x2EBDu:
            vm->cpu.ip = 0x2EBDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2ED2u : 0x2EBFu; break;
        case 0x2EBFu:
            vm->cpu.ip = 0x2EBFu;
            vm->cpu.ax = (uint16_t)(0x03E8u);
            pc = 0x2EC2u; break;
        case 0x2EC2u:
            vm->cpu.ip = 0x2EC2u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2EC4u; break;
        case 0x2EC4u:
            vm->cpu.ip = 0x2EC4u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2EC5u; break;
        case 0x2EC5u:
            vm->cpu.ip = 0x2EC5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EC6u; break;
        case 0x2EC6u:
            vm->cpu.ip = 0x2EC6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2ECAu; break;
        case 0x2ECAu:
            vm->cpu.ip = 0x2ECAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2ECEu; break;
        case 0x2ECEu:
            vm->cpu.ip = 0x2ECEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2ECFu; break;
        case 0x2ECFu:
            vm->cpu.ip = 0x2ECFu;
            st = pr_vm_call_near(vm, 0x2ED2u, 0x42EDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ED2u:
            vm->cpu.ip = 0x2ED2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x2ED6u; break;
        case 0x2ED6u:
            vm->cpu.ip = 0x2ED6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2ED9u; break;
        case 0x2ED9u:
            vm->cpu.ip = 0x2ED9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Bu))));
            pc = 0x2EDEu; break;
        case 0x2EDEu:
            vm->cpu.ip = 0x2EDEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2EE1u; break;
        case 0x2EE1u:
            vm->cpu.ip = 0x2EE1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x00u));
            pc = 0x2EE5u; break;
        case 0x2EE5u:
            vm->cpu.ip = 0x2EE5u;
            pc = 0x2EEAu; break;
        case 0x2EE7u:
            vm->cpu.ip = 0x2EE7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2EEAu; break;
        case 0x2EEAu:
            vm->cpu.ip = 0x2EEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2EEDu; break;
        case 0x2EEDu:
            vm->cpu.ip = 0x2EEDu;
            pr_vm_cbw(vm);
            pc = 0x2EEEu; break;
        case 0x2EEEu:
            vm->cpu.ip = 0x2EEEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2EF1u; break;
        case 0x2EF1u:
            vm->cpu.ip = 0x2EF1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2EF3u; break;
        case 0x2EF3u:
            vm->cpu.ip = 0x2EF3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2EF9u; break;
        case 0x2EF9u:
            vm->cpu.ip = 0x2EF9u;
            pc = pr_cc_le(&vm->cpu) ? 0x2F4Cu : 0x2EFBu; break;
        case 0x2EFBu:
            vm->cpu.ip = 0x2EFBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2EFEu; break;
        case 0x2EFEu:
            vm->cpu.ip = 0x2EFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2F01u; break;
        case 0x2F01u:
            vm->cpu.ip = 0x2F01u;
            pr_vm_cbw(vm);
            pc = 0x2F02u; break;
        case 0x2F02u:
            vm->cpu.ip = 0x2F02u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2F04u; break;
        case 0x2F04u:
            vm->cpu.ip = 0x2F04u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x05DEu))));
            pc = 0x2F08u; break;
        case 0x2F08u:
            vm->cpu.ip = 0x2F08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)))));
            pc = 0x2F0Bu; break;
        case 0x2F0Bu:
            vm->cpu.ip = 0x2F0Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2F0Du; break;
        case 0x2F0Du:
            vm->cpu.ip = 0x2F0Du;
            pc = pr_cc_be(&vm->cpu) ? 0x2F4Cu : 0x2F0Fu; break;
        case 0x2F0Fu:
            vm->cpu.ip = 0x2F0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x2F12u; break;
        case 0x2F12u:
            vm->cpu.ip = 0x2F12u;
            pr_vm_cbw(vm);
            pc = 0x2F13u; break;
        case 0x2F13u:
            vm->cpu.ip = 0x2F13u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F16u; break;
        case 0x2F16u:
            vm->cpu.ip = 0x2F16u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2F18u; break;
        case 0x2F18u:
            vm->cpu.ip = 0x2F18u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2F1Du; break;
        case 0x2F1Du:
            vm->cpu.ip = 0x2F1Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F20u; break;
        case 0x2F20u:
            vm->cpu.ip = 0x2F20u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0074u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2F25u; break;
        case 0x2F25u:
            vm->cpu.ip = 0x2F25u;
            pc = pr_cc_be(&vm->cpu) ? 0x2F4Cu : 0x2F27u; break;
        case 0x2F27u:
            vm->cpu.ip = 0x2F27u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F2Au; break;
        case 0x2F2Au:
            vm->cpu.ip = 0x2F2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0074u))));
            pc = 0x2F2Eu; break;
        case 0x2F2Eu:
            vm->cpu.ip = 0x2F2Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2F30u; break;
        case 0x2F30u:
            vm->cpu.ip = 0x2F30u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2F32u; break;
        case 0x2F32u:
            vm->cpu.ip = 0x2F32u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F35u; break;
        case 0x2F35u:
            vm->cpu.ip = 0x2F35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0075u))));
            pc = 0x2F39u; break;
        case 0x2F39u:
            vm->cpu.ip = 0x2F39u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2F3Bu; break;
        case 0x2F3Bu:
            vm->cpu.ip = 0x2F3Bu;
            pr_vm_cwd(vm);
            pc = 0x2F3Cu; break;
        case 0x2F3Cu:
            vm->cpu.ip = 0x2F3Cu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x2F3Eu; break;
        case 0x2F3Eu:
            vm->cpu.ip = 0x2F3Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F41u; break;
        case 0x2F41u:
            vm->cpu.ip = 0x2F41u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0075u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2F45u; break;
        case 0x2F45u:
            vm->cpu.ip = 0x2F45u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F48u; break;
        case 0x2F48u:
            vm->cpu.ip = 0x2F48u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0074u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2F4Cu; break;
        case 0x2F4Cu:
            vm->cpu.ip = 0x2F4Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2F50u; break;
        case 0x2F50u:
            vm->cpu.ip = 0x2F50u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2EE7u : 0x2F52u; break;
        case 0x2F52u:
            vm->cpu.ip = 0x2F52u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2F56u; break;
        case 0x2F56u:
            vm->cpu.ip = 0x2F56u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2F5Au; break;
        case 0x2F5Au:
            vm->cpu.ip = 0x2F5Au;
            st = pr_vm_call_far(vm, 0x2F5Fu, 0x00ACu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F5Fu:
            vm->cpu.ip = 0x2F5Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F62u; break;
        case 0x2F62u:
            vm->cpu.ip = 0x2F62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Bu))));
            pc = 0x2F67u; break;
        case 0x2F67u:
            vm->cpu.ip = 0x2F67u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x2F6Au; break;
        case 0x2F6Au:
            vm->cpu.ip = 0x2F6Au;
            pc = pr_cc_le(&vm->cpu) ? 0x2FA4u : 0x2F6Cu; break;
        case 0x2F6Cu:
            vm->cpu.ip = 0x2F6Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint16_t)(0xFFFFu));
            pc = 0x2F71u; break;
        case 0x2F71u:
            vm->cpu.ip = 0x2F71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2F73u; break;
        case 0x2F73u:
            vm->cpu.ip = 0x2F73u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F74u; break;
        case 0x2F74u:
            vm->cpu.ip = 0x2F74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2F76u; break;
        case 0x2F76u:
            vm->cpu.ip = 0x2F76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F77u; break;
        case 0x2F77u:
            vm->cpu.ip = 0x2F77u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE5u));
            pc = 0x2F7Au; break;
        case 0x2F7Au:
            vm->cpu.ip = 0x2F7Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F7Bu; break;
        case 0x2F7Bu:
            vm->cpu.ip = 0x2F7Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F7Cu; break;
        case 0x2F7Cu:
            vm->cpu.ip = 0x2F7Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x2F7Fu; break;
        case 0x2F7Fu:
            vm->cpu.ip = 0x2F7Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F80u; break;
        case 0x2F80u:
            vm->cpu.ip = 0x2F80u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F81u; break;
        case 0x2F81u:
            vm->cpu.ip = 0x2F81u;
            st = pr_vm_call_far(vm, 0x2F86u, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F86u:
            vm->cpu.ip = 0x2F86u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2F89u; break;
        case 0x2F89u:
            vm->cpu.ip = 0x2F89u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2F8Du; break;
        case 0x2F8Du:
            vm->cpu.ip = 0x2F8Du;
            pc = pr_cc_a(&vm->cpu) ? 0x2F95u : 0x2F8Fu; break;
        case 0x2F8Fu:
            vm->cpu.ip = 0x2F8Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2F93u; break;
        case 0x2F93u:
            vm->cpu.ip = 0x2F93u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F71u : 0x2F95u; break;
        case 0x2F95u:
            vm->cpu.ip = 0x2F95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x2F98u; break;
        case 0x2F98u:
            vm->cpu.ip = 0x2F98u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2F9Au; break;
        case 0x2F9Au:
            vm->cpu.ip = 0x2F9Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2F9Du; break;
        case 0x2F9Du:
            vm->cpu.ip = 0x2F9Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2F9Fu; break;
        case 0x2F9Fu:
            vm->cpu.ip = 0x2F9Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(0x01u));
            pc = 0x2FA4u; break;
        case 0x2FA4u:
            vm->cpu.ip = 0x2FA4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2FA8u; break;
        case 0x2FA8u:
            vm->cpu.ip = 0x2FA8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2FACu; break;
        case 0x2FACu:
            vm->cpu.ip = 0x2FACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x2FAFu; break;
        case 0x2FAFu:
            vm->cpu.ip = 0x2FAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FB0u; break;
        case 0x2FB0u:
            vm->cpu.ip = 0x2FB0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FB1u; break;
        case 0x2FB1u:
            vm->cpu.ip = 0x2FB1u;
            st = pr_vm_call_near(vm, 0x2FB4u, 0x4235u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FB4u:
            vm->cpu.ip = 0x2FB4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2FB6u; break;
        case 0x2FB6u:
            vm->cpu.ip = 0x2FB6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x2FB9u; break;
        case 0x2FB9u:
            vm->cpu.ip = 0x2FB9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2FBCu; break;
        case 0x2FBCu:
            vm->cpu.ip = 0x2FBCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2FBEu; break;
        case 0x2FBEu:
            vm->cpu.ip = 0x2FBEu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2FC0u; break;
        case 0x2FC0u:
            vm->cpu.ip = 0x2FC0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x2FC3u; break;
        case 0x2FC3u:
            vm->cpu.ip = 0x2FC3u;
            pr_vm_cwd(vm);
            pc = 0x2FC4u; break;
        case 0x2FC4u:
            vm->cpu.ip = 0x2FC4u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x2FC6u; break;
        case 0x2FC6u:
            vm->cpu.ip = 0x2FC6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x2FC9u; break;
        case 0x2FC9u:
            vm->cpu.ip = 0x2FC9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2FCDu; break;
        case 0x2FCDu:
            vm->cpu.ip = 0x2FCDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FD4u : 0x2FCFu; break;
        case 0x2FCFu:
            vm->cpu.ip = 0x2FCFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(0x0001u));
            pc = 0x2FD4u; break;
        case 0x2FD4u:
            vm->cpu.ip = 0x2FD4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x2FD7u; break;
        case 0x2FD7u:
            vm->cpu.ip = 0x2FD7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x2FDAu; break;
        case 0x2FDAu:
            vm->cpu.ip = 0x2FDAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B1u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2FDFu; break;
        case 0x2FDFu:
            vm->cpu.ip = 0x2FDFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2FE3u; break;
        case 0x2FE3u:
            vm->cpu.ip = 0x2FE3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2FE7u; break;
        case 0x2FE7u:
            vm->cpu.ip = 0x2FE7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FE8u; break;
        case 0x2FE8u:
            vm->cpu.ip = 0x2FE8u;
            st = pr_vm_call_near(vm, 0x2FEBu, 0x3F31u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FEBu:
            vm->cpu.ip = 0x2FEBu;
            pr_vm_cbw(vm);
            pc = 0x2FECu; break;
        case 0x2FECu:
            vm->cpu.ip = 0x2FECu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(vm->cpu.ax));
            pc = 0x2FEFu; break;
        case 0x2FEFu:
            vm->cpu.ip = 0x2FEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2FF2u; break;
        case 0x2FF2u:
            vm->cpu.ip = 0x2FF2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2FF4u; break;
        case 0x2FF4u:
            vm->cpu.ip = 0x2FF4u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2FF6u; break;
        case 0x2FF6u:
            vm->cpu.ip = 0x2FF6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x2FF9u; break;
        case 0x2FF9u:
            vm->cpu.ip = 0x2FF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x2FFCu; break;
        case 0x2FFCu:
            vm->cpu.ip = 0x2FFCu;
            pr_vm_cwd(vm);
            pc = 0x2FFDu; break;
        case 0x2FFDu:
            vm->cpu.ip = 0x2FFDu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x2FFFu; break;
        case 0x2FFFu:
            vm->cpu.ip = 0x2FFFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x3002u; break;
        case 0x3002u:
            vm->cpu.ip = 0x3002u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0001u); }
            pc = 0x3006u; break;
        case 0x3006u:
            vm->cpu.ip = 0x3006u;
            pc = pr_cc_ge(&vm->cpu) ? 0x300Du : 0x3008u; break;
        case 0x3008u:
            vm->cpu.ip = 0x3008u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(0x0001u));
            pc = 0x300Du; break;
        case 0x300Du:
            vm->cpu.ip = 0x300Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x3010u; break;
        case 0x3010u:
            vm->cpu.ip = 0x3010u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x3015u; break;
        case 0x3015u:
            vm->cpu.ip = 0x3015u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3017u; break;
        case 0x3017u:
            vm->cpu.ip = 0x3017u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3019u; break;
        case 0x3019u:
            vm->cpu.ip = 0x3019u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x301Cu; break;
        case 0x301Cu:
            vm->cpu.ip = 0x301Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x3020u; break;
        case 0x3020u:
            vm->cpu.ip = 0x3020u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3022u; break;
        case 0x3022u:
            vm->cpu.ip = 0x3022u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x3024u; break;
        case 0x3024u:
            vm->cpu.ip = 0x3024u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3027u; break;
        case 0x3027u:
            vm->cpu.ip = 0x3027u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x302Au; break;
        case 0x302Au:
            vm->cpu.ip = 0x302Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x302Du; break;
        case 0x302Du:
            vm->cpu.ip = 0x302Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x3031u; break;
        case 0x3031u:
            vm->cpu.ip = 0x3031u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x3034u; break;
        case 0x3034u:
            vm->cpu.ip = 0x3034u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3036u; break;
        case 0x3036u:
            vm->cpu.ip = 0x3036u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3038u; break;
        case 0x3038u:
            vm->cpu.ip = 0x3038u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x303Bu; break;
        case 0x303Bu:
            vm->cpu.ip = 0x303Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x303Fu; break;
        case 0x303Fu:
            vm->cpu.ip = 0x303Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3041u; break;
        case 0x3041u:
            vm->cpu.ip = 0x3041u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x3043u; break;
        case 0x3043u:
            vm->cpu.ip = 0x3043u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x3046u; break;
        case 0x3046u:
            vm->cpu.ip = 0x3046u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x304Bu; break;
        case 0x304Bu:
            vm->cpu.ip = 0x304Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x304Du; break;
        case 0x304Du:
            vm->cpu.ip = 0x304Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x304Eu; break;
        case 0x304Eu:
            vm->cpu.ip = 0x304Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_29ae(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006c_29ae(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
