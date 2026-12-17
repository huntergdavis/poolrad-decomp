#include "poolrad/batch16a_vm.h"

/* OVL_001C_0F08: canonical_seg=0x001C entry=0x0F08 reachable_end=0x1085 (381 code B, 457 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0f08(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0F08u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0F08u:
            vm->cpu.ip = 0x0F08u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0112u));
            pc = 0x0F0Fu; break;
        case 0x0F0Fu:
            vm->cpu.ip = 0x0F0Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E4u), (uint8_t)(0x00u));
            pc = 0x0F14u; break;
        case 0x0F14u:
            vm->cpu.ip = 0x0F14u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF1u), (uint8_t)(0x01u));
            pc = 0x0F19u; break;
        case 0x0F19u:
            vm->cpu.ip = 0x0F19u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF4u), (uint8_t)(0x00u));
            pc = 0x0F1Eu; break;
        case 0x0F1Eu:
            vm->cpu.ip = 0x0F1Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0F22u; break;
        case 0x0F22u:
            vm->cpu.ip = 0x0F22u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0F24u; break;
        case 0x0F24u:
            vm->cpu.ip = 0x0F24u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F25u; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            st = pr_vm_call_far(vm, 0x0F2Au, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F2Au:
            vm->cpu.ip = 0x0F2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7086u))));
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F2Eu; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7046u))));
            pc = 0x0F31u; break;
        case 0x0F31u:
            vm->cpu.ip = 0x0F31u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F32u; break;
        case 0x0F32u:
            vm->cpu.ip = 0x0F32u;
            st = pr_vm_call_far(vm, 0x0F37u, 0x002Bu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F3Bu; break;
        case 0x0F3Bu:
            vm->cpu.ip = 0x0F3Bu;
            vm->cpu.di = (uint16_t)(0x70C8u);
            pc = 0x0F3Eu; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0F3Fu; break;
        case 0x0F3Fu:
            vm->cpu.ip = 0x0F3Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x0F44u; break;
        case 0x0F44u:
            vm->cpu.ip = 0x0F44u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F45u; break;
        case 0x0F45u:
            vm->cpu.ip = 0x0F45u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0F49u; break;
        case 0x0F49u:
            vm->cpu.ip = 0x0F49u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F4Au; break;
        case 0x0F4Au:
            vm->cpu.ip = 0x0F4Au;
            st = pr_vm_call_far(vm, 0x0F4Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0F51u; break;
        case 0x0F51u:
            vm->cpu.ip = 0x0F51u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F52u; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            st = pr_vm_call_far(vm, 0x0F57u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F57u:
            vm->cpu.ip = 0x0F57u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F5Au; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49EDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0F5Eu; break;
        case 0x0F5Eu:
            vm->cpu.ip = 0x0F5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0F61u; break;
        case 0x0F61u:
            vm->cpu.ip = 0x0F61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F62u; break;
        case 0x0F62u:
            vm->cpu.ip = 0x0F62u;
            st = pr_vm_call_far(vm, 0x0F67u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F67u:
            vm->cpu.ip = 0x0F67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0F6Au; break;
        case 0x0F6Au:
            vm->cpu.ip = 0x0F6Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F6Cu; break;
        case 0x0F6Cu:
            vm->cpu.ip = 0x0F6Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F6Du; break;
        case 0x0F6Du:
            vm->cpu.ip = 0x0F6Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0F71u; break;
        case 0x0F71u:
            vm->cpu.ip = 0x0F71u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F72u; break;
        case 0x0F72u:
            vm->cpu.ip = 0x0F72u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            st = pr_vm_call_far(vm, 0x0F78u, 0x03C5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F78u:
            vm->cpu.ip = 0x0F78u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x0F7Cu; break;
        case 0x0F7Cu:
            vm->cpu.ip = 0x0F7Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x0F80u; break;
        case 0x0F80u:
            vm->cpu.ip = 0x0F80u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F84u; break;
        case 0x0F84u:
            vm->cpu.ip = 0x0F84u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u), (uint16_t)(vm->cpu.dx));
            pc = 0x0F88u; break;
        case 0x0F88u:
            vm->cpu.ip = 0x0F88u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x01u));
            pc = 0x0F8Du; break;
        case 0x0F8Du:
            vm->cpu.ip = 0x0F8Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x11u));
            pc = 0x0F92u; break;
        case 0x0F92u:
            vm->cpu.ip = 0x0F92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0F94u; break;
        case 0x0F94u:
            vm->cpu.ip = 0x0F94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F95u; break;
        case 0x0F95u:
            vm->cpu.ip = 0x0F95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0F97u; break;
        case 0x0F97u:
            vm->cpu.ip = 0x0F97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F98u; break;
        case 0x0F98u:
            vm->cpu.ip = 0x0F98u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0F9Au; break;
        case 0x0F9Au:
            vm->cpu.ip = 0x0F9Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F9Bu; break;
        case 0x0F9Bu:
            vm->cpu.ip = 0x0F9Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0F9Du; break;
        case 0x0F9Du:
            vm->cpu.ip = 0x0F9Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F9Eu; break;
        case 0x0F9Eu:
            vm->cpu.ip = 0x0F9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0FA0u; break;
        case 0x0FA0u:
            vm->cpu.ip = 0x0FA0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FA1u; break;
        case 0x0FA1u:
            vm->cpu.ip = 0x0FA1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0FA3u; break;
        case 0x0FA3u:
            vm->cpu.ip = 0x0FA3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FA4u; break;
        case 0x0FA4u:
            vm->cpu.ip = 0x0FA4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x0FA8u; break;
        case 0x0FA8u:
            vm->cpu.ip = 0x0FA8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FA9u; break;
        case 0x0FA9u:
            vm->cpu.ip = 0x0FA9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FAAu; break;
        case 0x0FAAu:
            vm->cpu.ip = 0x0FAAu;
            st = pr_vm_call_far(vm, 0x0FAFu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FAFu:
            vm->cpu.ip = 0x0FAFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x0FB3u; break;
        case 0x0FB3u:
            vm->cpu.ip = 0x0FB3u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu))));
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FFBu : 0x0FB9u; break;
        case 0x0FB9u:
            vm->cpu.ip = 0x0FB9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0FBCu; break;
        case 0x0FBCu:
            vm->cpu.ip = 0x0FBCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FBEu; break;
        case 0x0FBEu:
            vm->cpu.ip = 0x0FBEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FC0u; break;
        case 0x0FC0u:
            vm->cpu.ip = 0x0FC0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0FC4u; break;
        case 0x0FC4u:
            vm->cpu.ip = 0x0FC4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0FC9u; break;
        case 0x0FC9u:
            vm->cpu.ip = 0x0FC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FCAu; break;
        case 0x0FCAu:
            vm->cpu.ip = 0x0FCAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x0FCEu; break;
        case 0x0FCEu:
            vm->cpu.ip = 0x0FCEu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0FCFu; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FD0u; break;
        case 0x0FD0u:
            vm->cpu.ip = 0x0FD0u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0FD3u; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            st = pr_vm_call_far(vm, 0x0FD9u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x0FDDu; break;
        case 0x0FDDu:
            vm->cpu.ip = 0x0FDDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x00u));
            pc = 0x0FE2u; break;
        case 0x0FE2u:
            vm->cpu.ip = 0x0FE2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x0FE6u; break;
        case 0x0FE6u:
            vm->cpu.ip = 0x0FE6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0FEAu; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0FEEu; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0FF6u; break;
        case 0x0FF6u:
            vm->cpu.ip = 0x0FF6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            pc = 0x0FAFu; break;
        case 0x0FFBu:
            vm->cpu.ip = 0x0FFBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u)));
            pc = 0x0FFFu; break;
        case 0x0FFFu:
            vm->cpu.ip = 0x0FFFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u)));
            pc = 0x1003u; break;
        case 0x1003u:
            vm->cpu.ip = 0x1003u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1007u; break;
        case 0x1007u:
            vm->cpu.ip = 0x1007u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x100Bu; break;
        case 0x100Bu:
            vm->cpu.ip = 0x100Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1011u; break;
        case 0x1011u:
            vm->cpu.ip = 0x1011u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1016u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1017u; break;
        case 0x1017u:
            vm->cpu.ip = 0x1017u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x101Bu; break;
        case 0x101Bu:
            vm->cpu.ip = 0x101Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x101Cu; break;
        case 0x101Cu:
            vm->cpu.ip = 0x101Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x101Du; break;
        case 0x101Du:
            vm->cpu.ip = 0x101Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x101Fu; break;
        case 0x101Fu:
            vm->cpu.ip = 0x101Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1020u; break;
        case 0x1020u:
            vm->cpu.ip = 0x1020u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1025u; break;
        case 0x1025u:
            vm->cpu.ip = 0x1025u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1026u; break;
        case 0x1026u:
            vm->cpu.ip = 0x1026u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1028u; break;
        case 0x1028u:
            vm->cpu.ip = 0x1028u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5E25u))));
            pc = 0x102Cu; break;
        case 0x102Cu:
            vm->cpu.ip = 0x102Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x102Eu; break;
        case 0x102Eu:
            vm->cpu.ip = 0x102Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x102Fu; break;
        case 0x102Fu:
            vm->cpu.ip = 0x102Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1030u; break;
        case 0x1030u:
            vm->cpu.ip = 0x1030u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1032u; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1033u; break;
        case 0x1033u:
            vm->cpu.ip = 0x1033u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1035u; break;
        case 0x1035u:
            vm->cpu.ip = 0x1035u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x103Au; break;
        case 0x103Au:
            vm->cpu.ip = 0x103Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1040u; break;
        case 0x1040u:
            vm->cpu.ip = 0x1040u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1041u; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF1u));
            pc = 0x1045u; break;
        case 0x1045u:
            vm->cpu.ip = 0x1045u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1047u; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF2u));
            pc = 0x104Bu; break;
        case 0x104Bu:
            vm->cpu.ip = 0x104Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x104Cu; break;
        case 0x104Cu:
            vm->cpu.ip = 0x104Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x104Du; break;
        case 0x104Du:
            vm->cpu.ip = 0x104Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x1051u; break;
        case 0x1051u:
            vm->cpu.ip = 0x1051u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1052u; break;
        case 0x1052u:
            vm->cpu.ip = 0x1052u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1053u; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            st = pr_vm_call_far(vm, 0x1058u, 0x002Bu, 0x0066u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1058u:
            vm->cpu.ip = 0x1058u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEEFu)));
            pc = 0x105Cu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF2u)));
            pc = 0x1060u; break;
        case 0x1060u:
            vm->cpu.ip = 0x1060u;
            st = pr_vm_call_far(vm, 0x1065u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1065u:
            vm->cpu.ip = 0x1065u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x1069u; break;
        case 0x1069u:
            vm->cpu.ip = 0x1069u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x106Au; break;
        case 0x106Au:
            vm->cpu.ip = 0x106Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x106Bu; break;
        case 0x106Bu:
            vm->cpu.ip = 0x106Bu;
            st = pr_vm_call_far(vm, 0x1070u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1072u; break;
        case 0x1072u:
            vm->cpu.ip = 0x1072u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1073u; break;
        case 0x1073u:
            vm->cpu.ip = 0x1073u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x1075u; break;
        case 0x1075u:
            vm->cpu.ip = 0x1075u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1076u; break;
        case 0x1076u:
            vm->cpu.ip = 0x1076u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1078u; break;
        case 0x1078u:
            vm->cpu.ip = 0x1078u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1079u; break;
        case 0x1079u:
            vm->cpu.ip = 0x1079u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x107Bu; break;
        case 0x107Bu:
            vm->cpu.ip = 0x107Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x107Cu; break;
        case 0x107Cu:
            vm->cpu.ip = 0x107Cu;
            st = pr_vm_call_far(vm, 0x1081u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1083u; break;
        case 0x1083u:
            vm->cpu.ip = 0x1083u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1084u; break;
        case 0x1084u:
            vm->cpu.ip = 0x1084u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0f08(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_0f08(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
