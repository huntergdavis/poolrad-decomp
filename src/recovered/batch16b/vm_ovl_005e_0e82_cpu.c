#include "poolrad/batch16b_vm.h"

/* OVL_005E_0E82: canonical_seg=0x005E entry=0x0E82 reachable_end=0x1085 (515 code B, 515 bound B) */
pr_vm_status pr_vm_body_ovl_005e_0e82(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0E82u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0E82u:
            vm->cpu.ip = 0x0E82u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0E83u; break;
        case 0x0E83u:
            vm->cpu.ip = 0x0E83u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0E85u; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0E8Cu; break;
        case 0x0E8Cu:
            vm->cpu.ip = 0x0E8Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E8Fu; break;
        case 0x0E8Fu:
            vm->cpu.ip = 0x0E8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u))));
            pc = 0x0E94u; break;
        case 0x0E94u:
            vm->cpu.ip = 0x0E94u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x0EA0u; break;
        case 0x0EA0u:
            vm->cpu.ip = 0x0EA0u;
            pc = pr_cc_b(&vm->cpu) ? 0x0EA5u : 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            pc = 0x107Cu; break;
        case 0x0EA5u:
            vm->cpu.ip = 0x0EA5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0073u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EADu; break;
        case 0x0EADu:
            vm->cpu.ip = 0x0EADu;
            pc = pr_cc_e(&vm->cpu) ? 0x0EB2u : 0x0EAFu; break;
        case 0x0EAFu:
            vm->cpu.ip = 0x0EAFu;
            pc = 0x107Cu; break;
        case 0x0EB2u:
            vm->cpu.ip = 0x0EB2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0EB5u; break;
        case 0x0EB5u:
            vm->cpu.ip = 0x0EB5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0EB8u; break;
        case 0x0EB8u:
            vm->cpu.ip = 0x0EB8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0EBBu; break;
        case 0x0EBBu:
            vm->cpu.ip = 0x0EBBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EBEu; break;
        case 0x0EBEu:
            vm->cpu.ip = 0x0EBEu;
            st = pr_vm_call_far(vm, 0x0EC3u, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EC3u:
            vm->cpu.ip = 0x0EC3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0EC5u; break;
        case 0x0EC5u:
            vm->cpu.ip = 0x0EC5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0ECAu : 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            pc = 0x107Cu; break;
        case 0x0ECAu:
            vm->cpu.ip = 0x0ECAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0ECDu; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0ED0u; break;
        case 0x0ED0u:
            vm->cpu.ip = 0x0ED0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0ED2u; break;
        case 0x0ED2u:
            vm->cpu.ip = 0x0ED2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ED3u; break;
        case 0x0ED3u:
            vm->cpu.ip = 0x0ED3u;
            st = pr_vm_call_far(vm, 0x0ED8u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ED8u:
            vm->cpu.ip = 0x0ED8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EDBu; break;
        case 0x0EDBu:
            vm->cpu.ip = 0x0EDBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0EDFu; break;
        case 0x0EDFu:
            vm->cpu.ip = 0x0EDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0EE2u; break;
        case 0x0EE2u:
            vm->cpu.ip = 0x0EE2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EE5u; break;
        case 0x0EE5u:
            vm->cpu.ip = 0x0EE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0EE7u; break;
        case 0x0EE7u:
            vm->cpu.ip = 0x0EE7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0EEAu; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            pc = pr_cc_a(&vm->cpu) ? 0x0F40u : 0x0EECu; break;
        case 0x0EECu:
            vm->cpu.ip = 0x0EECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EEFu; break;
        case 0x0EEFu:
            vm->cpu.ip = 0x0EEFu;
            pc = 0x0EF4u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0EF4u; break;
        case 0x0EF4u:
            vm->cpu.ip = 0x0EF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0EF7u; break;
        case 0x0EF7u:
            vm->cpu.ip = 0x0EF7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0EF9u; break;
        case 0x0EF9u:
            vm->cpu.ip = 0x0EF9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0EFBu; break;
        case 0x0EFBu:
            vm->cpu.ip = 0x0EFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x0EFFu; break;
        case 0x0EFFu:
            vm->cpu.ip = 0x0EFFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F01u; break;
        case 0x0F01u:
            vm->cpu.ip = 0x0F01u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F03u; break;
        case 0x0F03u:
            vm->cpu.ip = 0x0F03u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F05u; break;
        case 0x0F05u:
            vm->cpu.ip = 0x0F05u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F07u; break;
        case 0x0F07u:
            vm->cpu.ip = 0x0F07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x0F0Fu; break;
        case 0x0F0Fu:
            vm->cpu.ip = 0x0F0Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F12u; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x0F15u; break;
        case 0x0F15u:
            vm->cpu.ip = 0x0F15u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0F18u; break;
        case 0x0F18u:
            vm->cpu.ip = 0x0F18u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0F1Bu; break;
        case 0x0F1Bu:
            vm->cpu.ip = 0x0F1Bu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0F1Eu; break;
        case 0x0F1Eu:
            vm->cpu.ip = 0x0F1Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F2Bu : 0x0F20u; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F23u; break;
        case 0x0F23u:
            vm->cpu.ip = 0x0F23u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F2Bu : 0x0F25u; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F2Bu; break;
        case 0x0F2Bu:
            vm->cpu.ip = 0x0F2Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0F2Eu; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0073u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F38u : 0x0F35u; break;
        case 0x0F35u:
            vm->cpu.ip = 0x0F35u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0F38u; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0F3Bu; break;
        case 0x0F3Bu:
            vm->cpu.ip = 0x0F3Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0F3Eu; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EF1u : 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u)));
            pc = 0x0F4Bu; break;
        case 0x0F4Bu:
            vm->cpu.ip = 0x0F4Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x0F50u : 0x0F4Du; break;
        case 0x0F4Du:
            vm->cpu.ip = 0x0F4Du;
            pc = 0x107Cu; break;
        case 0x0F50u:
            vm->cpu.ip = 0x0F50u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0F53u; break;
        case 0x0F53u:
            vm->cpu.ip = 0x0F53u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F56u; break;
        case 0x0F56u:
            vm->cpu.ip = 0x0F56u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0F5Bu; break;
        case 0x0F5Bu:
            vm->cpu.ip = 0x0F5Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x0F5Fu; break;
        case 0x0F5Fu:
            vm->cpu.ip = 0x0F5Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x0F70u : 0x0F61u; break;
        case 0x0F61u:
            vm->cpu.ip = 0x0F61u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F64u; break;
        case 0x0F64u:
            vm->cpu.ip = 0x0F64u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0F69u; break;
        case 0x0F69u:
            vm->cpu.ip = 0x0F69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u))));
            pc = 0x0F6Du; break;
        case 0x0F6Du:
            vm->cpu.ip = 0x0F6Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F70u; break;
        case 0x0F70u:
            vm->cpu.ip = 0x0F70u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F76u; break;
        case 0x0F76u:
            vm->cpu.ip = 0x0F76u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0F79u; break;
        case 0x0F79u:
            vm->cpu.ip = 0x0F79u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F7Au; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F7Bu; break;
        case 0x0F7Bu:
            vm->cpu.ip = 0x0F7Bu;
            vm->cpu.di = (uint16_t)(0x0E7Bu);
            pc = 0x0F7Eu; break;
        case 0x0F7Eu:
            vm->cpu.ip = 0x0F7Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F80u; break;
        case 0x0F80u:
            vm->cpu.ip = 0x0F80u;
            st = pr_vm_call_far(vm, 0x0F85u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F85u:
            vm->cpu.ip = 0x0F85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0F87u; break;
        case 0x0F87u:
            vm->cpu.ip = 0x0F87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F88u; break;
        case 0x0F88u:
            vm->cpu.ip = 0x0F88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0F8Au; break;
        case 0x0F8Au:
            vm->cpu.ip = 0x0F8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F8Bu; break;
        case 0x0F8Bu:
            vm->cpu.ip = 0x0F8Bu;
            st = pr_vm_call_far(vm, 0x0F90u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DE5u))));
            pc = 0x0F93u; break;
        case 0x0F93u:
            vm->cpu.ip = 0x0F93u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F95u; break;
        case 0x0F95u:
            vm->cpu.ip = 0x0F95u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F97u; break;
        case 0x0F97u:
            vm->cpu.ip = 0x0F97u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F99u; break;
        case 0x0F99u:
            vm->cpu.ip = 0x0F99u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F9Bu; break;
        case 0x0F9Bu:
            vm->cpu.ip = 0x0F9Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0F9Fu; break;
        case 0x0F9Fu:
            vm->cpu.ip = 0x0F9Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x0FA3u; break;
        case 0x0FA3u:
            vm->cpu.ip = 0x0FA3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FA6u; break;
        case 0x0FA6u:
            vm->cpu.ip = 0x0FA6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x0FA9u; break;
        case 0x0FA9u:
            vm->cpu.ip = 0x0FA9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0FACu; break;
        case 0x0FACu:
            vm->cpu.ip = 0x0FACu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0FAFu; break;
        case 0x0FAFu:
            vm->cpu.ip = 0x0FAFu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0FB2u; break;
        case 0x0FB2u:
            vm->cpu.ip = 0x0FB2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FB9u : 0x0FB4u; break;
        case 0x0FB4u:
            vm->cpu.ip = 0x0FB4u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FD6u : 0x0FB9u; break;
        case 0x0FB9u:
            vm->cpu.ip = 0x0FB9u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DE5u))));
            pc = 0x0FBDu; break;
        case 0x0FBDu:
            vm->cpu.ip = 0x0FBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0FC0u; break;
        case 0x0FC0u:
            vm->cpu.ip = 0x0FC0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FC4u; break;
        case 0x0FC4u:
            vm->cpu.ip = 0x0FC4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0FCBu; break;
        case 0x0FCBu:
            vm->cpu.ip = 0x0FCBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FCEu; break;
        case 0x0FCEu:
            vm->cpu.ip = 0x0FCEu;
            st = pr_vm_call_far(vm, 0x0FD3u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DE5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FD6u; break;
        case 0x0FD6u:
            vm->cpu.ip = 0x0FD6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0FD9u; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FDCu; break;
        case 0x0FDCu:
            vm->cpu.ip = 0x0FDCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0FDEu; break;
        case 0x0FDEu:
            vm->cpu.ip = 0x0FDEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0FE1u; break;
        case 0x0FE1u:
            vm->cpu.ip = 0x0FE1u;
            pc = pr_cc_be(&vm->cpu) ? 0x0FE6u : 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            pc = 0x1078u; break;
        case 0x0FE6u:
            vm->cpu.ip = 0x0FE6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            pc = 0x0FEEu; break;
        case 0x0FEBu:
            vm->cpu.ip = 0x0FEBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0FEEu; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            pc = pr_cc_be(&vm->cpu) ? 0x106Du : 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FFBu; break;
        case 0x0FFBu:
            vm->cpu.ip = 0x0FFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x0FFFu; break;
        case 0x0FFFu:
            vm->cpu.ip = 0x0FFFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1001u; break;
        case 0x1001u:
            vm->cpu.ip = 0x1001u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1003u; break;
        case 0x1003u:
            vm->cpu.ip = 0x1003u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1005u; break;
        case 0x1005u:
            vm->cpu.ip = 0x1005u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1007u; break;
        case 0x1007u:
            vm->cpu.ip = 0x1007u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x100Bu; break;
        case 0x100Bu:
            vm->cpu.ip = 0x100Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0073u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            pc = pr_cc_ne(&vm->cpu) ? 0x106Du : 0x1012u; break;
        case 0x1012u:
            vm->cpu.ip = 0x1012u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1017u; break;
        case 0x1017u:
            vm->cpu.ip = 0x1017u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x101Du; break;
        case 0x101Du:
            vm->cpu.ip = 0x101Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x101Fu; break;
        case 0x101Fu:
            vm->cpu.ip = 0x101Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1021u; break;
        case 0x1021u:
            vm->cpu.ip = 0x1021u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1025u; break;
        case 0x1025u:
            vm->cpu.ip = 0x1025u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x102Du; break;
        case 0x102Du:
            vm->cpu.ip = 0x102Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x1030u; break;
        case 0x1030u:
            vm->cpu.ip = 0x1030u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x1033u; break;
        case 0x1033u:
            vm->cpu.ip = 0x1033u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1039u; break;
        case 0x1039u:
            vm->cpu.ip = 0x1039u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x103Cu; break;
        case 0x103Cu:
            vm->cpu.ip = 0x103Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x103Fu; break;
        case 0x103Fu:
            vm->cpu.ip = 0x103Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1040u; break;
        case 0x1040u:
            vm->cpu.ip = 0x1040u;
            st = pr_vm_call_near(vm, 0x1043u, 0x17F6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1043u:
            vm->cpu.ip = 0x1043u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u), (uint8_t)(0x01u));
            pc = 0x104Cu; break;
        case 0x104Cu:
            vm->cpu.ip = 0x104Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x104Fu; break;
        case 0x104Fu:
            vm->cpu.ip = 0x104Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1052u; break;
        case 0x1052u:
            vm->cpu.ip = 0x1052u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1055u; break;
        case 0x1055u:
            vm->cpu.ip = 0x1055u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x1058u; break;
        case 0x1058u:
            vm->cpu.ip = 0x1058u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x105Au; break;
        case 0x105Au:
            vm->cpu.ip = 0x105Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x105Bu; break;
        case 0x105Bu:
            vm->cpu.ip = 0x105Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x105Du; break;
        case 0x105Du:
            vm->cpu.ip = 0x105Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x105Fu; break;
        case 0x105Fu:
            vm->cpu.ip = 0x105Fu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1060u; break;
        case 0x1060u:
            vm->cpu.ip = 0x1060u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1061u; break;
        case 0x1061u:
            vm->cpu.ip = 0x1061u;
            vm->cpu.di = (uint16_t)(0x6E31u);
            pc = 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1065u; break;
        case 0x1065u:
            vm->cpu.ip = 0x1065u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1067u; break;
        case 0x1067u:
            vm->cpu.ip = 0x1067u;
            st = pr_vm_call_near(vm, 0x106Au, 0x1884u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x106Au:
            vm->cpu.ip = 0x106Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x106Du; break;
        case 0x106Du:
            vm->cpu.ip = 0x106Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1073u; break;
        case 0x1073u:
            vm->cpu.ip = 0x1073u;
            pc = pr_cc_e(&vm->cpu) ? 0x1078u : 0x1075u; break;
        case 0x1075u:
            vm->cpu.ip = 0x1075u;
            pc = 0x0FEBu; break;
        case 0x1078u:
            vm->cpu.ip = 0x1078u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x107Cu; break;
        case 0x107Cu:
            vm->cpu.ip = 0x107Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1081u; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1082u; break;
        case 0x1082u:
            vm->cpu.ip = 0x1082u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_0e82(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_0e82(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
