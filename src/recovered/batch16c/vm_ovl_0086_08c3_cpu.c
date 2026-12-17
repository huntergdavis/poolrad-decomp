#include "poolrad/batch16c_vm.h"

/* OVL_0086_08C3: canonical_seg=0x0086 entry=0x08C3 reachable_end=0x0A7E (443 code B, 462 bound B) */
pr_vm_status pr_vm_body_ovl_0086_08c3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x08C3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x08C3u:
            vm->cpu.ip = 0x08C3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x08C4u; break;
        case 0x08C4u:
            vm->cpu.ip = 0x08C4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x08C6u; break;
        case 0x08C6u:
            vm->cpu.ip = 0x08C6u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0032u));
            pc = 0x08C9u; break;
        case 0x08C9u:
            vm->cpu.ip = 0x08C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08CCu; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08CEu; break;
        case 0x08CEu:
            vm->cpu.ip = 0x08CEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x08D1u; break;
        case 0x08D1u:
            vm->cpu.ip = 0x08D1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08D2u; break;
        case 0x08D2u:
            vm->cpu.ip = 0x08D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08D3u; break;
        case 0x08D3u:
            vm->cpu.ip = 0x08D3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            st = pr_vm_call_far(vm, 0x08DCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08DCu:
            vm->cpu.ip = 0x08DCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x08E0u; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08E9u : 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x00u));
            pc = 0x08E7u; break;
        case 0x08E7u:
            vm->cpu.ip = 0x08E7u;
            pc = 0x08EFu; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08EFu; break;
        case 0x08EFu:
            vm->cpu.ip = 0x08EFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6C94u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x08F4u; break;
        case 0x08F4u:
            vm->cpu.ip = 0x08F4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08F9u : 0x08F6u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            pc = 0x0A78u; break;
        case 0x08F9u:
            vm->cpu.ip = 0x08F9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x08FDu; break;
        case 0x08FDu:
            vm->cpu.ip = 0x08FDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x090Du : 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x0902u; break;
        case 0x0902u:
            vm->cpu.ip = 0x0902u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            st = pr_vm_call_far(vm, 0x0908u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0908u:
            vm->cpu.ip = 0x0908u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            pc = 0x0913u; break;
        case 0x090Du:
            vm->cpu.ip = 0x090Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0913u; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0919u; break;
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x091Bu; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu)));
            pc = 0x091Eu; break;
        case 0x091Eu:
            vm->cpu.ip = 0x091Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0923u : 0x0920u; break;
        case 0x0920u:
            vm->cpu.ip = 0x0920u;
            pc = 0x0A73u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0926u; break;
        case 0x0926u:
            vm->cpu.ip = 0x0926u;
            pc = 0x092Bu; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x092Eu; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0930u; break;
        case 0x0930u:
            vm->cpu.ip = 0x0930u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0932u; break;
        case 0x0932u:
            vm->cpu.ip = 0x0932u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0934u; break;
        case 0x0934u:
            vm->cpu.ip = 0x0934u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0936u; break;
        case 0x0936u:
            vm->cpu.ip = 0x0936u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x093Au; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u))));
            pc = 0x093Eu; break;
        case 0x093Eu:
            vm->cpu.ip = 0x093Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0943u : 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            pc = 0x0A68u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x0946u; break;
        case 0x0946u:
            vm->cpu.ip = 0x0946u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x094Cu; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x0956u; break;
        case 0x0956u:
            vm->cpu.ip = 0x0956u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint16_t)(vm->cpu.dx));
            pc = 0x095Cu; break;
        case 0x095Cu:
            vm->cpu.ip = 0x095Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0963u; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0965u; break;
        case 0x0965u:
            vm->cpu.ip = 0x0965u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0967u; break;
        case 0x0967u:
            vm->cpu.ip = 0x0967u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x3202u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x096Cu; break;
        case 0x096Cu:
            vm->cpu.ip = 0x096Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0974u : 0x096Eu; break;
        case 0x096Eu:
            vm->cpu.ip = 0x096Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u), (uint8_t)(0x00u));
            pc = 0x0972u; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            pc = 0x0995u; break;
        case 0x0974u:
            vm->cpu.ip = 0x0974u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x0977u; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x097Du; break;
        case 0x097Du:
            vm->cpu.ip = 0x097Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x097Fu; break;
        case 0x097Fu:
            vm->cpu.ip = 0x097Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0981u; break;
        case 0x0981u:
            vm->cpu.ip = 0x0981u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3203u))));
            pc = 0x0989u; break;
        case 0x0989u:
            vm->cpu.ip = 0x0989u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x098Au; break;
        case 0x098Au:
            vm->cpu.ip = 0x098Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x098Cu; break;
        case 0x098Cu:
            vm->cpu.ip = 0x098Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x098Du; break;
        case 0x098Du:
            vm->cpu.ip = 0x098Du;
            st = pr_vm_call_far(vm, 0x0992u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0992u:
            vm->cpu.ip = 0x0992u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0995u; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x0998u; break;
        case 0x0998u:
            vm->cpu.ip = 0x0998u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x099Cu; break;
        case 0x099Cu:
            vm->cpu.ip = 0x099Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x099Eu; break;
        case 0x099Eu:
            vm->cpu.ip = 0x099Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x09A0u; break;
        case 0x09A0u:
            vm->cpu.ip = 0x09A0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x31FCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09E8u : 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x09AAu; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x09ADu; break;
        case 0x09ADu:
            vm->cpu.ip = 0x09ADu;
            st = pr_vm_call_far(vm, 0x09B2u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09B2u:
            vm->cpu.ip = 0x09B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x09B4u; break;
        case 0x09B4u:
            vm->cpu.ip = 0x09B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09B5u; break;
        case 0x09B5u:
            vm->cpu.ip = 0x09B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x09B8u; break;
        case 0x09B8u:
            vm->cpu.ip = 0x09B8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x09BBu; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            st = pr_vm_call_far(vm, 0x09C0u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x09C8u; break;
        case 0x09C8u:
            vm->cpu.ip = 0x09C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x09CBu; break;
        case 0x09CBu:
            vm->cpu.ip = 0x09CBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x09CEu; break;
        case 0x09CEu:
            vm->cpu.ip = 0x09CEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x09D1u; break;
        case 0x09D1u:
            vm->cpu.ip = 0x09D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x09D6u; break;
        case 0x09D6u:
            vm->cpu.ip = 0x09D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            st = pr_vm_call_far(vm, 0x09DCu, 0x00B0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09DCu:
            vm->cpu.ip = 0x09DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x09DEu; break;
        case 0x09DEu:
            vm->cpu.ip = 0x09DEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x09E8u : 0x09E0u; break;
        case 0x09E0u:
            vm->cpu.ip = 0x09E0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu), (uint8_t)(0x00u));
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u), (uint8_t)(0x01u));
            pc = 0x09E8u; break;
        case 0x09E8u:
            vm->cpu.ip = 0x09E8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            pc = pr_cc_be(&vm->cpu) ? 0x0A11u : 0x09EEu; break;
        case 0x09EEu:
            vm->cpu.ip = 0x09EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x09F1u; break;
        case 0x09F1u:
            vm->cpu.ip = 0x09F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x09F7u; break;
        case 0x09F7u:
            vm->cpu.ip = 0x09F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09F8u; break;
        case 0x09F8u:
            vm->cpu.ip = 0x09F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09FDu; break;
        case 0x09FDu:
            vm->cpu.ip = 0x09FDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09FFu; break;
        case 0x09FFu:
            vm->cpu.ip = 0x09FFu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0A03u; break;
        case 0x0A03u:
            vm->cpu.ip = 0x0A03u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3202u))));
            pc = 0x0A07u; break;
        case 0x0A07u:
            vm->cpu.ip = 0x0A07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x0A0Bu; break;
        case 0x0A0Bu:
            vm->cpu.ip = 0x0A0Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            st = pr_vm_call_far(vm, 0x0A11u, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A11u:
            vm->cpu.ip = 0x0A11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x0A14u; break;
        case 0x0A14u:
            vm->cpu.ip = 0x0A14u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A16u; break;
        case 0x0A16u:
            vm->cpu.ip = 0x0A16u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0A1Au; break;
        case 0x0A1Au:
            vm->cpu.ip = 0x0A1Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0A1Cu; break;
        case 0x0A1Cu:
            vm->cpu.ip = 0x0A1Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x3204u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A21u; break;
        case 0x0A21u:
            vm->cpu.ip = 0x0A21u;
            pc = pr_cc_be(&vm->cpu) ? 0x0A68u : 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x0A26u; break;
        case 0x0A26u:
            vm->cpu.ip = 0x0A26u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x0A29u; break;
        case 0x0A29u:
            vm->cpu.ip = 0x0A29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x0A2Cu; break;
        case 0x0A2Cu:
            vm->cpu.ip = 0x0A2Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A2Eu; break;
        case 0x0A2Eu:
            vm->cpu.ip = 0x0A2Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A30u; break;
        case 0x0A30u:
            vm->cpu.ip = 0x0A30u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0A34u; break;
        case 0x0A34u:
            vm->cpu.ip = 0x0A34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3204u))));
            pc = 0x0A38u; break;
        case 0x0A38u:
            vm->cpu.ip = 0x0A38u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A39u; break;
        case 0x0A39u:
            vm->cpu.ip = 0x0A39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x0A3Cu; break;
        case 0x0A3Cu:
            vm->cpu.ip = 0x0A3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A3Du; break;
        case 0x0A3Du:
            vm->cpu.ip = 0x0A3Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A3Eu; break;
        case 0x0A3Eu:
            vm->cpu.ip = 0x0A3Eu;
            st = pr_vm_call_near(vm, 0x0A41u, 0x07D6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A42u; break;
        case 0x0A42u:
            vm->cpu.ip = 0x0A42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A46u; break;
        case 0x0A46u:
            vm->cpu.ip = 0x0A46u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0A49u; break;
        case 0x0A49u:
            vm->cpu.ip = 0x0A49u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A4Au; break;
        case 0x0A4Au:
            vm->cpu.ip = 0x0A4Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x0A4Du; break;
        case 0x0A4Du:
            vm->cpu.ip = 0x0A4Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A4Fu; break;
        case 0x0A4Fu:
            vm->cpu.ip = 0x0A4Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A51u; break;
        case 0x0A51u:
            vm->cpu.ip = 0x0A51u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0A53u; break;
        case 0x0A53u:
            vm->cpu.ip = 0x0A53u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0A55u; break;
        case 0x0A55u:
            vm->cpu.ip = 0x0A55u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3202u))));
            pc = 0x0A59u; break;
        case 0x0A59u:
            vm->cpu.ip = 0x0A59u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A5Au; break;
        case 0x0A5Au:
            vm->cpu.ip = 0x0A5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A5Eu; break;
        case 0x0A5Eu:
            vm->cpu.ip = 0x0A5Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A63u; break;
        case 0x0A63u:
            vm->cpu.ip = 0x0A63u;
            st = pr_vm_call_far(vm, 0x0A68u, 0x00B0u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu)));
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A73u : 0x0A70u; break;
        case 0x0A70u:
            vm->cpu.ip = 0x0A70u;
            pc = 0x0928u; break;
        case 0x0A73u:
            vm->cpu.ip = 0x0A73u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x00u));
            pc = 0x0A78u; break;
        case 0x0A78u:
            vm->cpu.ip = 0x0A78u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0A7Au; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0A7Bu; break;
        case 0x0A7Bu:
            vm->cpu.ip = 0x0A7Bu;
            pr_vm_retf(vm, 0x000Eu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_08c3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_08c3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
