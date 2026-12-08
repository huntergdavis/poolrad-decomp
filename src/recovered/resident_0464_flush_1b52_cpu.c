#include "poolrad/recovered/resident_0464_flush_1b52_cpu.h"
#include "poolrad/borland_rtl.h"

/* RES_0464_1B52: canonical_seg=0x0464 entry=0x1B52 reachable_end=0x1E5C (778 code B, 778 bound B) */
pr_vm_status pr_vm_body_res_0464_1b52(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1B52u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1B52u:
            vm->cpu.ip = 0x1B52u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1B53u; break;
        case 0x1B53u:
            vm->cpu.ip = 0x1B53u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1B55u; break;
        case 0x1B55u:
            vm->cpu.ip = 0x1B55u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x1B58u; break;
        case 0x1B58u:
            vm->cpu.ip = 0x1B58u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1B5Du; break;
        case 0x1B5Du:
            vm->cpu.ip = 0x1B5Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BCAu : 0x1B5Fu; break;
        case 0x1B5Fu:
            vm->cpu.ip = 0x1B5Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1B61u; break;
        case 0x1B61u:
            vm->cpu.ip = 0x1B61u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1B64u; break;
        case 0x1B64u:
            vm->cpu.ip = 0x1B64u;
            pc = 0x1B69u; break;
        case 0x1B66u:
            vm->cpu.ip = 0x1B66u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1B6Cu; break;
        case 0x1B6Cu:
            vm->cpu.ip = 0x1B6Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x4A28u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1B71u; break;
        case 0x1B71u:
            vm->cpu.ip = 0x1B71u;
            pc = pr_cc_e(&vm->cpu) ? 0x1BC0u : 0x1B73u; break;
        case 0x1B73u:
            vm->cpu.ip = 0x1B73u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1B76u; break;
        case 0x1B76u:
            vm->cpu.ip = 0x1B76u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x1B7Cu; break;
        case 0x1B7Cu:
            vm->cpu.ip = 0x1B7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x1B80u; break;
        case 0x1B80u:
            vm->cpu.ip = 0x1B80u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B82u; break;
        case 0x1B82u:
            vm->cpu.ip = 0x1B82u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x1B86u; break;
        case 0x1B86u:
            vm->cpu.ip = 0x1B86u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1B87u; break;
        case 0x1B87u:
            vm->cpu.ip = 0x1B87u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B88u; break;
        case 0x1B88u:
            vm->cpu.ip = 0x1B88u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1B8Bu; break;
        case 0x1B8Bu:
            vm->cpu.ip = 0x1B8Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0008u));
            pc = 0x1B8Eu; break;
        case 0x1B8Eu:
            vm->cpu.ip = 0x1B8Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B90u; break;
        case 0x1B90u:
            vm->cpu.ip = 0x1B90u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1B92u; break;
        case 0x1B92u:
            vm->cpu.ip = 0x1B92u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4EC0u)));
            pc = 0x1B96u; break;
        case 0x1B96u:
            vm->cpu.ip = 0x1B96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B97u; break;
        case 0x1B97u:
            vm->cpu.ip = 0x1B97u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1B9Au; break;
        case 0x1B9Au:
            vm->cpu.ip = 0x1B9Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1B9Cu; break;
        case 0x1B9Cu:
            vm->cpu.ip = 0x1B9Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u)));
            pc = 0x1BA0u; break;
        case 0x1BA0u:
            vm->cpu.ip = 0x1BA0u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1BA1u; break;
        case 0x1BA1u:
            vm->cpu.ip = 0x1BA1u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1BA2u; break;
        case 0x1BA2u:
            vm->cpu.ip = 0x1BA2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1BA4u; break;
        case 0x1BA4u:
            vm->cpu.ip = 0x1BA4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1BA5u; break;
        case 0x1BA5u:
            vm->cpu.ip = 0x1BA5u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1BA6u; break;
        case 0x1BA6u:
            vm->cpu.ip = 0x1BA6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BA7u; break;
        case 0x1BA7u:
            vm->cpu.ip = 0x1BA7u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1BAAu; break;
        case 0x1BAAu:
            vm->cpu.ip = 0x1BAAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1BACu; break;
        case 0x1BACu:
            vm->cpu.ip = 0x1BACu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1BB0u; break;
        case 0x1BB0u:
            vm->cpu.ip = 0x1BB0u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1BB3u; break;
        case 0x1BB3u:
            vm->cpu.ip = 0x1BB3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1BB5u; break;
        case 0x1BB5u:
            vm->cpu.ip = 0x1BB5u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u))));
            pc = 0x1BB9u; break;
        case 0x1BB9u:
            vm->cpu.ip = 0x1BB9u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1BBAu; break;
        case 0x1BBAu:
            vm->cpu.ip = 0x1BBAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BBBu; break;
        case 0x1BBBu:
            vm->cpu.ip = 0x1BBBu;
            st = pr_vm_call_far(vm, 0x1BC0u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BC0u:
            vm->cpu.ip = 0x1BC0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00A7u); }
            pc = 0x1BC5u; break;
        case 0x1BC5u:
            vm->cpu.ip = 0x1BC5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B66u : 0x1BC7u; break;
        case 0x1BC7u:
            vm->cpu.ip = 0x1BC7u;
            pc = 0x1E25u; break;
        case 0x1BCAu:
            vm->cpu.ip = 0x1BCAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1BCCu; break;
        case 0x1BCCu:
            vm->cpu.ip = 0x1BCCu;
            pc = pr_cc_e(&vm->cpu) ? 0x1BD1u : 0x1BCEu; break;
        case 0x1BCEu:
            vm->cpu.ip = 0x1BCEu;
            pc = 0x1DB8u; break;
        case 0x1BD1u:
            vm->cpu.ip = 0x1BD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1BD3u; break;
        case 0x1BD3u:
            vm->cpu.ip = 0x1BD3u;
            vm->cpu.dx = (uint16_t)(0x03C4u);
            pc = 0x1BD6u; break;
        case 0x1BD6u:
            vm->cpu.ip = 0x1BD6u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1BD7u; break;
        case 0x1BD7u:
            vm->cpu.ip = 0x1BD7u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1BD9u; break;
        case 0x1BD9u:
            vm->cpu.ip = 0x1BD9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1BDCu; break;
        case 0x1BDCu:
            vm->cpu.ip = 0x1BDCu;
            pc = 0x1BE1u; break;
        case 0x1BDEu:
            vm->cpu.ip = 0x1BDEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1BE1u; break;
        case 0x1BE1u:
            vm->cpu.ip = 0x1BE1u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1BE4u; break;
        case 0x1BE4u:
            vm->cpu.ip = 0x1BE4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x4A28u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1BE9u; break;
        case 0x1BE9u:
            vm->cpu.ip = 0x1BE9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BEEu : 0x1BEBu; break;
        case 0x1BEBu:
            vm->cpu.ip = 0x1BEBu;
            pc = 0x1D27u; break;
        case 0x1BEEu:
            vm->cpu.ip = 0x1BEEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1BF1u; break;
        case 0x1BF1u:
            vm->cpu.ip = 0x1BF1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0008u));
            pc = 0x1BF4u; break;
        case 0x1BF4u:
            vm->cpu.ip = 0x1BF4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1BF6u; break;
        case 0x1BF6u:
            vm->cpu.ip = 0x1BF6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1BF8u; break;
        case 0x1BF8u:
            vm->cpu.ip = 0x1BF8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5050u)));
            pc = 0x1BFCu; break;
        case 0x1BFCu:
            vm->cpu.ip = 0x1BFCu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1BFFu; break;
        case 0x1BFFu:
            vm->cpu.ip = 0x1BFFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C01u; break;
        case 0x1C01u:
            vm->cpu.ip = 0x1C01u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u))));
            pc = 0x1C05u; break;
        case 0x1C05u:
            vm->cpu.ip = 0x1C05u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1C06u; break;
        case 0x1C06u:
            vm->cpu.ip = 0x1C06u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1C09u; break;
        case 0x1C09u:
            vm->cpu.ip = 0x1C09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x25F6u))));
            pc = 0x1C0Cu; break;
        case 0x1C0Cu:
            vm->cpu.ip = 0x1C0Cu;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x1C0Fu; break;
        case 0x1C0Fu:
            vm->cpu.ip = 0x1C0Fu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1C10u; break;
        case 0x1C10u:
            vm->cpu.ip = 0x1C10u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C15u; break;
        case 0x1C15u:
            vm->cpu.ip = 0x1C15u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x1C19u; break;
        case 0x1C19u:
            vm->cpu.ip = 0x1C19u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C1Cu; break;
        case 0x1C1Cu:
            vm->cpu.ip = 0x1C1Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C1Fu; break;
        case 0x1C1Fu:
            vm->cpu.ip = 0x1C1Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C22u; break;
        case 0x1C22u:
            vm->cpu.ip = 0x1C22u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C25u; break;
        case 0x1C25u:
            vm->cpu.ip = 0x1C25u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x1C29u; break;
        case 0x1C29u:
            vm->cpu.ip = 0x1C29u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1C2Bu; break;
        case 0x1C2Bu:
            vm->cpu.ip = 0x1C2Bu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x1C2Fu; break;
        case 0x1C2Fu:
            vm->cpu.ip = 0x1C2Fu;
            vm->cpu.ax = (uint16_t)(0xA200u);
            pc = 0x1C32u; break;
        case 0x1C32u:
            vm->cpu.ip = 0x1C32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C33u; break;
        case 0x1C33u:
            vm->cpu.ip = 0x1C33u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1C36u; break;
        case 0x1C36u:
            vm->cpu.ip = 0x1C36u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1C37u; break;
        case 0x1C37u:
            vm->cpu.ip = 0x1C37u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1C3Au; break;
        case 0x1C3Au:
            vm->cpu.ip = 0x1C3Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0004u))); }
            pc = 0x1C3Eu; break;
        case 0x1C3Eu:
            vm->cpu.ip = 0x1C3Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1C41u; break;
        case 0x1C41u:
            vm->cpu.ip = 0x1C41u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C44u; break;
        case 0x1C44u:
            vm->cpu.ip = 0x1C44u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1C47u; break;
        case 0x1C47u:
            vm->cpu.ip = 0x1C47u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C49u; break;
        case 0x1C49u:
            vm->cpu.ip = 0x1C49u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1C4Du; break;
        case 0x1C4Du:
            vm->cpu.ip = 0x1C4Du;
            pc = pr_cc_be(&vm->cpu) ? 0x1C22u : 0x1C4Fu; break;
        case 0x1C4Fu:
            vm->cpu.ip = 0x1C4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x25F7u))));
            pc = 0x1C52u; break;
        case 0x1C52u:
            vm->cpu.ip = 0x1C52u;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x1C55u; break;
        case 0x1C55u:
            vm->cpu.ip = 0x1C55u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1C56u; break;
        case 0x1C56u:
            vm->cpu.ip = 0x1C56u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1C59u; break;
        case 0x1C59u:
            vm->cpu.ip = 0x1C59u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C5Bu; break;
        case 0x1C5Bu:
            vm->cpu.ip = 0x1C5Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x1C5Fu; break;
        case 0x1C5Fu:
            vm->cpu.ip = 0x1C5Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1C60u; break;
        case 0x1C60u:
            vm->cpu.ip = 0x1C60u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C63u; break;
        case 0x1C63u:
            vm->cpu.ip = 0x1C63u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C66u; break;
        case 0x1C66u:
            vm->cpu.ip = 0x1C66u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C69u; break;
        case 0x1C69u:
            vm->cpu.ip = 0x1C69u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C6Cu; break;
        case 0x1C6Cu:
            vm->cpu.ip = 0x1C6Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x1C70u; break;
        case 0x1C70u:
            vm->cpu.ip = 0x1C70u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1C72u; break;
        case 0x1C72u:
            vm->cpu.ip = 0x1C72u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x1C76u; break;
        case 0x1C76u:
            vm->cpu.ip = 0x1C76u;
            vm->cpu.ax = (uint16_t)(0xA200u);
            pc = 0x1C79u; break;
        case 0x1C79u:
            vm->cpu.ip = 0x1C79u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C7Au; break;
        case 0x1C7Au:
            vm->cpu.ip = 0x1C7Au;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1C7Du; break;
        case 0x1C7Du:
            vm->cpu.ip = 0x1C7Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1C7Eu; break;
        case 0x1C7Eu:
            vm->cpu.ip = 0x1C7Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1C81u; break;
        case 0x1C81u:
            vm->cpu.ip = 0x1C81u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0004u))); }
            pc = 0x1C85u; break;
        case 0x1C85u:
            vm->cpu.ip = 0x1C85u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1C88u; break;
        case 0x1C88u:
            vm->cpu.ip = 0x1C88u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C8Bu; break;
        case 0x1C8Bu:
            vm->cpu.ip = 0x1C8Bu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1C8Eu; break;
        case 0x1C8Eu:
            vm->cpu.ip = 0x1C8Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C90u; break;
        case 0x1C90u:
            vm->cpu.ip = 0x1C90u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1C94u; break;
        case 0x1C94u:
            vm->cpu.ip = 0x1C94u;
            pc = pr_cc_be(&vm->cpu) ? 0x1C69u : 0x1C96u; break;
        case 0x1C96u:
            vm->cpu.ip = 0x1C96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x25F8u))));
            pc = 0x1C99u; break;
        case 0x1C99u:
            vm->cpu.ip = 0x1C99u;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x1C9Cu; break;
        case 0x1C9Cu:
            vm->cpu.ip = 0x1C9Cu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1C9Du; break;
        case 0x1C9Du:
            vm->cpu.ip = 0x1C9Du;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1CA0u; break;
        case 0x1CA0u:
            vm->cpu.ip = 0x1CA0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CA2u; break;
        case 0x1CA2u:
            vm->cpu.ip = 0x1CA2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x1CA6u; break;
        case 0x1CA6u:
            vm->cpu.ip = 0x1CA6u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1CA7u; break;
        case 0x1CA7u:
            vm->cpu.ip = 0x1CA7u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1CA8u; break;
        case 0x1CA8u:
            vm->cpu.ip = 0x1CA8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1CABu; break;
        case 0x1CABu:
            vm->cpu.ip = 0x1CABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1CAEu; break;
        case 0x1CAEu:
            vm->cpu.ip = 0x1CAEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1CB1u; break;
        case 0x1CB1u:
            vm->cpu.ip = 0x1CB1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1CB4u; break;
        case 0x1CB4u:
            vm->cpu.ip = 0x1CB4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x1CB8u; break;
        case 0x1CB8u:
            vm->cpu.ip = 0x1CB8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1CBAu; break;
        case 0x1CBAu:
            vm->cpu.ip = 0x1CBAu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x1CBEu; break;
        case 0x1CBEu:
            vm->cpu.ip = 0x1CBEu;
            vm->cpu.ax = (uint16_t)(0xA200u);
            pc = 0x1CC1u; break;
        case 0x1CC1u:
            vm->cpu.ip = 0x1CC1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CC2u; break;
        case 0x1CC2u:
            vm->cpu.ip = 0x1CC2u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1CC5u; break;
        case 0x1CC5u:
            vm->cpu.ip = 0x1CC5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1CC6u; break;
        case 0x1CC6u:
            vm->cpu.ip = 0x1CC6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1CC9u; break;
        case 0x1CC9u:
            vm->cpu.ip = 0x1CC9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0004u))); }
            pc = 0x1CCDu; break;
        case 0x1CCDu:
            vm->cpu.ip = 0x1CCDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1CD0u; break;
        case 0x1CD0u:
            vm->cpu.ip = 0x1CD0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1CD3u; break;
        case 0x1CD3u:
            vm->cpu.ip = 0x1CD3u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1CD6u; break;
        case 0x1CD6u:
            vm->cpu.ip = 0x1CD6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CD8u; break;
        case 0x1CD8u:
            vm->cpu.ip = 0x1CD8u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1CDCu; break;
        case 0x1CDCu:
            vm->cpu.ip = 0x1CDCu;
            pc = pr_cc_be(&vm->cpu) ? 0x1CB1u : 0x1CDEu; break;
        case 0x1CDEu:
            vm->cpu.ip = 0x1CDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x25F9u))));
            pc = 0x1CE1u; break;
        case 0x1CE1u:
            vm->cpu.ip = 0x1CE1u;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x1CE4u; break;
        case 0x1CE4u:
            vm->cpu.ip = 0x1CE4u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1CE5u; break;
        case 0x1CE5u:
            vm->cpu.ip = 0x1CE5u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1CE8u; break;
        case 0x1CE8u:
            vm->cpu.ip = 0x1CE8u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CEAu; break;
        case 0x1CEAu:
            vm->cpu.ip = 0x1CEAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x1CEEu; break;
        case 0x1CEEu:
            vm->cpu.ip = 0x1CEEu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x1CF1u; break;
        case 0x1CF1u:
            vm->cpu.ip = 0x1CF1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1CF4u; break;
        case 0x1CF4u:
            vm->cpu.ip = 0x1CF4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1CF7u; break;
        case 0x1CF7u:
            vm->cpu.ip = 0x1CF7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1CFAu; break;
        case 0x1CFAu:
            vm->cpu.ip = 0x1CFAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1CFDu; break;
        case 0x1CFDu:
            vm->cpu.ip = 0x1CFDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x1D01u; break;
        case 0x1D01u:
            vm->cpu.ip = 0x1D01u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1D03u; break;
        case 0x1D03u:
            vm->cpu.ip = 0x1D03u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x1D07u; break;
        case 0x1D07u:
            vm->cpu.ip = 0x1D07u;
            vm->cpu.ax = (uint16_t)(0xA200u);
            pc = 0x1D0Au; break;
        case 0x1D0Au:
            vm->cpu.ip = 0x1D0Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D0Bu; break;
        case 0x1D0Bu:
            vm->cpu.ip = 0x1D0Bu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1D0Eu; break;
        case 0x1D0Eu:
            vm->cpu.ip = 0x1D0Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1D0Fu; break;
        case 0x1D0Fu:
            vm->cpu.ip = 0x1D0Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1D12u; break;
        case 0x1D12u:
            vm->cpu.ip = 0x1D12u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0004u))); }
            pc = 0x1D16u; break;
        case 0x1D16u:
            vm->cpu.ip = 0x1D16u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1D19u; break;
        case 0x1D19u:
            vm->cpu.ip = 0x1D19u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D1Cu; break;
        case 0x1D1Cu:
            vm->cpu.ip = 0x1D1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D1Fu; break;
        case 0x1D1Fu:
            vm->cpu.ip = 0x1D1Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1D21u; break;
        case 0x1D21u:
            vm->cpu.ip = 0x1D21u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1D25u; break;
        case 0x1D25u:
            vm->cpu.ip = 0x1D25u;
            pc = pr_cc_be(&vm->cpu) ? 0x1CFAu : 0x1D27u; break;
        case 0x1D27u:
            vm->cpu.ip = 0x1D27u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00A7u); }
            pc = 0x1D2Cu; break;
        case 0x1D2Cu:
            vm->cpu.ip = 0x1D2Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x1D31u : 0x1D2Eu; break;
        case 0x1D2Eu:
            vm->cpu.ip = 0x1D2Eu;
            pc = 0x1BDEu; break;
        case 0x1D31u:
            vm->cpu.ip = 0x1D31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1D33u; break;
        case 0x1D33u:
            vm->cpu.ip = 0x1D33u;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x1D36u; break;
        case 0x1D36u:
            vm->cpu.ip = 0x1D36u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1D37u; break;
        case 0x1D37u:
            vm->cpu.ip = 0x1D37u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5060u)));
            pc = 0x1D3Au; break;
        case 0x1D3Au:
            vm->cpu.ip = 0x1D3Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1D3Bu; break;
        case 0x1D3Bu:
            vm->cpu.ip = 0x1D3Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D3Eu; break;
        case 0x1D3Eu:
            vm->cpu.ip = 0x1D3Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1D40u; break;
        case 0x1D40u:
            vm->cpu.ip = 0x1D40u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x1D43u; break;
        case 0x1D43u:
            vm->cpu.ip = 0x1D43u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1D44u; break;
        case 0x1D44u:
            vm->cpu.ip = 0x1D44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1D46u; break;
        case 0x1D46u:
            vm->cpu.ip = 0x1D46u;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x1D49u; break;
        case 0x1D49u:
            vm->cpu.ip = 0x1D49u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1D4Au; break;
        case 0x1D4Au:
            vm->cpu.ip = 0x1D4Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1D4Cu; break;
        case 0x1D4Cu:
            vm->cpu.ip = 0x1D4Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D4Fu; break;
        case 0x1D4Fu:
            vm->cpu.ip = 0x1D4Fu;
            pc = 0x1D54u; break;
        case 0x1D51u:
            vm->cpu.ip = 0x1D51u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1D54u; break;
        case 0x1D54u:
            vm->cpu.ip = 0x1D54u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D57u; break;
        case 0x1D57u:
            vm->cpu.ip = 0x1D57u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x4A28u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1D5Cu; break;
        case 0x1D5Cu:
            vm->cpu.ip = 0x1D5Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x1DA5u : 0x1D5Eu; break;
        case 0x1D5Eu:
            vm->cpu.ip = 0x1D5Eu;
            vm->cpu.ax = (uint16_t)(0xA200u);
            pc = 0x1D61u; break;
        case 0x1D61u:
            vm->cpu.ip = 0x1D61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D62u; break;
        case 0x1D62u:
            vm->cpu.ip = 0x1D62u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1D65u; break;
        case 0x1D65u:
            vm->cpu.ip = 0x1D65u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D68u; break;
        case 0x1D68u:
            vm->cpu.ip = 0x1D68u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1D6Au; break;
        case 0x1D6Au:
            vm->cpu.ip = 0x1D6Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u))));
            pc = 0x1D6Eu; break;
        case 0x1D6Eu:
            vm->cpu.ip = 0x1D6Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D70u; break;
        case 0x1D70u:
            vm->cpu.ip = 0x1D70u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1D71u; break;
        case 0x1D71u:
            vm->cpu.ip = 0x1D71u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1D72u; break;
        case 0x1D72u:
            vm->cpu.ip = 0x1D72u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D73u; break;
        case 0x1D73u:
            vm->cpu.ip = 0x1D73u;
            vm->cpu.ax = (uint16_t)(0xA000u);
            pc = 0x1D76u; break;
        case 0x1D76u:
            vm->cpu.ip = 0x1D76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D77u; break;
        case 0x1D77u:
            vm->cpu.ip = 0x1D77u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1D7Au; break;
        case 0x1D7Au:
            vm->cpu.ip = 0x1D7Au;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D7Du; break;
        case 0x1D7Du:
            vm->cpu.ip = 0x1D7Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1D7Fu; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u))));
            pc = 0x1D83u; break;
        case 0x1D83u:
            vm->cpu.ip = 0x1D83u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D85u; break;
        case 0x1D85u:
            vm->cpu.ip = 0x1D85u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1D86u; break;
        case 0x1D86u:
            vm->cpu.ip = 0x1D86u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1D87u; break;
        case 0x1D87u:
            vm->cpu.ip = 0x1D87u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D88u; break;
        case 0x1D88u:
            vm->cpu.ip = 0x1D88u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D8Bu; break;
        case 0x1D8Bu:
            vm->cpu.ip = 0x1D8Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1D8Du; break;
        case 0x1D8Du:
            vm->cpu.ip = 0x1D8Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1D91u; break;
        case 0x1D91u:
            vm->cpu.ip = 0x1D91u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D94u; break;
        case 0x1D94u:
            vm->cpu.ip = 0x1D94u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1D96u; break;
        case 0x1D96u:
            vm->cpu.ip = 0x1D96u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u))));
            pc = 0x1D9Au; break;
        case 0x1D9Au:
            vm->cpu.ip = 0x1D9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1D9Cu; break;
        case 0x1D9Cu:
            vm->cpu.ip = 0x1D9Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1D9Eu; break;
        case 0x1D9Eu:
            vm->cpu.ip = 0x1D9Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1D9Fu; break;
        case 0x1D9Fu:
            vm->cpu.ip = 0x1D9Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DA0u; break;
        case 0x1DA0u:
            vm->cpu.ip = 0x1DA0u;
            st = pr_vm_call_far(vm, 0x1DA5u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DA5u:
            vm->cpu.ip = 0x1DA5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0028u))); }
            pc = 0x1DA9u; break;
        case 0x1DA9u:
            vm->cpu.ip = 0x1DA9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00A7u); }
            pc = 0x1DAEu; break;
        case 0x1DAEu:
            vm->cpu.ip = 0x1DAEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D51u : 0x1DB0u; break;
        case 0x1DB0u:
            vm->cpu.ip = 0x1DB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1DB2u; break;
        case 0x1DB2u:
            vm->cpu.ip = 0x1DB2u;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x1DB5u; break;
        case 0x1DB5u:
            vm->cpu.ip = 0x1DB5u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1DB6u; break;
        case 0x1DB6u:
            vm->cpu.ip = 0x1DB6u;
            pc = 0x1E25u; break;
        case 0x1DB8u:
            vm->cpu.ip = 0x1DB8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1DBAu; break;
        case 0x1DBAu:
            vm->cpu.ip = 0x1DBAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E25u : 0x1DBCu; break;
        case 0x1DBCu:
            vm->cpu.ip = 0x1DBCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1DBEu; break;
        case 0x1DBEu:
            vm->cpu.ip = 0x1DBEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1DC1u; break;
        case 0x1DC1u:
            vm->cpu.ip = 0x1DC1u;
            pc = 0x1DC6u; break;
        case 0x1DC3u:
            vm->cpu.ip = 0x1DC3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1DC6u; break;
        case 0x1DC6u:
            vm->cpu.ip = 0x1DC6u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1DC9u; break;
        case 0x1DC9u:
            vm->cpu.ip = 0x1DC9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x4A28u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1DCEu; break;
        case 0x1DCEu:
            vm->cpu.ip = 0x1DCEu;
            pc = pr_cc_e(&vm->cpu) ? 0x1E1Eu : 0x1DD0u; break;
        case 0x1DD0u:
            vm->cpu.ip = 0x1DD0u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1DD3u; break;
        case 0x1DD3u:
            vm->cpu.ip = 0x1DD3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1DD5u; break;
        case 0x1DD5u:
            vm->cpu.ip = 0x1DD5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x1DD9u; break;
        case 0x1DD9u:
            vm->cpu.ip = 0x1DD9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x1DDDu; break;
        case 0x1DDDu:
            vm->cpu.ip = 0x1DDDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1DDFu; break;
        case 0x1DDFu:
            vm->cpu.ip = 0x1DDFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x1DE3u; break;
        case 0x1DE3u:
            vm->cpu.ip = 0x1DE3u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1DE4u; break;
        case 0x1DE4u:
            vm->cpu.ip = 0x1DE4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DE5u; break;
        case 0x1DE5u:
            vm->cpu.ip = 0x1DE5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1DE8u; break;
        case 0x1DE8u:
            vm->cpu.ip = 0x1DE8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0008u));
            pc = 0x1DEBu; break;
        case 0x1DEBu:
            vm->cpu.ip = 0x1DEBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1DEDu; break;
        case 0x1DEDu:
            vm->cpu.ip = 0x1DEDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1DEFu; break;
        case 0x1DEFu:
            vm->cpu.ip = 0x1DEFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x51E0u)));
            pc = 0x1DF3u; break;
        case 0x1DF3u:
            vm->cpu.ip = 0x1DF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DF4u; break;
        case 0x1DF4u:
            vm->cpu.ip = 0x1DF4u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1DF7u; break;
        case 0x1DF7u:
            vm->cpu.ip = 0x1DF7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1DF9u; break;
        case 0x1DF9u:
            vm->cpu.ip = 0x1DF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u)));
            pc = 0x1DFDu; break;
        case 0x1DFDu:
            vm->cpu.ip = 0x1DFDu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x1E00u; break;
        case 0x1E00u:
            vm->cpu.ip = 0x1E00u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E02u; break;
        case 0x1E02u:
            vm->cpu.ip = 0x1E02u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1E03u; break;
        case 0x1E03u:
            vm->cpu.ip = 0x1E03u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1E04u; break;
        case 0x1E04u:
            vm->cpu.ip = 0x1E04u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E05u; break;
        case 0x1E05u:
            vm->cpu.ip = 0x1E05u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1E08u; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1E0Au; break;
        case 0x1E0Au:
            vm->cpu.ip = 0x1E0Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1E0Eu; break;
        case 0x1E0Eu:
            vm->cpu.ip = 0x1E0Eu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1E11u; break;
        case 0x1E11u:
            vm->cpu.ip = 0x1E11u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1E13u; break;
        case 0x1E13u:
            vm->cpu.ip = 0x1E13u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u))));
            pc = 0x1E17u; break;
        case 0x1E17u:
            vm->cpu.ip = 0x1E17u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1E18u; break;
        case 0x1E18u:
            vm->cpu.ip = 0x1E18u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E19u; break;
        case 0x1E19u:
            vm->cpu.ip = 0x1E19u;
            st = pr_vm_call_far(vm, 0x1E1Eu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E1Eu:
            vm->cpu.ip = 0x1E1Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00A7u); }
            pc = 0x1E23u; break;
        case 0x1E23u:
            vm->cpu.ip = 0x1E23u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DC3u : 0x1E25u; break;
        case 0x1E25u:
            vm->cpu.ip = 0x1E25u;
            vm->cpu.di = (uint16_t)(0x4A28u);
            pc = 0x1E28u; break;
        case 0x1E28u:
            vm->cpu.ip = 0x1E28u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1E29u; break;
        case 0x1E29u:
            vm->cpu.ip = 0x1E29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E2Au; break;
        case 0x1E2Au:
            vm->cpu.ip = 0x1E2Au;
            vm->cpu.ax = (uint16_t)(0x00A8u);
            pc = 0x1E2Du; break;
        case 0x1E2Du:
            vm->cpu.ip = 0x1E2Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E2Eu; break;
        case 0x1E2Eu:
            vm->cpu.ip = 0x1E2Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E30u; break;
        case 0x1E30u:
            vm->cpu.ip = 0x1E30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E31u; break;
        case 0x1E31u:
            vm->cpu.ip = 0x1E31u;
            st = pr_vm_call_far(vm, 0x1E36u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E36u:
            vm->cpu.ip = 0x1E36u;
            vm->cpu.di = (uint16_t)(0x4C20u);
            pc = 0x1E39u; break;
        case 0x1E39u:
            vm->cpu.ip = 0x1E39u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1E3Au; break;
        case 0x1E3Au:
            vm->cpu.ip = 0x1E3Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E3Bu; break;
        case 0x1E3Bu:
            vm->cpu.ip = 0x1E3Bu;
            vm->cpu.ax = (uint16_t)(0x0150u);
            pc = 0x1E3Eu; break;
        case 0x1E3Eu:
            vm->cpu.ip = 0x1E3Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E3Fu; break;
        case 0x1E3Fu:
            vm->cpu.ip = 0x1E3Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x1E41u; break;
        case 0x1E41u:
            vm->cpu.ip = 0x1E41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E42u; break;
        case 0x1E42u:
            vm->cpu.ip = 0x1E42u;
            st = pr_vm_call_far(vm, 0x1E47u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E47u:
            vm->cpu.ip = 0x1E47u;
            vm->cpu.di = (uint16_t)(0x4D70u);
            pc = 0x1E4Au; break;
        case 0x1E4Au:
            vm->cpu.ip = 0x1E4Au;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1E4Bu; break;
        case 0x1E4Bu:
            vm->cpu.ip = 0x1E4Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E4Cu; break;
        case 0x1E4Cu:
            vm->cpu.ip = 0x1E4Cu;
            vm->cpu.ax = (uint16_t)(0x0150u);
            pc = 0x1E4Fu; break;
        case 0x1E4Fu:
            vm->cpu.ip = 0x1E4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E50u; break;
        case 0x1E50u:
            vm->cpu.ip = 0x1E50u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E52u; break;
        case 0x1E52u:
            vm->cpu.ip = 0x1E52u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E53u; break;
        case 0x1E53u:
            vm->cpu.ip = 0x1E53u;
            st = pr_vm_call_far(vm, 0x1E58u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E58u:
            vm->cpu.ip = 0x1E58u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1E5Au; break;
        case 0x1E5Au:
            vm->cpu.ip = 0x1E5Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1E5Bu; break;
        case 0x1E5Bu:
            vm->cpu.ip = 0x1E5Bu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0464_1b52(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0464_1b52(&vm);
    *cpu_inout = vm.cpu;
    return st;
}

void pr_vm_register_res0464_flush_1b52(void)
{
    static const pr_vm_entry entries[] = {
        { "RES_0464_1B52", 0x0464u, 0x1B52u, 778u, 0u, pr_vm_body_res_0464_1b52 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
