#include "poolrad/batch15b_vm.h"

/* RES_00BA_0BB8: canonical_seg=0x00BA entry=0x0BB8 reachable_end=0x1037 (1151 code B, 1151 bound B) */
pr_vm_status pr_vm_body_res_00ba_0bb8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0BB8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0BB8u:
            vm->cpu.ip = 0x0BB8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0BB9u; break;
        case 0x0BB9u:
            vm->cpu.ip = 0x0BB9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0BBBu; break;
        case 0x0BBBu:
            vm->cpu.ip = 0x0BBBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x0BBEu; break;
        case 0x0BBEu:
            vm->cpu.ip = 0x0BBEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x00u));
            pc = 0x0BC2u; break;
        case 0x0BC2u:
            vm->cpu.ip = 0x0BC2u;
            pc = 0x0BC7u; break;
        case 0x0BC4u:
            vm->cpu.ip = 0x0BC4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0BC7u; break;
        case 0x0BC7u:
            vm->cpu.ip = 0x0BC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            pr_vm_cbw(vm);
            pc = 0x0BCBu; break;
        case 0x0BCBu:
            vm->cpu.ip = 0x0BCBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0BCDu; break;
        case 0x0BCDu:
            vm->cpu.ip = 0x0BCDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0BCFu; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BD2u; break;
        case 0x0BD2u:
            vm->cpu.ip = 0x0BD2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0BD4u; break;
        case 0x0BD4u:
            vm->cpu.ip = 0x0BD4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0BE0u; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Cu); }
            pc = 0x0BE4u; break;
        case 0x0BE4u:
            vm->cpu.ip = 0x0BE4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BC4u : 0x0BE6u; break;
        case 0x0BE6u:
            vm->cpu.ip = 0x0BE6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x00u));
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BEDu; break;
        case 0x0BEDu:
            vm->cpu.ip = 0x0BEDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C7u), (uint8_t)(0x00u));
            pc = 0x0BF3u; break;
        case 0x0BF3u:
            vm->cpu.ip = 0x0BF3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0BFBu; break;
        case 0x0BFBu:
            vm->cpu.ip = 0x0BFBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0C00u; break;
        case 0x0C00u:
            vm->cpu.ip = 0x0C00u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0C03u; break;
        case 0x0C03u:
            vm->cpu.ip = 0x0C03u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C09u; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u), (uint8_t)(0x00u));
            pc = 0x0C0Fu; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C12u; break;
        case 0x0C12u:
            vm->cpu.ip = 0x0C12u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0C14u; break;
        case 0x0C14u:
            vm->cpu.ip = 0x0C14u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C19u; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4846u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C1Eu; break;
        case 0x0C1Eu:
            vm->cpu.ip = 0x0C1Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C21u; break;
        case 0x0C21u:
            vm->cpu.ip = 0x0C21u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C29u : 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            pc = 0x0D84u; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C2Cu; break;
        case 0x0C2Cu:
            vm->cpu.ip = 0x0C2Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C31u; break;
        case 0x0C31u:
            vm->cpu.ip = 0x0C31u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C34u; break;
        case 0x0C34u:
            vm->cpu.ip = 0x0C34u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0037u)));
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0C3Bu; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C43u; break;
        case 0x0C43u:
            vm->cpu.ip = 0x0C43u;
            pc = pr_cc_be(&vm->cpu) ? 0x0C54u : 0x0C45u; break;
        case 0x0C45u:
            vm->cpu.ip = 0x0C45u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C48u; break;
        case 0x0C48u:
            vm->cpu.ip = 0x0C48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0039u))));
            pc = 0x0C4Cu; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C4Eu; break;
        case 0x0C4Eu:
            vm->cpu.ip = 0x0C4Eu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x0C51u; break;
        case 0x0C51u:
            vm->cpu.ip = 0x0C51u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0C54u; break;
        case 0x0C54u:
            vm->cpu.ip = 0x0C54u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x0C57u; break;
        case 0x0C57u:
            vm->cpu.ip = 0x0C57u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C5Au; break;
        case 0x0C5Au:
            vm->cpu.ip = 0x0C5Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0102u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0C5Fu; break;
        case 0x0C5Fu:
            vm->cpu.ip = 0x0C5Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C62u; break;
        case 0x0C62u:
            vm->cpu.ip = 0x0C62u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C67u; break;
        case 0x0C67u:
            vm->cpu.ip = 0x0C67u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C6Cu : 0x0C69u; break;
        case 0x0C69u:
            vm->cpu.ip = 0x0C69u;
            pc = 0x0D70u; break;
        case 0x0C6Cu:
            vm->cpu.ip = 0x0C6Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x0C6Fu; break;
        case 0x0C6Fu:
            vm->cpu.ip = 0x0C6Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4846u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0C73u; break;
        case 0x0C73u:
            vm->cpu.ip = 0x0C73u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C76u; break;
        case 0x0C76u:
            vm->cpu.ip = 0x0C76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C7Cu; break;
        case 0x0C7Cu:
            vm->cpu.ip = 0x0C7Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C7Eu; break;
        case 0x0C7Eu:
            vm->cpu.ip = 0x0C7Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0C80u; break;
        case 0x0C80u:
            vm->cpu.ip = 0x0C80u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0C82u; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5582u))));
            pc = 0x0C86u; break;
        case 0x0C86u:
            vm->cpu.ip = 0x0C86u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C89u; break;
        case 0x0C89u:
            vm->cpu.ip = 0x0C89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0C8Cu; break;
        case 0x0C8Cu:
            vm->cpu.ip = 0x0C8Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0C8Eu; break;
        case 0x0C8Eu:
            vm->cpu.ip = 0x0C8Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x0CB3u : 0x0C90u; break;
        case 0x0C90u:
            vm->cpu.ip = 0x0C90u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x0C92u; break;
        case 0x0C92u:
            vm->cpu.ip = 0x0C92u;
            pc = pr_cc_a(&vm->cpu) ? 0x0CB3u : 0x0C94u; break;
        case 0x0C94u:
            vm->cpu.ip = 0x0C94u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C97u; break;
        case 0x0C97u:
            vm->cpu.ip = 0x0C97u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0C9Au; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0C9Du; break;
        case 0x0C9Du:
            vm->cpu.ip = 0x0C9Du;
            pr_vm_cbw(vm);
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CA5u; break;
        case 0x0CA5u:
            vm->cpu.ip = 0x0CA5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0CA7u; break;
        case 0x0CA7u:
            vm->cpu.ip = 0x0CA7u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu), (uint16_t)(vm->cpu.cx));
            pc = 0x0CACu; break;
        case 0x0CACu:
            vm->cpu.ip = 0x0CACu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu), (uint16_t)(vm->cpu.bx));
            pc = 0x0CB1u; break;
        case 0x0CB1u:
            vm->cpu.ip = 0x0CB1u;
            pc = 0x0CFDu; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x0CB5u; break;
        case 0x0CB5u:
            vm->cpu.ip = 0x0CB5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CFDu : 0x0CB7u; break;
        case 0x0CB7u:
            vm->cpu.ip = 0x0CB7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CBAu; break;
        case 0x0CBAu:
            vm->cpu.ip = 0x0CBAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F0u)));
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F2u))));
            pc = 0x0CC4u; break;
        case 0x0CC4u:
            vm->cpu.ip = 0x0CC4u;
            pc = pr_cc_e(&vm->cpu) ? 0x0CEAu : 0x0CC6u; break;
        case 0x0CC6u:
            vm->cpu.ip = 0x0CC6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CC9u; break;
        case 0x0CC9u:
            vm->cpu.ip = 0x0CC9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F4u)));
            pc = 0x0CCEu; break;
        case 0x0CCEu:
            vm->cpu.ip = 0x0CCEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F6u))));
            pc = 0x0CD3u; break;
        case 0x0CD3u:
            vm->cpu.ip = 0x0CD3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CE8u : 0x0CD5u; break;
        case 0x0CD5u:
            vm->cpu.ip = 0x0CD5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0CD8u; break;
        case 0x0CD8u:
            vm->cpu.ip = 0x0CD8u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0CDBu; break;
        case 0x0CDBu:
            vm->cpu.ip = 0x0CDBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CDEu; break;
        case 0x0CDEu:
            vm->cpu.ip = 0x0CDEu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CE3u; break;
        case 0x0CE3u:
            vm->cpu.ip = 0x0CE3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0CE8u; break;
        case 0x0CE8u:
            vm->cpu.ip = 0x0CE8u;
            pc = 0x0CFDu; break;
        case 0x0CEAu:
            vm->cpu.ip = 0x0CEAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0CEDu; break;
        case 0x0CEDu:
            vm->cpu.ip = 0x0CEDu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0CF0u; break;
        case 0x0CF0u:
            vm->cpu.ip = 0x0CF0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CF3u; break;
        case 0x0CF3u:
            vm->cpu.ip = 0x0CF3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CF8u; break;
        case 0x0CF8u:
            vm->cpu.ip = 0x0CF8u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0CFDu; break;
        case 0x0CFDu:
            vm->cpu.ip = 0x0CFDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D00u; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x49u); }
            pc = 0x0D05u; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D1Au : 0x0D07u; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0D0Du; break;
        case 0x0D0Du:
            vm->cpu.ip = 0x0D0Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D10u; break;
        case 0x0D10u:
            vm->cpu.ip = 0x0D10u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D15u; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0D1Au; break;
        case 0x0D1Au:
            vm->cpu.ip = 0x0D1Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D1Du; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Cu); }
            pc = 0x0D22u; break;
        case 0x0D22u:
            vm->cpu.ip = 0x0D22u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D37u : 0x0D24u; break;
        case 0x0D24u:
            vm->cpu.ip = 0x0D24u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D27u; break;
        case 0x0D27u:
            vm->cpu.ip = 0x0D27u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0D2Au; break;
        case 0x0D2Au:
            vm->cpu.ip = 0x0D2Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0D32u; break;
        case 0x0D32u:
            vm->cpu.ip = 0x0D32u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0D37u; break;
        case 0x0D37u:
            vm->cpu.ip = 0x0D37u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D3Au; break;
        case 0x0D3Au:
            vm->cpu.ip = 0x0D3Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xBAu); }
            pc = 0x0D3Fu; break;
        case 0x0D3Fu:
            vm->cpu.ip = 0x0D3Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D45u : 0x0D41u; break;
        case 0x0D41u:
            vm->cpu.ip = 0x0D41u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x0D45u; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0D4Cu; break;
        case 0x0D4Cu:
            vm->cpu.ip = 0x0D4Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D4Eu; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D50u; break;
        case 0x0D50u:
            vm->cpu.ip = 0x0D50u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0D52u; break;
        case 0x0D52u:
            vm->cpu.ip = 0x0D52u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0D54u; break;
        case 0x0D54u:
            vm->cpu.ip = 0x0D54u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5583u))));
            pc = 0x0D58u; break;
        case 0x0D58u:
            vm->cpu.ip = 0x0D58u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D5Cu; break;
        case 0x0D5Cu:
            vm->cpu.ip = 0x0D5Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D5Fu; break;
        case 0x0D5Fu:
            vm->cpu.ip = 0x0D5Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u))));
            pc = 0x0D64u; break;
        case 0x0D64u:
            vm->cpu.ip = 0x0D64u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D66u; break;
        case 0x0D66u:
            vm->cpu.ip = 0x0D66u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0D68u; break;
        case 0x0D68u:
            vm->cpu.ip = 0x0D68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D70u; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0D77u; break;
        case 0x0D77u:
            vm->cpu.ip = 0x0D77u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0D7Eu; break;
        case 0x0D7Eu:
            vm->cpu.ip = 0x0D7Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pc = 0x0C1Eu; break;
        case 0x0D84u:
            vm->cpu.ip = 0x0D84u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x0D88u; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            pc = 0x0D8Du; break;
        case 0x0D8Au:
            vm->cpu.ip = 0x0D8Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0D8Du; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x0D90u; break;
        case 0x0D90u:
            vm->cpu.ip = 0x0D90u;
            pr_vm_cbw(vm);
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D96u; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D98u; break;
        case 0x0D98u:
            vm->cpu.ip = 0x0D98u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x0D9Du; break;
        case 0x0D9Du:
            vm->cpu.ip = 0x0D9Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DA0u; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u))));
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DA8u; break;
        case 0x0DA8u:
            vm->cpu.ip = 0x0DA8u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u), (uint16_t)(vm->cpu.ax));
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D8Au : 0x0DB3u; break;
        case 0x0DB3u:
            vm->cpu.ip = 0x0DB3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            pc = 0x0DBCu; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0DBCu; break;
        case 0x0DBCu:
            vm->cpu.ip = 0x0DBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DC1u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A2u))));
            pc = 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DD0u; break;
        case 0x0DD0u:
            vm->cpu.ip = 0x0DD0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DD3u; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0DD5u; break;
        case 0x0DD5u:
            vm->cpu.ip = 0x0DD5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0114u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0DE4u; break;
        case 0x0DE4u:
            vm->cpu.ip = 0x0DE4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A4u))));
            pc = 0x0DE9u; break;
        case 0x0DE9u:
            vm->cpu.ip = 0x0DE9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DECu; break;
        case 0x0DECu:
            vm->cpu.ip = 0x0DECu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DEEu; break;
        case 0x0DEEu:
            vm->cpu.ip = 0x0DEEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DF1u; break;
        case 0x0DF1u:
            vm->cpu.ip = 0x0DF1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0DF3u; break;
        case 0x0DF3u:
            vm->cpu.ip = 0x0DF3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0116u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DFBu; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DFDu; break;
        case 0x0DFDu:
            vm->cpu.ip = 0x0DFDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0E02u; break;
        case 0x0E02u:
            vm->cpu.ip = 0x0E02u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A6u))));
            pc = 0x0E07u; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0E0Au; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0E0Cu; break;
        case 0x0E0Cu:
            vm->cpu.ip = 0x0E0Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E0Fu; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0E11u; break;
        case 0x0E11u:
            vm->cpu.ip = 0x0E11u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0118u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0E16u; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DB9u : 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0E20u; break;
        case 0x0E20u:
            vm->cpu.ip = 0x0E20u;
            pc = 0x0E25u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0E25u; break;
        case 0x0E25u:
            vm->cpu.ip = 0x0E25u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0E28u; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            pr_vm_cbw(vm);
            pc = 0x0E29u; break;
        case 0x0E29u:
            vm->cpu.ip = 0x0E29u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x0E2Fu; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0E33u; break;
        case 0x0E33u:
            vm->cpu.ip = 0x0E33u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E22u : 0x0E35u; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x0E39u; break;
        case 0x0E39u:
            vm->cpu.ip = 0x0E39u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E3Cu; break;
        case 0x0E3Cu:
            vm->cpu.ip = 0x0E3Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0101u), (uint8_t)(0x00u));
            pc = 0x0E42u; break;
        case 0x0E42u:
            vm->cpu.ip = 0x0E42u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E45u; break;
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A9u))));
            pc = 0x0E4Au; break;
        case 0x0E4Au:
            vm->cpu.ip = 0x0E4Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E4Du; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E52u; break;
        case 0x0E52u:
            vm->cpu.ip = 0x0E52u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E55u; break;
        case 0x0E55u:
            vm->cpu.ip = 0x0E55u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0072u))));
            pc = 0x0E59u; break;
        case 0x0E59u:
            vm->cpu.ip = 0x0E59u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E5Cu; break;
        case 0x0E5Cu:
            vm->cpu.ip = 0x0E5Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E61u; break;
        case 0x0E61u:
            vm->cpu.ip = 0x0E61u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E64u; break;
        case 0x0E64u:
            vm->cpu.ip = 0x0E64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Du))));
            pc = 0x0E68u; break;
        case 0x0E68u:
            vm->cpu.ip = 0x0E68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E6Bu; break;
        case 0x0E6Bu:
            vm->cpu.ip = 0x0E6Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0110u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E70u; break;
        case 0x0E70u:
            vm->cpu.ip = 0x0E70u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E76u; break;
        case 0x0E76u:
            vm->cpu.ip = 0x0E76u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E77u; break;
        case 0x0E77u:
            vm->cpu.ip = 0x0E77u;
            st = pr_vm_call_near(vm, 0x0E7Au, 0x10E6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E7Au:
            vm->cpu.ip = 0x0E7Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E7Du; break;
        case 0x0E7Du:
            vm->cpu.ip = 0x0E7Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x0E85u; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x0E8Au; break;
        case 0x0E8Au:
            vm->cpu.ip = 0x0E8Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0ECDu : 0x0E8Cu; break;
        case 0x0E8Cu:
            vm->cpu.ip = 0x0E8Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E8Fu; break;
        case 0x0E8Fu:
            vm->cpu.ip = 0x0E8Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E92u; break;
        case 0x0E92u:
            vm->cpu.ip = 0x0E92u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E93u; break;
        case 0x0E93u:
            vm->cpu.ip = 0x0E93u;
            st = pr_vm_call_near(vm, 0x0E96u, 0x1282u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E96u:
            vm->cpu.ip = 0x0E96u;
            pr_vm_cbw(vm);
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E99u; break;
        case 0x0E99u:
            vm->cpu.ip = 0x0E99u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0110u))));
            pc = 0x0EA1u; break;
        case 0x0EA1u:
            vm->cpu.ip = 0x0EA1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0EA3u; break;
        case 0x0EA3u:
            vm->cpu.ip = 0x0EA3u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0EA5u; break;
        case 0x0EA5u:
            vm->cpu.ip = 0x0EA5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0110u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EADu; break;
        case 0x0EADu:
            vm->cpu.ip = 0x0EADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0EB0u; break;
        case 0x0EB0u:
            vm->cpu.ip = 0x0EB0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EB3u; break;
        case 0x0EB3u:
            vm->cpu.ip = 0x0EB3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EB4u; break;
        case 0x0EB4u:
            vm->cpu.ip = 0x0EB4u;
            st = pr_vm_call_near(vm, 0x0EB7u, 0x1325u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EB7u:
            vm->cpu.ip = 0x0EB7u;
            pr_vm_cbw(vm);
            pc = 0x0EB8u; break;
        case 0x0EB8u:
            vm->cpu.ip = 0x0EB8u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0EBAu; break;
        case 0x0EBAu:
            vm->cpu.ip = 0x0EBAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EBDu; break;
        case 0x0EBDu:
            vm->cpu.ip = 0x0EBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0119u))));
            pc = 0x0EC2u; break;
        case 0x0EC2u:
            vm->cpu.ip = 0x0EC2u;
            pr_vm_cbw(vm);
            pc = 0x0EC3u; break;
        case 0x0EC3u:
            vm->cpu.ip = 0x0EC3u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0EC5u; break;
        case 0x0EC5u:
            vm->cpu.ip = 0x0EC5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EC8u; break;
        case 0x0EC8u:
            vm->cpu.ip = 0x0EC8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0119u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0ECDu; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0ED0u; break;
        case 0x0ED0u:
            vm->cpu.ip = 0x0ED0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0ED3u; break;
        case 0x0ED3u:
            vm->cpu.ip = 0x0ED3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            st = pr_vm_call_near(vm, 0x0ED7u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ED7u:
            vm->cpu.ip = 0x0ED7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EDAu; break;
        case 0x0EDAu:
            vm->cpu.ip = 0x0EDAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0EDFu; break;
        case 0x0EDFu:
            vm->cpu.ip = 0x0EDFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0EE4u; break;
        case 0x0EE4u:
            vm->cpu.ip = 0x0EE4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0EE7u; break;
        case 0x0EE7u:
            vm->cpu.ip = 0x0EE7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0EEAu; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0EEDu; break;
        case 0x0EEDu:
            vm->cpu.ip = 0x0EEDu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0EF0u; break;
        case 0x0EF0u:
            vm->cpu.ip = 0x0EF0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F39u : 0x0EF2u; break;
        case 0x0EF2u:
            vm->cpu.ip = 0x0EF2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0EF5u; break;
        case 0x0EF5u:
            vm->cpu.ip = 0x0EF5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EFAu; break;
        case 0x0EFAu:
            vm->cpu.ip = 0x0EFAu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F26u : 0x0EFCu; break;
        case 0x0EFCu:
            vm->cpu.ip = 0x0EFCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0EFFu; break;
        case 0x0EFFu:
            vm->cpu.ip = 0x0EFFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F02u; break;
        case 0x0F02u:
            vm->cpu.ip = 0x0F02u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0F05u; break;
        case 0x0F05u:
            vm->cpu.ip = 0x0F05u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0F08u; break;
        case 0x0F08u:
            vm->cpu.ip = 0x0F08u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            st = pr_vm_call_near(vm, 0x0F0Cu, 0x01FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0F0Fu; break;
        case 0x0F0Fu:
            vm->cpu.ip = 0x0F0Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F12u; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0F15u; break;
        case 0x0F15u:
            vm->cpu.ip = 0x0F15u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0F18u; break;
        case 0x0F18u:
            vm->cpu.ip = 0x0F18u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x0F1Bu; break;
        case 0x0F1Bu:
            vm->cpu.ip = 0x0F1Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F1Cu; break;
        case 0x0F1Cu:
            vm->cpu.ip = 0x0F1Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x0F20u; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F21u; break;
        case 0x0F21u:
            vm->cpu.ip = 0x0F21u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F22u; break;
        case 0x0F22u:
            vm->cpu.ip = 0x0F22u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F23u; break;
        case 0x0F23u:
            vm->cpu.ip = 0x0F23u;
            st = pr_vm_call_near(vm, 0x0F26u, 0x0282u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F26u:
            vm->cpu.ip = 0x0F26u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0F29u; break;
        case 0x0F29u:
            vm->cpu.ip = 0x0F29u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0F31u; break;
        case 0x0F31u:
            vm->cpu.ip = 0x0F31u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F34u; break;
        case 0x0F34u:
            vm->cpu.ip = 0x0F34u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0F37u; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            pc = 0x0EEAu; break;
        case 0x0F39u:
            vm->cpu.ip = 0x0F39u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F3Du; break;
        case 0x0F3Du:
            vm->cpu.ip = 0x0F3Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0F43u : 0x0F3Fu; break;
        case 0x0F3Fu:
            vm->cpu.ip = 0x0F3Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x00u));
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F47u; break;
        case 0x0F47u:
            vm->cpu.ip = 0x0F47u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F84u : 0x0F49u; break;
        case 0x0F49u:
            vm->cpu.ip = 0x0F49u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F4Cu; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0102u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x1388u); }
            pc = 0x0F53u; break;
        case 0x0F53u:
            vm->cpu.ip = 0x0F53u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0F61u : 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F58u; break;
        case 0x0F58u:
            vm->cpu.ip = 0x0F58u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0F5Au; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F5Fu; break;
        case 0x0F5Fu:
            vm->cpu.ip = 0x0F5Fu;
            pc = 0x0F6Bu; break;
        case 0x0F61u:
            vm->cpu.ip = 0x0F61u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F64u; break;
        case 0x0F64u:
            vm->cpu.ip = 0x0F64u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0102u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x1388u))); }
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F6Eu; break;
        case 0x0F6Eu:
            vm->cpu.ip = 0x0F6Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u)));
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4846u)));
            pc = 0x0F77u; break;
        case 0x0F77u:
            vm->cpu.ip = 0x0F77u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0F84u : 0x0F79u; break;
        case 0x0F79u:
            vm->cpu.ip = 0x0F79u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4846u)));
            pc = 0x0F7Cu; break;
        case 0x0F7Cu:
            vm->cpu.ip = 0x0F7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F84u; break;
        case 0x0F84u:
            vm->cpu.ip = 0x0F84u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0F87u; break;
        case 0x0F87u:
            vm->cpu.ip = 0x0F87u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F8Au; break;
        case 0x0F8Au:
            vm->cpu.ip = 0x0F8Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F8Bu; break;
        case 0x0F8Bu:
            vm->cpu.ip = 0x0F8Bu;
            st = pr_vm_call_near(vm, 0x0F8Eu, 0x03A0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F8Eu:
            vm->cpu.ip = 0x0F8Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F91u; break;
        case 0x0F91u:
            vm->cpu.ip = 0x0F91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x0F96u; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F98u; break;
        case 0x0F98u:
            vm->cpu.ip = 0x0F98u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F9Au; break;
        case 0x0F9Au:
            vm->cpu.ip = 0x0F9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x0F9Du; break;
        case 0x0F9Du:
            vm->cpu.ip = 0x0F9Du;
            pr_vm_cbw(vm);
            pc = 0x0F9Eu; break;
        case 0x0F9Eu:
            vm->cpu.ip = 0x0F9Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0FA0u; break;
        case 0x0FA0u:
            vm->cpu.ip = 0x0FA0u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0FADu : 0x0FA2u; break;
        case 0x0FA2u:
            vm->cpu.ip = 0x0FA2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FA5u; break;
        case 0x0FA5u:
            vm->cpu.ip = 0x0FA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x0FAAu; break;
        case 0x0FAAu:
            vm->cpu.ip = 0x0FAAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FADu; break;
        case 0x0FADu:
            vm->cpu.ip = 0x0FADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FB0u; break;
        case 0x0FB0u:
            vm->cpu.ip = 0x0FB0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u), (uint8_t)(0x00u));
            pc = 0x0FB6u; break;
        case 0x0FB6u:
            vm->cpu.ip = 0x0FB6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0FBAu; break;
        case 0x0FBAu:
            vm->cpu.ip = 0x0FBAu;
            pc = 0x0FBFu; break;
        case 0x0FBCu:
            vm->cpu.ip = 0x0FBCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0FBFu; break;
        case 0x0FBFu:
            vm->cpu.ip = 0x0FBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            pr_vm_cbw(vm);
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FC5u; break;
        case 0x0FC5u:
            vm->cpu.ip = 0x0FC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u))));
            pc = 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            pr_vm_cbw(vm);
            pc = 0x0FC9u; break;
        case 0x0FC9u:
            vm->cpu.ip = 0x0FC9u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0FCBu; break;
        case 0x0FCBu:
            vm->cpu.ip = 0x0FCBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FCEu; break;
        case 0x0FCEu:
            vm->cpu.ip = 0x0FCEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x0FD3u; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0FD7u; break;
        case 0x0FD7u:
            vm->cpu.ip = 0x0FD7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FDAu; break;
        case 0x0FDAu:
            vm->cpu.ip = 0x0FDAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FDFu; break;
        case 0x0FDFu:
            vm->cpu.ip = 0x0FDFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FBCu : 0x0FE5u; break;
        case 0x0FE5u:
            vm->cpu.ip = 0x0FE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0FE8u; break;
        case 0x0FE8u:
            vm->cpu.ip = 0x0FE8u;
            pr_vm_cbw(vm);
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0FEBu; break;
        case 0x0FEBu:
            vm->cpu.ip = 0x0FEBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x0FEEu; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            pr_vm_cbw(vm);
            pc = 0x0FEFu; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0FF1u; break;
        case 0x0FF1u:
            vm->cpu.ip = 0x0FF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            pr_vm_cbw(vm);
            pc = 0x0FF5u; break;
        case 0x0FF5u:
            vm->cpu.ip = 0x0FF5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0FFAu; break;
        case 0x0FFAu:
            vm->cpu.ip = 0x0FFAu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0FFBu; break;
        case 0x0FFBu:
            vm->cpu.ip = 0x0FFBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FFEu; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0112u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1003u; break;
        case 0x1003u:
            vm->cpu.ip = 0x1003u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1006u; break;
        case 0x1006u:
            vm->cpu.ip = 0x1006u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0098u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x100Cu; break;
        case 0x100Cu:
            vm->cpu.ip = 0x100Cu;
            pc = pr_cc_le(&vm->cpu) ? 0x1029u : 0x100Eu; break;
        case 0x100Eu:
            vm->cpu.ip = 0x100Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1011u; break;
        case 0x1011u:
            vm->cpu.ip = 0x1011u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1016u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            pc = pr_cc_le(&vm->cpu) ? 0x1029u : 0x1018u; break;
        case 0x1018u:
            vm->cpu.ip = 0x1018u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x101Bu; break;
        case 0x101Bu:
            vm->cpu.ip = 0x101Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0098u))));
            pc = 0x1020u; break;
        case 0x1020u:
            vm->cpu.ip = 0x1020u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1027u; break;
        case 0x1027u:
            vm->cpu.ip = 0x1027u;
            pc = 0x1031u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x102Cu; break;
        case 0x102Cu:
            vm->cpu.ip = 0x102Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Bu), (uint8_t)(0x01u));
            pc = 0x1031u; break;
        case 0x1031u:
            vm->cpu.ip = 0x1031u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1033u; break;
        case 0x1033u:
            vm->cpu.ip = 0x1033u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1034u; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_0bb8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_0bb8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
