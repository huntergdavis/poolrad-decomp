#include "poolrad/batch16c_vm.h"

/* OVL_0077_0AB3: canonical_seg=0x0077 entry=0x0AB3 reachable_end=0x0D20 (621 code B, 701 bound B) */
pr_vm_status pr_vm_body_ovl_0077_0ab3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0AB3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0AB3u:
            vm->cpu.ip = 0x0AB3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0AB4u; break;
        case 0x0AB4u:
            vm->cpu.ip = 0x0AB4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0AB6u; break;
        case 0x0AB6u:
            vm->cpu.ip = 0x0AB6u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0132u));
            pc = 0x0ABAu; break;
        case 0x0ABAu:
            vm->cpu.ip = 0x0ABAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0ABFu; break;
        case 0x0ABFu:
            vm->cpu.ip = 0x0ABFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AC6u : 0x0AC1u; break;
        case 0x0AC1u:
            vm->cpu.ip = 0x0AC1u;
            st = pr_vm_call_far(vm, 0x0AC6u, 0x03E0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AC6u:
            vm->cpu.ip = 0x0AC6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x0ACAu; break;
        case 0x0ACAu:
            vm->cpu.ip = 0x0ACAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0AD1u; break;
        case 0x0AD1u:
            vm->cpu.ip = 0x0AD1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0AD4u; break;
        case 0x0AD4u:
            vm->cpu.ip = 0x0AD4u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0AD8u; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x471Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0ADBu; break;
        case 0x0ADBu:
            vm->cpu.ip = 0x0ADBu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x471Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x0ADFu; break;
        case 0x0ADFu:
            vm->cpu.ip = 0x0ADFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AE0u; break;
        case 0x0AE0u:
            vm->cpu.ip = 0x0AE0u;
            st = pr_vm_call_near(vm, 0x0AE3u, 0x004Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AE3u:
            vm->cpu.ip = 0x0AE3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0AE6u; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AE7u; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            vm->cpu.di = (uint16_t)(0x0A4Cu);
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AEBu; break;
        case 0x0AEBu:
            vm->cpu.ip = 0x0AEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AECu; break;
        case 0x0AECu:
            vm->cpu.ip = 0x0AECu;
            st = pr_vm_call_far(vm, 0x0AF1u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AF6u : 0x0AF3u; break;
        case 0x0AF3u:
            vm->cpu.ip = 0x0AF3u;
            pc = 0x0D09u; break;
        case 0x0AF6u:
            vm->cpu.ip = 0x0AF6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AF9u; break;
        case 0x0AF9u:
            vm->cpu.ip = 0x0AF9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0AFDu; break;
        case 0x0AFDu:
            vm->cpu.ip = 0x0AFDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0B02u : 0x0AFFu; break;
        case 0x0AFFu:
            vm->cpu.ip = 0x0AFFu;
            pc = 0x0D09u; break;
        case 0x0B02u:
            vm->cpu.ip = 0x0B02u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x00u));
            pc = 0x0B06u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x00u));
            pc = 0x0B0Au; break;
        case 0x0B0Au:
            vm->cpu.ip = 0x0B0Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(0x00u));
            pc = 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x00u));
            pc = 0x0B12u; break;
        case 0x0B12u:
            vm->cpu.ip = 0x0B12u;
            pc = 0x0B17u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u))));
            pc = 0x0B1Au; break;
        case 0x0B1Au:
            vm->cpu.ip = 0x0B1Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B1Cu; break;
        case 0x0B1Cu:
            vm->cpu.ip = 0x0B1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0B20u; break;
        case 0x0B20u:
            vm->cpu.ip = 0x0B20u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0B22u; break;
        case 0x0B22u:
            vm->cpu.ip = 0x0B22u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pc = pr_cc_be(&vm->cpu) ? 0x0B2Du : 0x0B29u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x01u));
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0B31u; break;
        case 0x0B31u:
            vm->cpu.ip = 0x0B31u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B14u : 0x0B33u; break;
        case 0x0B33u:
            vm->cpu.ip = 0x0B33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u), (uint8_t)(0x00u));
            pc = 0x0B37u; break;
        case 0x0B37u:
            vm->cpu.ip = 0x0B37u;
            pc = 0x0B3Cu; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0B3Cu; break;
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x0B3Fu; break;
        case 0x0B3Fu:
            vm->cpu.ip = 0x0B3Fu;
            pr_vm_cbw(vm);
            pc = 0x0B40u; break;
        case 0x0B40u:
            vm->cpu.ip = 0x0B40u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0B42u; break;
        case 0x0B42u:
            vm->cpu.ip = 0x0B42u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0B46u; break;
        case 0x0B46u:
            vm->cpu.ip = 0x0B46u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0B48u; break;
        case 0x0B48u:
            vm->cpu.ip = 0x0B48u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0088u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0B4Eu; break;
        case 0x0B4Eu:
            vm->cpu.ip = 0x0B4Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0B54u : 0x0B50u; break;
        case 0x0B50u:
            vm->cpu.ip = 0x0B50u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(0x01u));
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B39u : 0x0B5Au; break;
        case 0x0B5Au:
            vm->cpu.ip = 0x0B5Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0B5Eu; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0B63u; break;
        case 0x0B63u:
            vm->cpu.ip = 0x0B63u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu))));
            pc = 0x0B68u; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B92u : 0x0B6Au; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECEu));
            pc = 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B6Fu; break;
        case 0x0B6Fu:
            vm->cpu.ip = 0x0B6Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B70u; break;
        case 0x0B70u:
            vm->cpu.ip = 0x0B70u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B74u; break;
        case 0x0B74u:
            vm->cpu.ip = 0x0B74u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B75u; break;
        case 0x0B75u:
            vm->cpu.ip = 0x0B75u;
            st = pr_vm_call_far(vm, 0x0B7Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            vm->cpu.di = (uint16_t)(0x0A6Cu);
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B7Eu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B7Fu; break;
        case 0x0B7Fu:
            vm->cpu.ip = 0x0B7Fu;
            st = pr_vm_call_far(vm, 0x0B84u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B84u:
            vm->cpu.ip = 0x0B84u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0B87u; break;
        case 0x0B87u:
            vm->cpu.ip = 0x0B87u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B89u; break;
        case 0x0B89u:
            vm->cpu.ip = 0x0B89u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B8Du; break;
        case 0x0B8Du:
            vm->cpu.ip = 0x0B8Du;
            st = pr_vm_call_far(vm, 0x0B92u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B96u; break;
        case 0x0B96u:
            vm->cpu.ip = 0x0B96u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BC0u : 0x0B98u; break;
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECEu));
            pc = 0x0B9Cu; break;
        case 0x0B9Cu:
            vm->cpu.ip = 0x0B9Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B9Du; break;
        case 0x0B9Du:
            vm->cpu.ip = 0x0B9Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0BA1u; break;
        case 0x0BA1u:
            vm->cpu.ip = 0x0BA1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BA2u; break;
        case 0x0BA2u:
            vm->cpu.ip = 0x0BA2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            st = pr_vm_call_far(vm, 0x0BA8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            vm->cpu.di = (uint16_t)(0x0A73u);
            pc = 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BACu; break;
        case 0x0BACu:
            vm->cpu.ip = 0x0BACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BADu; break;
        case 0x0BADu:
            vm->cpu.ip = 0x0BADu;
            st = pr_vm_call_far(vm, 0x0BB2u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0BB5u; break;
        case 0x0BB5u:
            vm->cpu.ip = 0x0BB5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BB7u; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0BBAu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BBBu; break;
        case 0x0BBBu:
            vm->cpu.ip = 0x0BBBu;
            st = pr_vm_call_far(vm, 0x0BC0u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0BC4u; break;
        case 0x0BC4u:
            vm->cpu.ip = 0x0BC4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            pc = pr_cc_b(&vm->cpu) ? 0x0BE4u : 0x0BCCu; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0BD0u; break;
        case 0x0BD0u:
            vm->cpu.ip = 0x0BD0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BE4u : 0x0BD8u; break;
        case 0x0BD8u:
            vm->cpu.ip = 0x0BD8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0BDCu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0BE2u; break;
        case 0x0BE2u:
            vm->cpu.ip = 0x0BE2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C19u : 0x0BE4u; break;
        case 0x0BE4u:
            vm->cpu.ip = 0x0BE4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BE8u; break;
        case 0x0BE8u:
            vm->cpu.ip = 0x0BE8u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C19u : 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0BEFu; break;
        case 0x0BEFu:
            vm->cpu.ip = 0x0BEFu;
            pc = pr_cc_e(&vm->cpu) ? 0x0C19u : 0x0BF1u; break;
        case 0x0BF1u:
            vm->cpu.ip = 0x0BF1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECEu));
            pc = 0x0BF5u; break;
        case 0x0BF5u:
            vm->cpu.ip = 0x0BF5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BF7u; break;
        case 0x0BF7u:
            vm->cpu.ip = 0x0BF7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0BFAu; break;
        case 0x0BFAu:
            vm->cpu.ip = 0x0BFAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BFBu; break;
        case 0x0BFBu:
            vm->cpu.ip = 0x0BFBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BFCu; break;
        case 0x0BFCu:
            vm->cpu.ip = 0x0BFCu;
            st = pr_vm_call_far(vm, 0x0C01u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C01u:
            vm->cpu.ip = 0x0C01u;
            vm->cpu.di = (uint16_t)(0x0A7Bu);
            pc = 0x0C04u; break;
        case 0x0C04u:
            vm->cpu.ip = 0x0C04u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C05u; break;
        case 0x0C05u:
            vm->cpu.ip = 0x0C05u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            st = pr_vm_call_far(vm, 0x0C0Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C0Bu:
            vm->cpu.ip = 0x0C0Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0C0Eu; break;
        case 0x0C0Eu:
            vm->cpu.ip = 0x0C0Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C0Fu; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C10u; break;
        case 0x0C10u:
            vm->cpu.ip = 0x0C10u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0C13u; break;
        case 0x0C13u:
            vm->cpu.ip = 0x0C13u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C14u; break;
        case 0x0C14u:
            vm->cpu.ip = 0x0C14u;
            st = pr_vm_call_far(vm, 0x0C19u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0C47u : 0x0C1Fu; break;
        case 0x0C1Fu:
            vm->cpu.ip = 0x0C1Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECEu));
            pc = 0x0C23u; break;
        case 0x0C23u:
            vm->cpu.ip = 0x0C23u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C25u; break;
        case 0x0C25u:
            vm->cpu.ip = 0x0C25u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0C28u; break;
        case 0x0C28u:
            vm->cpu.ip = 0x0C28u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C29u; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C2Au; break;
        case 0x0C2Au:
            vm->cpu.ip = 0x0C2Au;
            st = pr_vm_call_far(vm, 0x0C2Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C2Fu:
            vm->cpu.ip = 0x0C2Fu;
            vm->cpu.di = (uint16_t)(0x0A82u);
            pc = 0x0C32u; break;
        case 0x0C32u:
            vm->cpu.ip = 0x0C32u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C33u; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C34u; break;
        case 0x0C34u:
            vm->cpu.ip = 0x0C34u;
            st = pr_vm_call_far(vm, 0x0C39u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C39u:
            vm->cpu.ip = 0x0C39u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0C3Cu; break;
        case 0x0C3Cu:
            vm->cpu.ip = 0x0C3Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C3Du; break;
        case 0x0C3Du:
            vm->cpu.ip = 0x0C3Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0C41u; break;
        case 0x0C41u:
            vm->cpu.ip = 0x0C41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C42u; break;
        case 0x0C42u:
            vm->cpu.ip = 0x0C42u;
            st = pr_vm_call_far(vm, 0x0C47u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C47u:
            vm->cpu.ip = 0x0C47u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECEu));
            pc = 0x0C4Bu; break;
        case 0x0C4Bu:
            vm->cpu.ip = 0x0C4Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C4Cu; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C4Du; break;
        case 0x0C4Du:
            vm->cpu.ip = 0x0C4Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0C50u; break;
        case 0x0C50u:
            vm->cpu.ip = 0x0C50u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C51u; break;
        case 0x0C51u:
            vm->cpu.ip = 0x0C51u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C52u; break;
        case 0x0C52u:
            vm->cpu.ip = 0x0C52u;
            st = pr_vm_call_far(vm, 0x0C57u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C57u:
            vm->cpu.ip = 0x0C57u;
            vm->cpu.di = (uint16_t)(0x0A88u);
            pc = 0x0C5Au; break;
        case 0x0C5Au:
            vm->cpu.ip = 0x0C5Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C5Bu; break;
        case 0x0C5Bu:
            vm->cpu.ip = 0x0C5Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C5Cu; break;
        case 0x0C5Cu:
            vm->cpu.ip = 0x0C5Cu;
            st = pr_vm_call_far(vm, 0x0C61u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C61u:
            vm->cpu.ip = 0x0C61u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0C64u; break;
        case 0x0C64u:
            vm->cpu.ip = 0x0C64u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C65u; break;
        case 0x0C65u:
            vm->cpu.ip = 0x0C65u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C66u; break;
        case 0x0C66u:
            vm->cpu.ip = 0x0C66u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0C69u; break;
        case 0x0C69u:
            vm->cpu.ip = 0x0C69u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C6Au; break;
        case 0x0C6Au:
            vm->cpu.ip = 0x0C6Au;
            st = pr_vm_call_far(vm, 0x0C6Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C6Fu:
            vm->cpu.ip = 0x0C6Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x0C72u; break;
        case 0x0C72u:
            vm->cpu.ip = 0x0C72u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C73u; break;
        case 0x0C73u:
            vm->cpu.ip = 0x0C73u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            vm->cpu.di = (uint16_t)(0x0A8Du);
            pc = 0x0C77u; break;
        case 0x0C77u:
            vm->cpu.ip = 0x0C77u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C78u; break;
        case 0x0C78u:
            vm->cpu.ip = 0x0C78u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C79u; break;
        case 0x0C79u:
            vm->cpu.ip = 0x0C79u;
            st = pr_vm_call_far(vm, 0x0C7Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C7Eu:
            vm->cpu.ip = 0x0C7Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0C81u; break;
        case 0x0C81u:
            vm->cpu.ip = 0x0C81u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C82u; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0C85u; break;
        case 0x0C85u:
            vm->cpu.ip = 0x0C85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C86u; break;
        case 0x0C86u:
            vm->cpu.ip = 0x0C86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0C88u; break;
        case 0x0C88u:
            vm->cpu.ip = 0x0C88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C89u; break;
        case 0x0C89u:
            vm->cpu.ip = 0x0C89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0C8Bu; break;
        case 0x0C8Bu:
            vm->cpu.ip = 0x0C8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C8Cu; break;
        case 0x0C8Cu:
            vm->cpu.ip = 0x0C8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C8Eu; break;
        case 0x0C8Eu:
            vm->cpu.ip = 0x0C8Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C8Fu; break;
        case 0x0C8Fu:
            vm->cpu.ip = 0x0C8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C91u; break;
        case 0x0C91u:
            vm->cpu.ip = 0x0C91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C92u; break;
        case 0x0C92u:
            vm->cpu.ip = 0x0C92u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x0C95u; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C96u; break;
        case 0x0C96u:
            vm->cpu.ip = 0x0C96u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C97u; break;
        case 0x0C97u:
            vm->cpu.ip = 0x0C97u;
            st = pr_vm_call_far(vm, 0x0C9Cu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C9Cu:
            vm->cpu.ip = 0x0C9Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C9Fu; break;
        case 0x0C9Fu:
            vm->cpu.ip = 0x0C9Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCEu), (uint16_t)(0xFFFFu));
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0CA7u; break;
        case 0x0CA7u:
            vm->cpu.ip = 0x0CA7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x0CA9u; break;
        case 0x0CA9u:
            vm->cpu.ip = 0x0CA9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CB6u : 0x0CABu; break;
        case 0x0CABu:
            vm->cpu.ip = 0x0CABu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CAEu; break;
        case 0x0CAEu:
            vm->cpu.ip = 0x0CAEu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CB0u; break;
        case 0x0CB0u:
            vm->cpu.ip = 0x0CB0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CB1u; break;
        case 0x0CB1u:
            vm->cpu.ip = 0x0CB1u;
            st = pr_vm_call_near(vm, 0x0CB4u, 0x0EF8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CB4u:
            vm->cpu.ip = 0x0CB4u;
            pc = 0x0CE9u; break;
        case 0x0CB6u:
            vm->cpu.ip = 0x0CB6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x0CB8u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CD3u : 0x0CBAu; break;
        case 0x0CBAu:
            vm->cpu.ip = 0x0CBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0CBCu; break;
        case 0x0CBCu:
            vm->cpu.ip = 0x0CBCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CBDu; break;
        case 0x0CBDu:
            vm->cpu.ip = 0x0CBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CC0u; break;
        case 0x0CC0u:
            vm->cpu.ip = 0x0CC0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CC4u; break;
        case 0x0CC4u:
            vm->cpu.ip = 0x0CC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CC5u; break;
        case 0x0CC5u:
            vm->cpu.ip = 0x0CC5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x0CC8u; break;
        case 0x0CC8u:
            vm->cpu.ip = 0x0CC8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CC9u; break;
        case 0x0CC9u:
            vm->cpu.ip = 0x0CC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CCAu; break;
        case 0x0CCAu:
            vm->cpu.ip = 0x0CCAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CCBu; break;
        case 0x0CCBu:
            vm->cpu.ip = 0x0CCBu;
            st = pr_vm_call_near(vm, 0x0CCEu, 0x299Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CCEu:
            vm->cpu.ip = 0x0CCEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CD1u; break;
        case 0x0CD1u:
            vm->cpu.ip = 0x0CD1u;
            pc = 0x0CE9u; break;
        case 0x0CD3u:
            vm->cpu.ip = 0x0CD3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x0CD5u; break;
        case 0x0CD5u:
            vm->cpu.ip = 0x0CD5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CDDu : 0x0CD7u; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CD8u; break;
        case 0x0CD8u:
            vm->cpu.ip = 0x0CD8u;
            st = pr_vm_call_near(vm, 0x0CDBu, 0x2156u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CDBu:
            vm->cpu.ip = 0x0CDBu;
            pc = 0x0CE9u; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x0CDFu; break;
        case 0x0CDFu:
            vm->cpu.ip = 0x0CDFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CE9u : 0x0CE1u; break;
        case 0x0CE1u:
            vm->cpu.ip = 0x0CE1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CE2u; break;
        case 0x0CE2u:
            vm->cpu.ip = 0x0CE2u;
            st = pr_vm_call_near(vm, 0x0CE5u, 0x24A7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            st = pr_vm_call_near(vm, 0x0CE9u, 0x050Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CE9u:
            vm->cpu.ip = 0x0CE9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CF0u; break;
        case 0x0CF0u:
            vm->cpu.ip = 0x0CF0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D06u : 0x0CF2u; break;
        case 0x0CF2u:
            vm->cpu.ip = 0x0CF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0CF5u; break;
        case 0x0CF5u:
            vm->cpu.ip = 0x0CF5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF6u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            vm->cpu.di = (uint16_t)(0x0A93u);
            pc = 0x0CF9u; break;
        case 0x0CF9u:
            vm->cpu.ip = 0x0CF9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CFAu; break;
        case 0x0CFAu:
            vm->cpu.ip = 0x0CFAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CFBu; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            st = pr_vm_call_far(vm, 0x0D00u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D06u : 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D03u; break;
        case 0x0D03u:
            vm->cpu.ip = 0x0D03u;
            st = pr_vm_call_near(vm, 0x0D06u, 0x004Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D06u:
            vm->cpu.ip = 0x0D06u;
            pc = 0x0AE3u; break;
        case 0x0D09u:
            vm->cpu.ip = 0x0D09u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D15u : 0x0D10u; break;
        case 0x0D10u:
            vm->cpu.ip = 0x0D10u;
            st = pr_vm_call_far(vm, 0x0D15u, 0x03E0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            st = pr_vm_call_far(vm, 0x0D1Au, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D1Au:
            vm->cpu.ip = 0x0D1Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0D1Cu; break;
        case 0x0D1Cu:
            vm->cpu.ip = 0x0D1Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0D1Du; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_0ab3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0077_0ab3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
