#include "poolrad/batch16b_vm.h"

/* OVL_005E_1E16: canonical_seg=0x005E entry=0x1E16 reachable_end=0x20AD (663 code B, 685 bound B) */
pr_vm_status pr_vm_body_ovl_005e_1e16(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1E16u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1E16u:
            vm->cpu.ip = 0x1E16u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1E17u; break;
        case 0x1E17u:
            vm->cpu.ip = 0x1E17u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1E19u; break;
        case 0x1E19u:
            vm->cpu.ip = 0x1E19u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x1E1Cu; break;
        case 0x1E1Cu:
            vm->cpu.ip = 0x1E1Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x1E20u; break;
        case 0x1E20u:
            vm->cpu.ip = 0x1E20u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1E24u; break;
        case 0x1E24u:
            vm->cpu.ip = 0x1E24u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E6Bu : 0x1E26u; break;
        case 0x1E26u:
            vm->cpu.ip = 0x1E26u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1E2Au; break;
        case 0x1E2Au:
            vm->cpu.ip = 0x1E2Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E2Eu; break;
        case 0x1E2Eu:
            vm->cpu.ip = 0x1E2Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x1E31u; break;
        case 0x1E31u:
            vm->cpu.ip = 0x1E31u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E32u; break;
        case 0x1E32u:
            vm->cpu.ip = 0x1E32u;
            st = pr_vm_call_far(vm, 0x1E37u, 0x0096u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E37u:
            vm->cpu.ip = 0x1E37u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E38u; break;
        case 0x1E38u:
            vm->cpu.ip = 0x1E38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E3Au; break;
        case 0x1E3Au:
            vm->cpu.ip = 0x1E3Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E3Bu; break;
        case 0x1E3Bu:
            vm->cpu.ip = 0x1E3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x1E3Eu; break;
        case 0x1E3Eu:
            vm->cpu.ip = 0x1E3Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E3Fu; break;
        case 0x1E3Fu:
            vm->cpu.ip = 0x1E3Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x1E42u; break;
        case 0x1E42u:
            vm->cpu.ip = 0x1E42u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E43u; break;
        case 0x1E43u:
            vm->cpu.ip = 0x1E43u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E44u; break;
        case 0x1E44u:
            vm->cpu.ip = 0x1E44u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1E47u; break;
        case 0x1E47u:
            vm->cpu.ip = 0x1E47u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1E48u; break;
        case 0x1E48u:
            vm->cpu.ip = 0x1E48u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E49u; break;
        case 0x1E49u:
            vm->cpu.ip = 0x1E49u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E4Au; break;
        case 0x1E4Au:
            vm->cpu.ip = 0x1E4Au;
            st = pr_vm_call_near(vm, 0x1E4Du, 0x3558u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E4Du:
            vm->cpu.ip = 0x1E4Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1E50u; break;
        case 0x1E50u:
            vm->cpu.ip = 0x1E50u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x1E53u; break;
        case 0x1E53u:
            vm->cpu.ip = 0x1E53u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1E57u; break;
        case 0x1E57u:
            vm->cpu.ip = 0x1E57u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E5Bu; break;
        case 0x1E5Bu:
            vm->cpu.ip = 0x1E5Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1E60u; break;
        case 0x1E60u:
            vm->cpu.ip = 0x1E60u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1E64u; break;
        case 0x1E64u:
            vm->cpu.ip = 0x1E64u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1E68u; break;
        case 0x1E68u:
            vm->cpu.ip = 0x1E68u;
            pc = 0x206Fu; break;
        case 0x1E6Bu:
            vm->cpu.ip = 0x1E6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x1E6Eu; break;
        case 0x1E6Eu:
            vm->cpu.ip = 0x1E6Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E70u; break;
        case 0x1E70u:
            vm->cpu.ip = 0x1E70u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E72u; break;
        case 0x1E72u:
            vm->cpu.ip = 0x1E72u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1E74u; break;
        case 0x1E74u:
            vm->cpu.ip = 0x1E74u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1E76u; break;
        case 0x1E76u:
            vm->cpu.ip = 0x1E76u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x3208u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1E7Bu; break;
        case 0x1E7Bu:
            vm->cpu.ip = 0x1E7Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1EDCu : 0x1E7Du; break;
        case 0x1E7Du:
            vm->cpu.ip = 0x1E7Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E80u; break;
        case 0x1E80u:
            vm->cpu.ip = 0x1E80u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1E84u; break;
        case 0x1E84u:
            vm->cpu.ip = 0x1E84u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1E87u; break;
        case 0x1E87u:
            vm->cpu.ip = 0x1E87u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x1E8Au; break;
        case 0x1E8Au:
            vm->cpu.ip = 0x1E8Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E8Eu; break;
        case 0x1E8Eu:
            vm->cpu.ip = 0x1E8Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x1E92u; break;
        case 0x1E92u:
            vm->cpu.ip = 0x1E92u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1EA9u : 0x1E94u; break;
        case 0x1E94u:
            vm->cpu.ip = 0x1E94u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1E98u; break;
        case 0x1E98u:
            vm->cpu.ip = 0x1E98u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E9Cu; break;
        case 0x1E9Cu:
            vm->cpu.ip = 0x1E9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1E9Fu; break;
        case 0x1E9Fu:
            vm->cpu.ip = 0x1E9Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1EA0u; break;
        case 0x1EA0u:
            vm->cpu.ip = 0x1EA0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EA1u; break;
        case 0x1EA1u:
            vm->cpu.ip = 0x1EA1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EA2u; break;
        case 0x1EA2u:
            vm->cpu.ip = 0x1EA2u;
            st = pr_vm_call_near(vm, 0x1EA5u, 0x1BF8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EA5u:
            vm->cpu.ip = 0x1EA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1EA7u; break;
        case 0x1EA7u:
            vm->cpu.ip = 0x1EA7u;
            pc = pr_cc_e(&vm->cpu) ? 0x1ED9u : 0x1EA9u; break;
        case 0x1EA9u:
            vm->cpu.ip = 0x1EA9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1EACu; break;
        case 0x1EACu:
            vm->cpu.ip = 0x1EACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1EB0u; break;
        case 0x1EB0u:
            vm->cpu.ip = 0x1EB0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x1EB3u; break;
        case 0x1EB3u:
            vm->cpu.ip = 0x1EB3u;
            st = pr_vm_call_far(vm, 0x1EB8u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EB8u:
            vm->cpu.ip = 0x1EB8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1EBBu; break;
        case 0x1EBBu:
            vm->cpu.ip = 0x1EBBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1EBFu; break;
        case 0x1EBFu:
            vm->cpu.ip = 0x1EBFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1EC2u; break;
        case 0x1EC2u:
            vm->cpu.ip = 0x1EC2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1EC6u; break;
        case 0x1EC6u:
            vm->cpu.ip = 0x1EC6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x1EC9u; break;
        case 0x1EC9u:
            vm->cpu.ip = 0x1EC9u;
            st = pr_vm_call_far(vm, 0x1ECEu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ECEu:
            vm->cpu.ip = 0x1ECEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1ED1u; break;
        case 0x1ED1u:
            vm->cpu.ip = 0x1ED1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1ED5u; break;
        case 0x1ED5u:
            vm->cpu.ip = 0x1ED5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x1ED9u; break;
        case 0x1ED9u:
            vm->cpu.ip = 0x1ED9u;
            pc = 0x206Fu; break;
        case 0x1EDCu:
            vm->cpu.ip = 0x1EDCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x14u));
            pc = 0x1EE0u; break;
        case 0x1EE0u:
            vm->cpu.ip = 0x1EE0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1EE4u; break;
        case 0x1EE4u:
            vm->cpu.ip = 0x1EE4u;
            pc = pr_cc_a(&vm->cpu) ? 0x1EE9u : 0x1EE6u; break;
        case 0x1EE6u:
            vm->cpu.ip = 0x1EE6u;
            pc = 0x206Fu; break;
        case 0x1EE9u:
            vm->cpu.ip = 0x1EE9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1EEDu; break;
        case 0x1EEDu:
            vm->cpu.ip = 0x1EEDu;
            pc = pr_cc_e(&vm->cpu) ? 0x1EF2u : 0x1EEFu; break;
        case 0x1EEFu:
            vm->cpu.ip = 0x1EEFu;
            pc = 0x206Fu; break;
        case 0x1EF2u:
            vm->cpu.ip = 0x1EF2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x1EF6u; break;
        case 0x1EF6u:
            vm->cpu.ip = 0x1EF6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1EFAu; break;
        case 0x1EFAu:
            vm->cpu.ip = 0x1EFAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1EFEu; break;
        case 0x1EFEu:
            vm->cpu.ip = 0x1EFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x1F01u; break;
        case 0x1F01u:
            vm->cpu.ip = 0x1F01u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F02u; break;
        case 0x1F02u:
            vm->cpu.ip = 0x1F02u;
            st = pr_vm_call_far(vm, 0x1F07u, 0x0096u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F07u:
            vm->cpu.ip = 0x1F07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F08u; break;
        case 0x1F08u:
            vm->cpu.ip = 0x1F08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1F0Au; break;
        case 0x1F0Au:
            vm->cpu.ip = 0x1F0Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F0Bu; break;
        case 0x1F0Bu:
            vm->cpu.ip = 0x1F0Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F0Du; break;
        case 0x1F0Du:
            vm->cpu.ip = 0x1F0Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F0Eu; break;
        case 0x1F0Eu:
            vm->cpu.ip = 0x1F0Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F0Fu; break;
        case 0x1F0Fu:
            vm->cpu.ip = 0x1F0Fu;
            st = pr_vm_call_near(vm, 0x1F12u, 0x37E4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F12u:
            vm->cpu.ip = 0x1F12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1F14u; break;
        case 0x1F14u:
            vm->cpu.ip = 0x1F14u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F19u : 0x1F16u; break;
        case 0x1F16u:
            vm->cpu.ip = 0x1F16u;
            pc = 0x2069u; break;
        case 0x1F19u:
            vm->cpu.ip = 0x1F19u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1F1Du; break;
        case 0x1F1Du:
            vm->cpu.ip = 0x1F1Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1F22u; break;
        case 0x1F22u:
            vm->cpu.ip = 0x1F22u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1F26u; break;
        case 0x1F26u:
            vm->cpu.ip = 0x1F26u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x1F2Au; break;
        case 0x1F2Au:
            vm->cpu.ip = 0x1F2Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F2Du; break;
        case 0x1F2Du:
            vm->cpu.ip = 0x1F2Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x1F30u; break;
        case 0x1F30u:
            vm->cpu.ip = 0x1F30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x1F33u; break;
        case 0x1F33u:
            vm->cpu.ip = 0x1F33u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F35u; break;
        case 0x1F35u:
            vm->cpu.ip = 0x1F35u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1F37u; break;
        case 0x1F37u:
            vm->cpu.ip = 0x1F37u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1F39u; break;
        case 0x1F39u:
            vm->cpu.ip = 0x1F39u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1F3Bu; break;
        case 0x1F3Bu:
            vm->cpu.ip = 0x1F3Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x3209u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1F40u; break;
        case 0x1F40u:
            vm->cpu.ip = 0x1F40u;
            pc = pr_cc_a(&vm->cpu) ? 0x1F45u : 0x1F42u; break;
        case 0x1F42u:
            vm->cpu.ip = 0x1F42u;
            pc = 0x1FD8u; break;
        case 0x1F45u:
            vm->cpu.ip = 0x1F45u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1F48u; break;
        case 0x1F48u:
            vm->cpu.ip = 0x1F48u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1F4Bu; break;
        case 0x1F4Bu:
            vm->cpu.ip = 0x1F4Bu;
            st = pr_vm_call_far(vm, 0x1F50u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F50u:
            vm->cpu.ip = 0x1F50u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F51u; break;
        case 0x1F51u:
            vm->cpu.ip = 0x1F51u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1F54u; break;
        case 0x1F54u:
            vm->cpu.ip = 0x1F54u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1F57u; break;
        case 0x1F57u:
            vm->cpu.ip = 0x1F57u;
            st = pr_vm_call_far(vm, 0x1F5Cu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F5Cu:
            vm->cpu.ip = 0x1F5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F5Du; break;
        case 0x1F5Du:
            vm->cpu.ip = 0x1F5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x1F60u; break;
        case 0x1F60u:
            vm->cpu.ip = 0x1F60u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F62u; break;
        case 0x1F62u:
            vm->cpu.ip = 0x1F62u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1F64u; break;
        case 0x1F64u:
            vm->cpu.ip = 0x1F64u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1F66u; break;
        case 0x1F66u:
            vm->cpu.ip = 0x1F66u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1F68u; break;
        case 0x1F68u:
            vm->cpu.ip = 0x1F68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3209u))));
            pc = 0x1F6Cu; break;
        case 0x1F6Cu:
            vm->cpu.ip = 0x1F6Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F6Eu; break;
        case 0x1F6Eu:
            vm->cpu.ip = 0x1F6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F6Fu; break;
        case 0x1F6Fu:
            vm->cpu.ip = 0x1F6Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x1F71u; break;
        case 0x1F71u:
            vm->cpu.ip = 0x1F71u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F72u; break;
        case 0x1F72u:
            vm->cpu.ip = 0x1F72u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F74u; break;
        case 0x1F74u:
            vm->cpu.ip = 0x1F74u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F75u; break;
        case 0x1F75u:
            vm->cpu.ip = 0x1F75u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x1F79u; break;
        case 0x1F79u:
            vm->cpu.ip = 0x1F79u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1F7Du; break;
        case 0x1F7Du:
            vm->cpu.ip = 0x1F7Du;
            st = pr_vm_call_far(vm, 0x1F82u, 0x03DBu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F82u:
            vm->cpu.ip = 0x1F82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x1F85u; break;
        case 0x1F85u:
            vm->cpu.ip = 0x1F85u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F88u; break;
        case 0x1F88u:
            vm->cpu.ip = 0x1F88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F8Au; break;
        case 0x1F8Au:
            vm->cpu.ip = 0x1F8Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1F8Du; break;
        case 0x1F8Du:
            vm->cpu.ip = 0x1F8Du;
            pc = pr_cc_a(&vm->cpu) ? 0x1FD8u : 0x1F8Fu; break;
        case 0x1F8Fu:
            vm->cpu.ip = 0x1F8Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F92u; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            pc = 0x1F97u; break;
        case 0x1F94u:
            vm->cpu.ip = 0x1F94u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1F97u; break;
        case 0x1F97u:
            vm->cpu.ip = 0x1F97u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1F9Bu; break;
        case 0x1F9Bu:
            vm->cpu.ip = 0x1F9Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1F9Fu; break;
        case 0x1F9Fu:
            vm->cpu.ip = 0x1F9Fu;
            st = pr_vm_call_far(vm, 0x1FA4u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FA4u:
            vm->cpu.ip = 0x1FA4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1FA6u; break;
        case 0x1FA6u:
            vm->cpu.ip = 0x1FA6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x1FA9u; break;
        case 0x1FA9u:
            vm->cpu.ip = 0x1FA9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FABu; break;
        case 0x1FABu:
            vm->cpu.ip = 0x1FABu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1FADu; break;
        case 0x1FADu:
            vm->cpu.ip = 0x1FADu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1FAFu; break;
        case 0x1FAFu:
            vm->cpu.ip = 0x1FAFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1FB1u; break;
        case 0x1FB1u:
            vm->cpu.ip = 0x1FB1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1FB3u; break;
        case 0x1FB3u:
            vm->cpu.ip = 0x1FB3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x1FB7u; break;
        case 0x1FB7u:
            vm->cpu.ip = 0x1FB7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FB9u; break;
        case 0x1FB9u:
            vm->cpu.ip = 0x1FB9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1FBBu; break;
        case 0x1FBBu:
            vm->cpu.ip = 0x1FBBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1FBDu; break;
        case 0x1FBDu:
            vm->cpu.ip = 0x1FBDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1FBFu; break;
        case 0x1FBFu:
            vm->cpu.ip = 0x1FBFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x1FC3u; break;
        case 0x1FC3u:
            vm->cpu.ip = 0x1FC3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x1FC8u; break;
        case 0x1FC8u:
            vm->cpu.ip = 0x1FC8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1FCAu; break;
        case 0x1FCAu:
            vm->cpu.ip = 0x1FCAu;
            pc = pr_cc_e(&vm->cpu) ? 0x1FD0u : 0x1FCCu; break;
        case 0x1FCCu:
            vm->cpu.ip = 0x1FCCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x1FD0u; break;
        case 0x1FD0u:
            vm->cpu.ip = 0x1FD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x1FD3u; break;
        case 0x1FD3u:
            vm->cpu.ip = 0x1FD3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1FD6u; break;
        case 0x1FD6u:
            vm->cpu.ip = 0x1FD6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F94u : 0x1FD8u; break;
        case 0x1FD8u:
            vm->cpu.ip = 0x1FD8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1FDBu; break;
        case 0x1FDBu:
            vm->cpu.ip = 0x1FDBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1FDEu; break;
        case 0x1FDEu:
            vm->cpu.ip = 0x1FDEu;
            st = pr_vm_call_far(vm, 0x1FE3u, 0x00BAu, 0x0B73u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FE3u:
            vm->cpu.ip = 0x1FE3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1FE5u; break;
        case 0x1FE5u:
            vm->cpu.ip = 0x1FE5u;
            pc = pr_cc_e(&vm->cpu) ? 0x2018u : 0x1FE7u; break;
        case 0x1FE7u:
            vm->cpu.ip = 0x1FE7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x1FEBu; break;
        case 0x1FEBu:
            vm->cpu.ip = 0x1FEBu;
            pc = 0x1FF0u; break;
        case 0x1FEDu:
            vm->cpu.ip = 0x1FEDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1FF0u; break;
        case 0x1FF0u:
            vm->cpu.ip = 0x1FF0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x1FF3u; break;
        case 0x1FF3u:
            vm->cpu.ip = 0x1FF3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FF5u; break;
        case 0x1FF5u:
            vm->cpu.ip = 0x1FF5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1FF7u; break;
        case 0x1FF7u:
            vm->cpu.ip = 0x1FF7u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x286Bu))));
            pc = 0x1FFBu; break;
        case 0x1FFBu:
            vm->cpu.ip = 0x1FFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x1FFEu; break;
        case 0x1FFEu:
            vm->cpu.ip = 0x1FFEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2000u; break;
        case 0x2000u:
            vm->cpu.ip = 0x2000u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2002u; break;
        case 0x2002u:
            vm->cpu.ip = 0x2002u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2004u; break;
        case 0x2004u:
            vm->cpu.ip = 0x2004u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2006u; break;
        case 0x2006u:
            vm->cpu.ip = 0x2006u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3204u))));
            pc = 0x200Au; break;
        case 0x200Au:
            vm->cpu.ip = 0x200Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x200Cu; break;
        case 0x200Cu:
            vm->cpu.ip = 0x200Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2012u : 0x200Eu; break;
        case 0x200Eu:
            vm->cpu.ip = 0x200Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x2012u; break;
        case 0x2012u:
            vm->cpu.ip = 0x2012u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x2016u; break;
        case 0x2016u:
            vm->cpu.ip = 0x2016u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1FEDu : 0x2018u; break;
        case 0x2018u:
            vm->cpu.ip = 0x2018u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x201Cu; break;
        case 0x201Cu:
            vm->cpu.ip = 0x201Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x2069u : 0x201Eu; break;
        case 0x201Eu:
            vm->cpu.ip = 0x201Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2022u; break;
        case 0x2022u:
            vm->cpu.ip = 0x2022u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2027u; break;
        case 0x2027u:
            vm->cpu.ip = 0x2027u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x202Bu; break;
        case 0x202Bu:
            vm->cpu.ip = 0x202Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x202Fu; break;
        case 0x202Fu:
            vm->cpu.ip = 0x202Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2032u; break;
        case 0x2032u:
            vm->cpu.ip = 0x2032u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x2035u; break;
        case 0x2035u:
            vm->cpu.ip = 0x2035u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x2039u; break;
        case 0x2039u:
            vm->cpu.ip = 0x2039u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x203Cu; break;
        case 0x203Cu:
            vm->cpu.ip = 0x203Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x2040u; break;
        case 0x2040u:
            vm->cpu.ip = 0x2040u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x2043u; break;
        case 0x2043u:
            vm->cpu.ip = 0x2043u;
            st = pr_vm_call_far(vm, 0x2048u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2048u:
            vm->cpu.ip = 0x2048u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x204Bu; break;
        case 0x204Bu:
            vm->cpu.ip = 0x204Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x204Fu; break;
        case 0x204Fu:
            vm->cpu.ip = 0x204Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2052u; break;
        case 0x2052u:
            vm->cpu.ip = 0x2052u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x2056u; break;
        case 0x2056u:
            vm->cpu.ip = 0x2056u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x2059u; break;
        case 0x2059u:
            vm->cpu.ip = 0x2059u;
            st = pr_vm_call_far(vm, 0x205Eu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x205Eu:
            vm->cpu.ip = 0x205Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2061u; break;
        case 0x2061u:
            vm->cpu.ip = 0x2061u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2065u; break;
        case 0x2065u:
            vm->cpu.ip = 0x2065u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x2069u; break;
        case 0x2069u:
            vm->cpu.ip = 0x2069u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x206Cu; break;
        case 0x206Cu:
            vm->cpu.ip = 0x206Cu;
            pc = 0x1EE0u; break;
        case 0x206Fu:
            vm->cpu.ip = 0x206Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2073u; break;
        case 0x2073u:
            vm->cpu.ip = 0x2073u;
            pc = pr_cc_e(&vm->cpu) ? 0x208Fu : 0x2075u; break;
        case 0x2075u:
            vm->cpu.ip = 0x2075u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2079u; break;
        case 0x2079u:
            vm->cpu.ip = 0x2079u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x207Cu; break;
        case 0x207Cu:
            vm->cpu.ip = 0x207Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u))));
            pc = 0x2080u; break;
        case 0x2080u:
            vm->cpu.ip = 0x2080u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2083u; break;
        case 0x2083u:
            vm->cpu.ip = 0x2083u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2086u; break;
        case 0x2086u:
            vm->cpu.ip = 0x2086u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u))));
            pc = 0x208Au; break;
        case 0x208Au:
            vm->cpu.ip = 0x208Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x208Du; break;
        case 0x208Du:
            vm->cpu.ip = 0x208Du;
            pc = 0x20A4u; break;
        case 0x208Fu:
            vm->cpu.ip = 0x208Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x2093u; break;
        case 0x2093u:
            vm->cpu.ip = 0x2093u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2096u; break;
        case 0x2096u:
            vm->cpu.ip = 0x2096u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2097u; break;
        case 0x2097u:
            vm->cpu.ip = 0x2097u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2098u; break;
        case 0x2098u:
            vm->cpu.ip = 0x2098u;
            vm->cpu.ax = (uint16_t)(0x0007u);
            pc = 0x209Bu; break;
        case 0x209Bu:
            vm->cpu.ip = 0x209Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x209Cu; break;
        case 0x209Cu:
            vm->cpu.ip = 0x209Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x209Eu; break;
        case 0x209Eu:
            vm->cpu.ip = 0x209Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x209Fu; break;
        case 0x209Fu:
            vm->cpu.ip = 0x209Fu;
            st = pr_vm_call_far(vm, 0x20A4u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20A4u:
            vm->cpu.ip = 0x20A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x20A7u; break;
        case 0x20A7u:
            vm->cpu.ip = 0x20A7u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x20A9u; break;
        case 0x20A9u:
            vm->cpu.ip = 0x20A9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x20AAu; break;
        case 0x20AAu:
            vm->cpu.ip = 0x20AAu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_1e16(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_1e16(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
