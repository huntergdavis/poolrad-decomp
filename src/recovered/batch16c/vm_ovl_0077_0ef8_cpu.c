#include "poolrad/batch16c_vm.h"

/* OVL_0077_0EF8: canonical_seg=0x0077 entry=0x0EF8 reachable_end=0x1494 (1436 code B, 1496 bound B) */
pr_vm_status pr_vm_body_ovl_0077_0ef8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0EF8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0EF8u:
            vm->cpu.ip = 0x0EF8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0EF9u; break;
        case 0x0EF9u:
            vm->cpu.ip = 0x0EF9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0EFBu; break;
        case 0x0EFBu:
            vm->cpu.ip = 0x0EFBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0142u));
            pc = 0x0EFFu; break;
        case 0x0EFFu:
            vm->cpu.ip = 0x0EFFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0F02u; break;
        case 0x0F02u:
            vm->cpu.ip = 0x0F02u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0F06u; break;
        case 0x0F06u:
            vm->cpu.ip = 0x0F06u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u), (uint16_t)(vm->cpu.dx));
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x0F10u; break;
        case 0x0F10u:
            vm->cpu.ip = 0x0F10u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x0F13u; break;
        case 0x0F13u:
            vm->cpu.ip = 0x0F13u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0F18u; break;
        case 0x0F18u:
            vm->cpu.ip = 0x0F18u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F20u; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0F23u; break;
        case 0x0F23u:
            vm->cpu.ip = 0x0F23u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0F25u; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x01u));
            pc = 0x0F2Cu; break;
        case 0x0F2Cu:
            vm->cpu.ip = 0x0F2Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(0x01u));
            pc = 0x0F30u; break;
        case 0x0F30u:
            vm->cpu.ip = 0x0F30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F34u; break;
        case 0x0F34u:
            vm->cpu.ip = 0x0F34u;
            vm->cpu.di = (uint16_t)(0x0E63u);
            pc = 0x0F37u; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F38u; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F39u; break;
        case 0x0F39u:
            vm->cpu.ip = 0x0F39u;
            st = pr_vm_call_far(vm, 0x0F3Eu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F43u : 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            pc = 0x148Eu; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F4Au; break;
        case 0x0F4Au:
            vm->cpu.ip = 0x0F4Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0F4Fu : 0x0F4Cu; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            pc = 0x148Eu; break;
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x0F52u; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F58u; break;
        case 0x0F58u:
            vm->cpu.ip = 0x0F58u;
            pc = pr_cc_a(&vm->cpu) ? 0x0F5Du : 0x0F5Au; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            pc = 0x148Eu; break;
        case 0x0F5Du:
            vm->cpu.ip = 0x0F5Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x0F60u; break;
        case 0x0F60u:
            vm->cpu.ip = 0x0F60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C7u))));
            pc = 0x0F65u; break;
        case 0x0F65u:
            vm->cpu.ip = 0x0F65u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F68u; break;
        case 0x0F68u:
            vm->cpu.ip = 0x0F68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0F70u; break;
        case 0x0F70u:
            vm->cpu.ip = 0x0F70u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu))));
            pc = 0x0F75u; break;
        case 0x0F75u:
            vm->cpu.ip = 0x0F75u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F7Au : 0x0F77u; break;
        case 0x0F77u:
            vm->cpu.ip = 0x0F77u;
            pc = 0x147Au; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            vm->cpu.di = (uint16_t)(0x0E83u);
            pc = 0x0F7Du; break;
        case 0x0F7Du:
            vm->cpu.ip = 0x0F7Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F7Eu; break;
        case 0x0F7Eu:
            vm->cpu.ip = 0x0F7Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0F82u; break;
        case 0x0F82u:
            vm->cpu.ip = 0x0F82u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F83u; break;
        case 0x0F83u:
            vm->cpu.ip = 0x0F83u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F84u; break;
        case 0x0F84u:
            vm->cpu.ip = 0x0F84u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F87u; break;
        case 0x0F87u:
            vm->cpu.ip = 0x0F87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F88u; break;
        case 0x0F88u:
            vm->cpu.ip = 0x0F88u;
            st = pr_vm_call_far(vm, 0x0F8Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F8Du:
            vm->cpu.ip = 0x0F8Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x0F90u; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F96u; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FF7u : 0x0F98u; break;
        case 0x0F98u:
            vm->cpu.ip = 0x0F98u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0F9Cu; break;
        case 0x0F9Cu:
            vm->cpu.ip = 0x0F9Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0FA2u; break;
        case 0x0FA2u:
            vm->cpu.ip = 0x0FA2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FF7u : 0x0FA4u; break;
        case 0x0FA4u:
            vm->cpu.ip = 0x0FA4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0FA9u; break;
        case 0x0FA9u:
            vm->cpu.ip = 0x0FA9u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FCFu : 0x0FABu; break;
        case 0x0FABu:
            vm->cpu.ip = 0x0FABu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0FB0u; break;
        case 0x0FB0u:
            vm->cpu.ip = 0x0FB0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FCFu : 0x0FB2u; break;
        case 0x0FB2u:
            vm->cpu.ip = 0x0FB2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FCFu : 0x0FB9u; break;
        case 0x0FB9u:
            vm->cpu.ip = 0x0FB9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0FBEu; break;
        case 0x0FBEu:
            vm->cpu.ip = 0x0FBEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FF7u : 0x0FC0u; break;
        case 0x0FC0u:
            vm->cpu.ip = 0x0FC0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0FCDu; break;
        case 0x0FCDu:
            vm->cpu.ip = 0x0FCDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0FF7u : 0x0FCFu; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x0FD3u; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0FD8u; break;
        case 0x0FD8u:
            vm->cpu.ip = 0x0FD8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FD9u; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FDAu; break;
        case 0x0FDAu:
            vm->cpu.ip = 0x0FDAu;
            st = pr_vm_call_far(vm, 0x0FDFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FDFu:
            vm->cpu.ip = 0x0FDFu;
            vm->cpu.di = (uint16_t)(0x0E89u);
            pc = 0x0FE2u; break;
        case 0x0FE2u:
            vm->cpu.ip = 0x0FE2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FE4u; break;
        case 0x0FE4u:
            vm->cpu.ip = 0x0FE4u;
            st = pr_vm_call_far(vm, 0x0FE9u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0FECu; break;
        case 0x0FECu:
            vm->cpu.ip = 0x0FECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FEDu; break;
        case 0x0FEDu:
            vm->cpu.ip = 0x0FEDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FEEu; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0FF1u; break;
        case 0x0FF1u:
            vm->cpu.ip = 0x0FF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            st = pr_vm_call_far(vm, 0x0FF7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x0FFAu; break;
        case 0x0FFAu:
            vm->cpu.ip = 0x0FFAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x1000u; break;
        case 0x1000u:
            vm->cpu.ip = 0x1000u;
            pc = pr_cc_b(&vm->cpu) ? 0x1018u : 0x1002u; break;
        case 0x1002u:
            vm->cpu.ip = 0x1002u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x1005u; break;
        case 0x1005u:
            vm->cpu.ip = 0x1005u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x100Bu; break;
        case 0x100Bu:
            vm->cpu.ip = 0x100Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x1018u : 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1016u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1047u : 0x1018u; break;
        case 0x1018u:
            vm->cpu.ip = 0x1018u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x101Du; break;
        case 0x101Du:
            vm->cpu.ip = 0x101Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1047u : 0x101Fu; break;
        case 0x101Fu:
            vm->cpu.ip = 0x101Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1024u; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1025u; break;
        case 0x1025u:
            vm->cpu.ip = 0x1025u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1028u; break;
        case 0x1028u:
            vm->cpu.ip = 0x1028u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x102Au; break;
        case 0x102Au:
            vm->cpu.ip = 0x102Au;
            st = pr_vm_call_far(vm, 0x102Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x102Fu:
            vm->cpu.ip = 0x102Fu;
            vm->cpu.di = (uint16_t)(0x0E8Eu);
            pc = 0x1032u; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1033u; break;
        case 0x1033u:
            vm->cpu.ip = 0x1033u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1034u; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            st = pr_vm_call_far(vm, 0x1039u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1039u:
            vm->cpu.ip = 0x1039u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x103Cu; break;
        case 0x103Cu:
            vm->cpu.ip = 0x103Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x103Du; break;
        case 0x103Du:
            vm->cpu.ip = 0x103Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1041u; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1042u; break;
        case 0x1042u:
            vm->cpu.ip = 0x1042u;
            st = pr_vm_call_far(vm, 0x1047u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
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
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1051u; break;
        case 0x1051u:
            vm->cpu.ip = 0x1051u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1052u; break;
        case 0x1052u:
            vm->cpu.ip = 0x1052u;
            st = pr_vm_call_far(vm, 0x1057u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1057u:
            vm->cpu.ip = 0x1057u;
            vm->cpu.di = (uint16_t)(0x0E95u);
            pc = 0x105Au; break;
        case 0x105Au:
            vm->cpu.ip = 0x105Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x105Bu; break;
        case 0x105Bu:
            vm->cpu.ip = 0x105Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x105Cu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            st = pr_vm_call_far(vm, 0x1061u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1061u:
            vm->cpu.ip = 0x1061u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1065u; break;
        case 0x1065u:
            vm->cpu.ip = 0x1065u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1069u; break;
        case 0x1069u:
            vm->cpu.ip = 0x1069u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x106Au; break;
        case 0x106Au:
            vm->cpu.ip = 0x106Au;
            st = pr_vm_call_far(vm, 0x106Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x106Fu:
            vm->cpu.ip = 0x106Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x1072u; break;
        case 0x1072u:
            vm->cpu.ip = 0x1072u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x10u); }
            pc = 0x1078u; break;
        case 0x1078u:
            vm->cpu.ip = 0x1078u;
            pc = pr_cc_ae(&vm->cpu) ? 0x10A2u : 0x107Au; break;
        case 0x107Au:
            vm->cpu.ip = 0x107Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x107Eu; break;
        case 0x107Eu:
            vm->cpu.ip = 0x107Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1080u; break;
        case 0x1080u:
            vm->cpu.ip = 0x1080u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1083u; break;
        case 0x1083u:
            vm->cpu.ip = 0x1083u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1084u; break;
        case 0x1084u:
            vm->cpu.ip = 0x1084u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1085u; break;
        case 0x1085u:
            vm->cpu.ip = 0x1085u;
            st = pr_vm_call_far(vm, 0x108Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x108Au:
            vm->cpu.ip = 0x108Au;
            vm->cpu.di = (uint16_t)(0x0E9Bu);
            pc = 0x108Du; break;
        case 0x108Du:
            vm->cpu.ip = 0x108Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x108Eu; break;
        case 0x108Eu:
            vm->cpu.ip = 0x108Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x108Fu; break;
        case 0x108Fu:
            vm->cpu.ip = 0x108Fu;
            st = pr_vm_call_far(vm, 0x1094u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1094u:
            vm->cpu.ip = 0x1094u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1097u; break;
        case 0x1097u:
            vm->cpu.ip = 0x1097u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1098u; break;
        case 0x1098u:
            vm->cpu.ip = 0x1098u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1099u; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x109Cu; break;
        case 0x109Cu:
            vm->cpu.ip = 0x109Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            st = pr_vm_call_far(vm, 0x10A2u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10A2u:
            vm->cpu.ip = 0x10A2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x10A6u; break;
        case 0x10A6u:
            vm->cpu.ip = 0x10A6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10A7u; break;
        case 0x10A7u:
            vm->cpu.ip = 0x10A7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10A8u; break;
        case 0x10A8u:
            vm->cpu.ip = 0x10A8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x10ABu; break;
        case 0x10ABu:
            vm->cpu.ip = 0x10ABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10ACu; break;
        case 0x10ACu:
            vm->cpu.ip = 0x10ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10ADu; break;
        case 0x10ADu:
            vm->cpu.ip = 0x10ADu;
            st = pr_vm_call_far(vm, 0x10B2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10B2u:
            vm->cpu.ip = 0x10B2u;
            vm->cpu.di = (uint16_t)(0x0EA2u);
            pc = 0x10B5u; break;
        case 0x10B5u:
            vm->cpu.ip = 0x10B5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10B6u; break;
        case 0x10B6u:
            vm->cpu.ip = 0x10B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10B7u; break;
        case 0x10B7u:
            vm->cpu.ip = 0x10B7u;
            st = pr_vm_call_far(vm, 0x10BCu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10BCu:
            vm->cpu.ip = 0x10BCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x10BFu; break;
        case 0x10BFu:
            vm->cpu.ip = 0x10BFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10C0u; break;
        case 0x10C0u:
            vm->cpu.ip = 0x10C0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10C1u; break;
        case 0x10C1u:
            vm->cpu.ip = 0x10C1u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x10C4u; break;
        case 0x10C4u:
            vm->cpu.ip = 0x10C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10C5u; break;
        case 0x10C5u:
            vm->cpu.ip = 0x10C5u;
            st = pr_vm_call_far(vm, 0x10CAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10CAu:
            vm->cpu.ip = 0x10CAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x10CDu; break;
        case 0x10CDu:
            vm->cpu.ip = 0x10CDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x10D3u; break;
        case 0x10D3u:
            vm->cpu.ip = 0x10D3u;
            pc = pr_cc_b(&vm->cpu) ? 0x10EBu : 0x10D5u; break;
        case 0x10D5u:
            vm->cpu.ip = 0x10D5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x10D8u; break;
        case 0x10D8u:
            vm->cpu.ip = 0x10D8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x10DEu; break;
        case 0x10DEu:
            vm->cpu.ip = 0x10DEu;
            pc = pr_cc_e(&vm->cpu) ? 0x10EBu : 0x10E0u; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x10E9u; break;
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x111Au : 0x10EBu; break;
        case 0x10EBu:
            vm->cpu.ip = 0x10EBu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x10F0u; break;
        case 0x10F0u:
            vm->cpu.ip = 0x10F0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x111Au : 0x10F2u; break;
        case 0x10F2u:
            vm->cpu.ip = 0x10F2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x10F6u; break;
        case 0x10F6u:
            vm->cpu.ip = 0x10F6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10F7u; break;
        case 0x10F7u:
            vm->cpu.ip = 0x10F7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            st = pr_vm_call_far(vm, 0x1102u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1102u:
            vm->cpu.ip = 0x1102u;
            vm->cpu.di = (uint16_t)(0x0EA8u);
            pc = 0x1105u; break;
        case 0x1105u:
            vm->cpu.ip = 0x1105u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1106u; break;
        case 0x1106u:
            vm->cpu.ip = 0x1106u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            st = pr_vm_call_far(vm, 0x110Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x110Cu:
            vm->cpu.ip = 0x110Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x110Fu; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1110u; break;
        case 0x1110u:
            vm->cpu.ip = 0x1110u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1111u; break;
        case 0x1111u:
            vm->cpu.ip = 0x1111u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1115u; break;
        case 0x1115u:
            vm->cpu.ip = 0x1115u;
            st = pr_vm_call_far(vm, 0x111Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x111Fu; break;
        case 0x111Fu:
            vm->cpu.ip = 0x111Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1149u : 0x1121u; break;
        case 0x1121u:
            vm->cpu.ip = 0x1121u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x1125u; break;
        case 0x1125u:
            vm->cpu.ip = 0x1125u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1126u; break;
        case 0x1126u:
            vm->cpu.ip = 0x1126u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1127u; break;
        case 0x1127u:
            vm->cpu.ip = 0x1127u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x112Au; break;
        case 0x112Au:
            vm->cpu.ip = 0x112Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x112Bu; break;
        case 0x112Bu:
            vm->cpu.ip = 0x112Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            st = pr_vm_call_far(vm, 0x1131u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1131u:
            vm->cpu.ip = 0x1131u;
            vm->cpu.di = (uint16_t)(0x0EAEu);
            pc = 0x1134u; break;
        case 0x1134u:
            vm->cpu.ip = 0x1134u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1135u; break;
        case 0x1135u:
            vm->cpu.ip = 0x1135u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1136u; break;
        case 0x1136u:
            vm->cpu.ip = 0x1136u;
            st = pr_vm_call_far(vm, 0x113Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x113Bu:
            vm->cpu.ip = 0x113Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x113Eu; break;
        case 0x113Eu:
            vm->cpu.ip = 0x113Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x113Fu; break;
        case 0x113Fu:
            vm->cpu.ip = 0x113Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1140u; break;
        case 0x1140u:
            vm->cpu.ip = 0x1140u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1144u; break;
        case 0x1144u:
            vm->cpu.ip = 0x1144u;
            st = pr_vm_call_far(vm, 0x1149u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1149u:
            vm->cpu.ip = 0x1149u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x114Cu; break;
        case 0x114Cu:
            vm->cpu.ip = 0x114Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1151u; break;
        case 0x1151u:
            vm->cpu.ip = 0x1151u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x1156u; break;
        case 0x1156u:
            vm->cpu.ip = 0x1156u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu), (uint16_t)(vm->cpu.ax));
            pc = 0x1159u; break;
        case 0x1159u:
            vm->cpu.ip = 0x1159u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint16_t)(vm->cpu.dx));
            pc = 0x115Cu; break;
        case 0x115Cu:
            vm->cpu.ip = 0x115Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu)));
            pc = 0x115Fu; break;
        case 0x115Fu:
            vm->cpu.ip = 0x115Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u))));
            pc = 0x1162u; break;
        case 0x1162u:
            vm->cpu.ip = 0x1162u;
            pc = pr_cc_e(&vm->cpu) ? 0x1194u : 0x1164u; break;
        case 0x1164u:
            vm->cpu.ip = 0x1164u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u)));
            pc = 0x1167u; break;
        case 0x1167u:
            vm->cpu.ip = 0x1167u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x116Au; break;
        case 0x116Au:
            vm->cpu.ip = 0x116Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x116Du; break;
        case 0x116Du:
            vm->cpu.ip = 0x116Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu)));
            pc = 0x1170u; break;
        case 0x1170u:
            vm->cpu.ip = 0x1170u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1172u; break;
        case 0x1172u:
            vm->cpu.ip = 0x1172u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1173u; break;
        case 0x1173u:
            vm->cpu.ip = 0x1173u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1175u; break;
        case 0x1175u:
            vm->cpu.ip = 0x1175u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1176u; break;
        case 0x1176u:
            vm->cpu.ip = 0x1176u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1179u; break;
        case 0x1179u:
            vm->cpu.ip = 0x1179u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x117Bu; break;
        case 0x117Bu:
            vm->cpu.ip = 0x117Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x117Cu; break;
        case 0x117Cu:
            vm->cpu.ip = 0x117Cu;
            st = pr_vm_call_far(vm, 0x1181u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1181u:
            vm->cpu.ip = 0x1181u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu)));
            pc = 0x1184u; break;
        case 0x1184u:
            vm->cpu.ip = 0x1184u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x1188u; break;
        case 0x1188u:
            vm->cpu.ip = 0x1188u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x118Cu; break;
        case 0x118Cu:
            vm->cpu.ip = 0x118Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu), (uint16_t)(vm->cpu.ax));
            pc = 0x118Fu; break;
        case 0x118Fu:
            vm->cpu.ip = 0x118Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint16_t)(vm->cpu.dx));
            pc = 0x1192u; break;
        case 0x1192u:
            vm->cpu.ip = 0x1192u;
            pc = 0x115Cu; break;
        case 0x1194u:
            vm->cpu.ip = 0x1194u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1198u; break;
        case 0x1198u:
            vm->cpu.ip = 0x1198u;
            pc = pr_cc_ne(&vm->cpu) ? 0x11A4u : 0x119Au; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6821u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x119Fu; break;
        case 0x119Fu:
            vm->cpu.ip = 0x119Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x11A4u : 0x11A1u; break;
        case 0x11A1u:
            vm->cpu.ip = 0x11A1u;
            pc = 0x1247u; break;
        case 0x11A4u:
            vm->cpu.ip = 0x11A4u;
            st = pr_vm_call_far(vm, 0x11A9u, 0x0709u, 0x0CABu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11A9u:
            vm->cpu.ip = 0x11A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11ABu; break;
        case 0x11ABu:
            vm->cpu.ip = 0x11ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11ACu; break;
        case 0x11ACu:
            vm->cpu.ip = 0x11ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11AEu; break;
        case 0x11AEu:
            vm->cpu.ip = 0x11AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11AFu; break;
        case 0x11AFu:
            vm->cpu.ip = 0x11AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x11B1u; break;
        case 0x11B1u:
            vm->cpu.ip = 0x11B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11B2u; break;
        case 0x11B2u:
            vm->cpu.ip = 0x11B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x11B4u; break;
        case 0x11B4u:
            vm->cpu.ip = 0x11B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11B5u; break;
        case 0x11B5u:
            vm->cpu.ip = 0x11B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x11B7u; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11B8u; break;
        case 0x11B8u:
            vm->cpu.ip = 0x11B8u;
            st = pr_vm_call_far(vm, 0x11BDu, 0x03F1u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11BDu:
            vm->cpu.ip = 0x11BDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u)));
            pc = 0x11C0u; break;
        case 0x11C0u:
            vm->cpu.ip = 0x11C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x11C3u; break;
        case 0x11C3u:
            vm->cpu.ip = 0x11C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11C5u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11C6u; break;
        case 0x11C6u:
            vm->cpu.ip = 0x11C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11C8u; break;
        case 0x11C8u:
            vm->cpu.ip = 0x11C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11C9u; break;
        case 0x11C9u:
            vm->cpu.ip = 0x11C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11CBu; break;
        case 0x11CBu:
            vm->cpu.ip = 0x11CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11CCu; break;
        case 0x11CCu:
            vm->cpu.ip = 0x11CCu;
            st = pr_vm_call_far(vm, 0x11D1u, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11D1u:
            vm->cpu.ip = 0x11D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x11D4u; break;
        case 0x11D4u:
            vm->cpu.ip = 0x11D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x11D7u; break;
        case 0x11D7u:
            vm->cpu.ip = 0x11D7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11D9u; break;
        case 0x11D9u:
            vm->cpu.ip = 0x11D9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x11DCu; break;
        case 0x11DCu:
            vm->cpu.ip = 0x11DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11DDu; break;
        case 0x11DDu:
            vm->cpu.ip = 0x11DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11DFu; break;
        case 0x11DFu:
            vm->cpu.ip = 0x11DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11E0u; break;
        case 0x11E0u:
            vm->cpu.ip = 0x11E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x11E2u; break;
        case 0x11E2u:
            vm->cpu.ip = 0x11E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11E3u; break;
        case 0x11E3u:
            vm->cpu.ip = 0x11E3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB9u));
            pc = 0x11E6u; break;
        case 0x11E6u:
            vm->cpu.ip = 0x11E6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11E7u; break;
        case 0x11E7u:
            vm->cpu.ip = 0x11E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11E8u; break;
        case 0x11E8u:
            vm->cpu.ip = 0x11E8u;
            vm->cpu.di = (uint16_t)(0x0EB2u);
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11ECu; break;
        case 0x11ECu:
            vm->cpu.ip = 0x11ECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            st = pr_vm_call_far(vm, 0x11F2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11F2u:
            vm->cpu.ip = 0x11F2u;
            st = pr_vm_call_far(vm, 0x11F7u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11F7u:
            vm->cpu.ip = 0x11F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11F9u; break;
        case 0x11F9u:
            vm->cpu.ip = 0x11F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11FAu; break;
        case 0x11FAu:
            vm->cpu.ip = 0x11FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x11FCu; break;
        case 0x11FCu:
            vm->cpu.ip = 0x11FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11FDu; break;
        case 0x11FDu:
            vm->cpu.ip = 0x11FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x11FFu; break;
        case 0x11FFu:
            vm->cpu.ip = 0x11FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1200u; break;
        case 0x1200u:
            vm->cpu.ip = 0x1200u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1202u; break;
        case 0x1202u:
            vm->cpu.ip = 0x1202u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1203u; break;
        case 0x1203u:
            vm->cpu.ip = 0x1203u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1205u; break;
        case 0x1205u:
            vm->cpu.ip = 0x1205u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1206u; break;
        case 0x1206u:
            vm->cpu.ip = 0x1206u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1208u; break;
        case 0x1208u:
            vm->cpu.ip = 0x1208u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1209u; break;
        case 0x1209u:
            vm->cpu.ip = 0x1209u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBEu));
            pc = 0x120Cu; break;
        case 0x120Cu:
            vm->cpu.ip = 0x120Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x120Du; break;
        case 0x120Du:
            vm->cpu.ip = 0x120Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x120Eu; break;
        case 0x120Eu:
            vm->cpu.ip = 0x120Eu;
            vm->cpu.di = (uint16_t)(0x0E64u);
            pc = 0x1211u; break;
        case 0x1211u:
            vm->cpu.ip = 0x1211u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1212u; break;
        case 0x1212u:
            vm->cpu.ip = 0x1212u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1213u; break;
        case 0x1213u:
            vm->cpu.ip = 0x1213u;
            st = pr_vm_call_far(vm, 0x1218u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            st = pr_vm_call_far(vm, 0x121Du, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x121Du:
            vm->cpu.ip = 0x121Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x121Fu; break;
        case 0x121Fu:
            vm->cpu.ip = 0x121Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1220u; break;
        case 0x1220u:
            vm->cpu.ip = 0x1220u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x1222u; break;
        case 0x1222u:
            vm->cpu.ip = 0x1222u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1223u; break;
        case 0x1223u:
            vm->cpu.ip = 0x1223u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1225u; break;
        case 0x1225u:
            vm->cpu.ip = 0x1225u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1226u; break;
        case 0x1226u:
            vm->cpu.ip = 0x1226u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB4u));
            pc = 0x1229u; break;
        case 0x1229u:
            vm->cpu.ip = 0x1229u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x122Au; break;
        case 0x122Au:
            vm->cpu.ip = 0x122Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x122Bu; break;
        case 0x122Bu:
            vm->cpu.ip = 0x122Bu;
            vm->cpu.di = (uint16_t)(0x0EB8u);
            pc = 0x122Eu; break;
        case 0x122Eu:
            vm->cpu.ip = 0x122Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x122Fu; break;
        case 0x122Fu:
            vm->cpu.ip = 0x122Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1230u; break;
        case 0x1230u:
            vm->cpu.ip = 0x1230u;
            st = pr_vm_call_far(vm, 0x1235u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1235u:
            vm->cpu.ip = 0x1235u;
            st = pr_vm_call_far(vm, 0x123Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x123Au:
            vm->cpu.ip = 0x123Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x01u));
            pc = 0x123Eu; break;
        case 0x123Eu:
            vm->cpu.ip = 0x123Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(0x00u));
            pc = 0x1242u; break;
        case 0x1242u:
            vm->cpu.ip = 0x1242u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6821u), (uint8_t)(0x00u));
            pc = 0x1247u; break;
        case 0x1247u:
            vm->cpu.ip = 0x1247u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBEu));
            pc = 0x124Au; break;
        case 0x124Au:
            vm->cpu.ip = 0x124Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x124Bu; break;
        case 0x124Bu:
            vm->cpu.ip = 0x124Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x124Cu; break;
        case 0x124Cu:
            vm->cpu.ip = 0x124Cu;
            vm->cpu.di = (uint16_t)(0x0E64u);
            pc = 0x124Fu; break;
        case 0x124Fu:
            vm->cpu.ip = 0x124Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1250u; break;
        case 0x1250u:
            vm->cpu.ip = 0x1250u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1251u; break;
        case 0x1251u:
            vm->cpu.ip = 0x1251u;
            st = pr_vm_call_far(vm, 0x1256u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1256u:
            vm->cpu.ip = 0x1256u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1259u; break;
        case 0x1259u:
            vm->cpu.ip = 0x1259u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x125Au; break;
        case 0x125Au:
            vm->cpu.ip = 0x125Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x125Bu; break;
        case 0x125Bu:
            vm->cpu.ip = 0x125Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x125Du; break;
        case 0x125Du:
            vm->cpu.ip = 0x125Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x125Eu; break;
        case 0x125Eu:
            vm->cpu.ip = 0x125Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1260u; break;
        case 0x1260u:
            vm->cpu.ip = 0x1260u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1261u; break;
        case 0x1261u:
            vm->cpu.ip = 0x1261u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1263u; break;
        case 0x1263u:
            vm->cpu.ip = 0x1263u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1264u; break;
        case 0x1264u:
            vm->cpu.ip = 0x1264u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1267u; break;
        case 0x1267u:
            vm->cpu.ip = 0x1267u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1269u; break;
        case 0x1269u:
            vm->cpu.ip = 0x1269u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x126Au; break;
        case 0x126Au:
            vm->cpu.ip = 0x126Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x126Cu; break;
        case 0x126Cu:
            vm->cpu.ip = 0x126Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x126Du; break;
        case 0x126Du:
            vm->cpu.ip = 0x126Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x126Fu; break;
        case 0x126Fu:
            vm->cpu.ip = 0x126Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1270u; break;
        case 0x1270u:
            vm->cpu.ip = 0x1270u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x1273u; break;
        case 0x1273u:
            vm->cpu.ip = 0x1273u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x1278u; break;
        case 0x1278u:
            vm->cpu.ip = 0x1278u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x127Du; break;
        case 0x127Du:
            vm->cpu.ip = 0x127Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x127Fu; break;
        case 0x127Fu:
            vm->cpu.ip = 0x127Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1280u; break;
        case 0x1280u:
            vm->cpu.ip = 0x1280u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x1283u; break;
        case 0x1283u:
            vm->cpu.ip = 0x1283u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1284u; break;
        case 0x1284u:
            vm->cpu.ip = 0x1284u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1285u; break;
        case 0x1285u:
            vm->cpu.ip = 0x1285u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC9u));
            pc = 0x1288u; break;
        case 0x1288u:
            vm->cpu.ip = 0x1288u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1289u; break;
        case 0x1289u:
            vm->cpu.ip = 0x1289u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x128Au; break;
        case 0x128Au:
            vm->cpu.ip = 0x128Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCBu));
            pc = 0x128Du; break;
        case 0x128Du:
            vm->cpu.ip = 0x128Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x128Eu; break;
        case 0x128Eu:
            vm->cpu.ip = 0x128Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            st = pr_vm_call_far(vm, 0x1294u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1294u:
            vm->cpu.ip = 0x1294u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1297u; break;
        case 0x1297u:
            vm->cpu.ip = 0x1297u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x129Au; break;
        case 0x129Au:
            vm->cpu.ip = 0x129Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x129Du; break;
        case 0x129Du:
            vm->cpu.ip = 0x129Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x12A2u : 0x129Fu; break;
        case 0x129Fu:
            vm->cpu.ip = 0x129Fu;
            pc = 0x146Fu; break;
        case 0x12A2u:
            vm->cpu.ip = 0x12A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x12A5u; break;
        case 0x12A5u:
            vm->cpu.ip = 0x12A5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x52u);
            pc = 0x12A7u; break;
        case 0x12A7u:
            vm->cpu.ip = 0x12A7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12B6u : 0x12A9u; break;
        case 0x12A9u:
            vm->cpu.ip = 0x12A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x12ACu; break;
        case 0x12ACu:
            vm->cpu.ip = 0x12ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x12AFu; break;
        case 0x12AFu:
            vm->cpu.ip = 0x12AFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12B0u; break;
        case 0x12B0u:
            vm->cpu.ip = 0x12B0u;
            st = pr_vm_call_near(vm, 0x12B3u, 0x14D0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12B3u:
            vm->cpu.ip = 0x12B3u;
            pc = 0x146Fu; break;
        case 0x12B6u:
            vm->cpu.ip = 0x12B6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x55u);
            pc = 0x12B8u; break;
        case 0x12B8u:
            vm->cpu.ip = 0x12B8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x132Eu : 0x12BAu; break;
        case 0x12BAu:
            vm->cpu.ip = 0x12BAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x12BDu; break;
        case 0x12BDu:
            vm->cpu.ip = 0x12BDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12C2u; break;
        case 0x12C2u:
            vm->cpu.ip = 0x12C2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12DEu : 0x12C4u; break;
        case 0x12C4u:
            vm->cpu.ip = 0x12C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAFu));
            pc = 0x12C7u; break;
        case 0x12C7u:
            vm->cpu.ip = 0x12C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x12C8u; break;
        case 0x12C8u:
            vm->cpu.ip = 0x12C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12C9u; break;
        case 0x12C9u:
            vm->cpu.ip = 0x12C9u;
            vm->cpu.di = (uint16_t)(0x0EC3u);
            pc = 0x12CCu; break;
        case 0x12CCu:
            vm->cpu.ip = 0x12CCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12CDu; break;
        case 0x12CDu:
            vm->cpu.ip = 0x12CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12CEu; break;
        case 0x12CEu:
            vm->cpu.ip = 0x12CEu;
            st = pr_vm_call_far(vm, 0x12D3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12D3u:
            vm->cpu.ip = 0x12D3u;
            st = pr_vm_call_far(vm, 0x12D8u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12D8u:
            vm->cpu.ip = 0x12D8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x12DCu; break;
        case 0x12DCu:
            vm->cpu.ip = 0x12DCu;
            pc = 0x132Bu; break;
        case 0x12DEu:
            vm->cpu.ip = 0x12DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x12E1u; break;
        case 0x12E1u:
            vm->cpu.ip = 0x12E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x12E4u; break;
        case 0x12E4u:
            vm->cpu.ip = 0x12E4u;
            st = pr_vm_call_far(vm, 0x12E9u, 0x0096u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12E9u:
            vm->cpu.ip = 0x12E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x12EBu; break;
        case 0x12EBu:
            vm->cpu.ip = 0x12EBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1301u : 0x12EDu; break;
        case 0x12EDu:
            vm->cpu.ip = 0x12EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x12F0u; break;
        case 0x12F0u:
            vm->cpu.ip = 0x12F0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12F5u; break;
        case 0x12F5u:
            vm->cpu.ip = 0x12F5u;
            pc = pr_cc_be(&vm->cpu) ? 0x132Bu : 0x12F7u; break;
        case 0x12F7u:
            vm->cpu.ip = 0x12F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x12FAu; break;
        case 0x12FAu:
            vm->cpu.ip = 0x12FAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x12FFu; break;
        case 0x12FFu:
            vm->cpu.ip = 0x12FFu;
            pc = pr_cc_ae(&vm->cpu) ? 0x132Bu : 0x1301u; break;
        case 0x1301u:
            vm->cpu.ip = 0x1301u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x1304u; break;
        case 0x1304u:
            vm->cpu.ip = 0x1304u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1307u; break;
        case 0x1307u:
            vm->cpu.ip = 0x1307u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x130Au; break;
        case 0x130Au:
            vm->cpu.ip = 0x130Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x130Cu; break;
        case 0x130Cu:
            vm->cpu.ip = 0x130Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x130Du; break;
        case 0x130Du:
            vm->cpu.ip = 0x130Du;
            st = pr_vm_call_near(vm, 0x1310u, 0x1A8Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1310u:
            vm->cpu.ip = 0x1310u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1315u; break;
        case 0x1315u:
            vm->cpu.ip = 0x1315u;
            pc = pr_cc_e(&vm->cpu) ? 0x131Eu : 0x1317u; break;
        case 0x1317u:
            vm->cpu.ip = 0x1317u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x131Au; break;
        case 0x131Au:
            vm->cpu.ip = 0x131Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x131Eu; break;
        case 0x131Eu:
            vm->cpu.ip = 0x131Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1321u; break;
        case 0x1321u:
            vm->cpu.ip = 0x1321u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1325u; break;
        case 0x1325u:
            vm->cpu.ip = 0x1325u;
            pc = pr_cc_ne(&vm->cpu) ? 0x132Bu : 0x1327u; break;
        case 0x1327u:
            vm->cpu.ip = 0x1327u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(0x01u));
            pc = 0x132Bu; break;
        case 0x132Bu:
            vm->cpu.ip = 0x132Bu;
            pc = 0x146Fu; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x1330u; break;
        case 0x1330u:
            vm->cpu.ip = 0x1330u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1357u : 0x1332u; break;
        case 0x1332u:
            vm->cpu.ip = 0x1332u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x1335u; break;
        case 0x1335u:
            vm->cpu.ip = 0x1335u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1338u; break;
        case 0x1338u:
            vm->cpu.ip = 0x1338u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1339u; break;
        case 0x1339u:
            vm->cpu.ip = 0x1339u;
            st = pr_vm_call_near(vm, 0x133Cu, 0x0D70u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x133Cu:
            vm->cpu.ip = 0x133Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x133Eu; break;
        case 0x133Eu:
            vm->cpu.ip = 0x133Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x134Cu : 0x1340u; break;
        case 0x1340u:
            vm->cpu.ip = 0x1340u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x1343u; break;
        case 0x1343u:
            vm->cpu.ip = 0x1343u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1346u; break;
        case 0x1346u:
            vm->cpu.ip = 0x1346u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1347u; break;
        case 0x1347u:
            vm->cpu.ip = 0x1347u;
            st = pr_vm_call_near(vm, 0x134Au, 0x1734u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x134Au:
            vm->cpu.ip = 0x134Au;
            pc = 0x1350u; break;
        case 0x134Cu:
            vm->cpu.ip = 0x134Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x1350u; break;
        case 0x1350u:
            vm->cpu.ip = 0x1350u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(0x01u));
            pc = 0x1354u; break;
        case 0x1354u:
            vm->cpu.ip = 0x1354u;
            pc = 0x146Fu; break;
        case 0x1357u:
            vm->cpu.ip = 0x1357u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x1359u; break;
        case 0x1359u:
            vm->cpu.ip = 0x1359u;
            pc = pr_cc_e(&vm->cpu) ? 0x135Eu : 0x135Bu; break;
        case 0x135Bu:
            vm->cpu.ip = 0x135Bu;
            pc = 0x1418u; break;
        case 0x135Eu:
            vm->cpu.ip = 0x135Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x1361u; break;
        case 0x1361u:
            vm->cpu.ip = 0x1361u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1364u; break;
        case 0x1364u:
            vm->cpu.ip = 0x1364u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1365u; break;
        case 0x1365u:
            vm->cpu.ip = 0x1365u;
            st = pr_vm_call_near(vm, 0x1368u, 0x0D70u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1368u:
            vm->cpu.ip = 0x1368u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x136Au; break;
        case 0x136Au:
            vm->cpu.ip = 0x136Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x136Fu : 0x136Cu; break;
        case 0x136Cu:
            vm->cpu.ip = 0x136Cu;
            pc = 0x1412u; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u)));
            pc = 0x1372u; break;
        case 0x1372u:
            vm->cpu.ip = 0x1372u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x1375u; break;
        case 0x1375u:
            vm->cpu.ip = 0x1375u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x1378u; break;
        case 0x1378u:
            vm->cpu.ip = 0x1378u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x137Bu; break;
        case 0x137Bu:
            vm->cpu.ip = 0x137Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x137Du; break;
        case 0x137Du:
            vm->cpu.ip = 0x137Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x137Eu; break;
        case 0x137Eu:
            vm->cpu.ip = 0x137Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1380u; break;
        case 0x1380u:
            vm->cpu.ip = 0x1380u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1381u; break;
        case 0x1381u:
            vm->cpu.ip = 0x1381u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1383u; break;
        case 0x1383u:
            vm->cpu.ip = 0x1383u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1384u; break;
        case 0x1384u:
            vm->cpu.ip = 0x1384u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1386u; break;
        case 0x1386u:
            vm->cpu.ip = 0x1386u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1387u; break;
        case 0x1387u:
            vm->cpu.ip = 0x1387u;
            st = pr_vm_call_far(vm, 0x138Cu, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x138Cu:
            vm->cpu.ip = 0x138Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x138Eu; break;
        case 0x138Eu:
            vm->cpu.ip = 0x138Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x138Fu; break;
        case 0x138Fu:
            vm->cpu.ip = 0x138Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x1391u; break;
        case 0x1391u:
            vm->cpu.ip = 0x1391u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1394u; break;
        case 0x1394u:
            vm->cpu.ip = 0x1394u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1395u; break;
        case 0x1395u:
            vm->cpu.ip = 0x1395u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1397u; break;
        case 0x1397u:
            vm->cpu.ip = 0x1397u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1398u; break;
        case 0x1398u:
            vm->cpu.ip = 0x1398u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x139Au; break;
        case 0x139Au:
            vm->cpu.ip = 0x139Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x139Bu; break;
        case 0x139Bu:
            vm->cpu.ip = 0x139Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x139Du; break;
        case 0x139Du:
            vm->cpu.ip = 0x139Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x139Eu; break;
        case 0x139Eu:
            vm->cpu.ip = 0x139Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x13A2u; break;
        case 0x13A2u:
            vm->cpu.ip = 0x13A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13A3u; break;
        case 0x13A3u:
            vm->cpu.ip = 0x13A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13A4u; break;
        case 0x13A4u:
            vm->cpu.ip = 0x13A4u;
            vm->cpu.di = (uint16_t)(0x0ED3u);
            pc = 0x13A7u; break;
        case 0x13A7u:
            vm->cpu.ip = 0x13A7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13A8u; break;
        case 0x13A8u:
            vm->cpu.ip = 0x13A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13A9u; break;
        case 0x13A9u:
            vm->cpu.ip = 0x13A9u;
            st = pr_vm_call_far(vm, 0x13AEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13AEu:
            vm->cpu.ip = 0x13AEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x13B1u; break;
        case 0x13B1u:
            vm->cpu.ip = 0x13B1u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x13B2u; break;
        case 0x13B2u:
            vm->cpu.ip = 0x13B2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B3u; break;
        case 0x13B3u:
            vm->cpu.ip = 0x13B3u;
            st = pr_vm_call_far(vm, 0x13B8u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13B8u:
            vm->cpu.ip = 0x13B8u;
            vm->cpu.di = (uint16_t)(0x0ED9u);
            pc = 0x13BBu; break;
        case 0x13BBu:
            vm->cpu.ip = 0x13BBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13BCu; break;
        case 0x13BCu:
            vm->cpu.ip = 0x13BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13BDu; break;
        case 0x13BDu:
            vm->cpu.ip = 0x13BDu;
            st = pr_vm_call_far(vm, 0x13C2u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13C2u:
            vm->cpu.ip = 0x13C2u;
            st = pr_vm_call_far(vm, 0x13C7u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13C7u:
            vm->cpu.ip = 0x13C7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB5u));
            pc = 0x13CAu; break;
        case 0x13CAu:
            vm->cpu.ip = 0x13CAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13CBu; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13CCu; break;
        case 0x13CCu:
            vm->cpu.ip = 0x13CCu;
            vm->cpu.di = (uint16_t)(0x0EEEu);
            pc = 0x13CFu; break;
        case 0x13CFu:
            vm->cpu.ip = 0x13CFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13D0u; break;
        case 0x13D0u:
            vm->cpu.ip = 0x13D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13D1u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            st = pr_vm_call_far(vm, 0x13D6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13D6u:
            vm->cpu.ip = 0x13D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x13D8u; break;
        case 0x13D8u:
            vm->cpu.ip = 0x13D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13D9u; break;
        case 0x13D9u:
            vm->cpu.ip = 0x13D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13DCu; break;
        case 0x13DCu:
            vm->cpu.ip = 0x13DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x13DEu; break;
        case 0x13DEu:
            vm->cpu.ip = 0x13DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13DFu; break;
        case 0x13DFu:
            vm->cpu.ip = 0x13DFu;
            st = pr_vm_call_far(vm, 0x13E4u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13E4u:
            vm->cpu.ip = 0x13E4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x13E6u; break;
        case 0x13E6u:
            vm->cpu.ip = 0x13E6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x13FFu : 0x13E8u; break;
        case 0x13E8u:
            vm->cpu.ip = 0x13E8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x13ECu; break;
        case 0x13ECu:
            vm->cpu.ip = 0x13ECu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x13F0u; break;
        case 0x13F0u:
            vm->cpu.ip = 0x13F0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x13F3u; break;
        case 0x13F3u:
            vm->cpu.ip = 0x13F3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x13F6u; break;
        case 0x13F6u:
            vm->cpu.ip = 0x13F6u;
            st = pr_vm_call_far(vm, 0x13FBu, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13FBu:
            vm->cpu.ip = 0x13FBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x01u));
            pc = 0x13FFu; break;
        case 0x13FFu:
            vm->cpu.ip = 0x13FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1401u; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1402u; break;
        case 0x1402u:
            vm->cpu.ip = 0x1402u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x1404u; break;
        case 0x1404u:
            vm->cpu.ip = 0x1404u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1405u; break;
        case 0x1405u:
            vm->cpu.ip = 0x1405u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1408u; break;
        case 0x1408u:
            vm->cpu.ip = 0x1408u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x140Au; break;
        case 0x140Au:
            vm->cpu.ip = 0x140Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x140Bu; break;
        case 0x140Bu:
            vm->cpu.ip = 0x140Bu;
            st = pr_vm_call_far(vm, 0x1410u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1410u:
            vm->cpu.ip = 0x1410u;
            pc = 0x1416u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x1416u; break;
        case 0x1416u:
            vm->cpu.ip = 0x1416u;
            pc = 0x146Fu; break;
        case 0x1418u:
            vm->cpu.ip = 0x1418u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x141Au; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1428u : 0x141Cu; break;
        case 0x141Cu:
            vm->cpu.ip = 0x141Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x141Fu; break;
        case 0x141Fu:
            vm->cpu.ip = 0x141Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1423u; break;
        case 0x1423u:
            vm->cpu.ip = 0x1423u;
            st = pr_vm_call_near(vm, 0x1426u, 0x17EDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1426u:
            vm->cpu.ip = 0x1426u;
            pc = 0x146Fu; break;
        case 0x1428u:
            vm->cpu.ip = 0x1428u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Au);
            pc = 0x142Au; break;
        case 0x142Au:
            vm->cpu.ip = 0x142Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1438u : 0x142Cu; break;
        case 0x142Cu:
            vm->cpu.ip = 0x142Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x142Fu; break;
        case 0x142Fu:
            vm->cpu.ip = 0x142Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1432u; break;
        case 0x1432u:
            vm->cpu.ip = 0x1432u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1433u; break;
        case 0x1433u:
            vm->cpu.ip = 0x1433u;
            st = pr_vm_call_near(vm, 0x1436u, 0x189Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            pc = 0x146Fu; break;
        case 0x1438u:
            vm->cpu.ip = 0x1438u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x143Au; break;
        case 0x143Au:
            vm->cpu.ip = 0x143Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x145Cu : 0x143Cu; break;
        case 0x143Cu:
            vm->cpu.ip = 0x143Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x143Fu; break;
        case 0x143Fu:
            vm->cpu.ip = 0x143Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            st = pr_vm_call_near(vm, 0x1446u, 0x0D70u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1446u:
            vm->cpu.ip = 0x1446u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1448u; break;
        case 0x1448u:
            vm->cpu.ip = 0x1448u;
            pc = pr_cc_e(&vm->cpu) ? 0x1456u : 0x144Au; break;
        case 0x144Au:
            vm->cpu.ip = 0x144Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x144Du; break;
        case 0x144Du:
            vm->cpu.ip = 0x144Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1450u; break;
        case 0x1450u:
            vm->cpu.ip = 0x1450u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1451u; break;
        case 0x1451u:
            vm->cpu.ip = 0x1451u;
            st = pr_vm_call_near(vm, 0x1454u, 0x1CEEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            pc = 0x145Au; break;
        case 0x1456u:
            vm->cpu.ip = 0x1456u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x145Au; break;
        case 0x145Au:
            vm->cpu.ip = 0x145Au;
            pc = 0x146Fu; break;
        case 0x145Cu:
            vm->cpu.ip = 0x145Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x145Eu; break;
        case 0x145Eu:
            vm->cpu.ip = 0x145Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x146Fu : 0x1460u; break;
        case 0x1460u:
            vm->cpu.ip = 0x1460u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x1463u; break;
        case 0x1463u:
            vm->cpu.ip = 0x1463u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu)));
            pc = 0x1466u; break;
        case 0x1466u:
            vm->cpu.ip = 0x1466u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x1469u; break;
        case 0x1469u:
            vm->cpu.ip = 0x1469u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x146Au; break;
        case 0x146Au:
            vm->cpu.ip = 0x146Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x146Bu; break;
        case 0x146Bu:
            vm->cpu.ip = 0x146Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x146Cu; break;
        case 0x146Cu:
            vm->cpu.ip = 0x146Cu;
            st = pr_vm_call_near(vm, 0x146Fu, 0x1F52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x146Fu:
            vm->cpu.ip = 0x146Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u)));
            pc = 0x1472u; break;
        case 0x1472u:
            vm->cpu.ip = 0x1472u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x1475u; break;
        case 0x1475u:
            vm->cpu.ip = 0x1475u;
            st = pr_vm_call_far(vm, 0x147Au, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x147Au:
            vm->cpu.ip = 0x147Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x147Du; break;
        case 0x147Du:
            vm->cpu.ip = 0x147Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C7u))));
            pc = 0x1482u; break;
        case 0x1482u:
            vm->cpu.ip = 0x1482u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u)));
            pc = 0x1485u; break;
        case 0x1485u:
            vm->cpu.ip = 0x1485u;
            pc = pr_cc_e(&vm->cpu) ? 0x148Bu : 0x1487u; break;
        case 0x1487u:
            vm->cpu.ip = 0x1487u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x01u));
            pc = 0x148Bu; break;
        case 0x148Bu:
            vm->cpu.ip = 0x148Bu;
            pc = 0x0F30u; break;
        case 0x148Eu:
            vm->cpu.ip = 0x148Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1490u; break;
        case 0x1490u:
            vm->cpu.ip = 0x1490u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1491u; break;
        case 0x1491u:
            vm->cpu.ip = 0x1491u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_0ef8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_0ef8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
