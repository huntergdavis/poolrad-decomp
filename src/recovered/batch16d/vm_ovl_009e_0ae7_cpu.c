#include "poolrad/batch16d_vm.h"

/* OVL_009E_0AE7: canonical_seg=0x009E entry=0x0AE7 reachable_end=0x0C4F (360 code B, 360 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0ae7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0AE7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0AE8u; break;
        case 0x0AE8u:
            vm->cpu.ip = 0x0AE8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0024u));
            pc = 0x0AEDu; break;
        case 0x0AEDu:
            vm->cpu.ip = 0x0AEDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AF0u; break;
        case 0x0AF0u:
            vm->cpu.ip = 0x0AF0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0AF6u; break;
        case 0x0AF6u:
            vm->cpu.ip = 0x0AF6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AFBu : 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pc = 0x0C49u; break;
        case 0x0AFBu:
            vm->cpu.ip = 0x0AFBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0B03u; break;
        case 0x0B03u:
            vm->cpu.ip = 0x0B03u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B04u; break;
        case 0x0B04u:
            vm->cpu.ip = 0x0B04u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0B07u; break;
        case 0x0B07u:
            vm->cpu.ip = 0x0B07u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B08u; break;
        case 0x0B08u:
            vm->cpu.ip = 0x0B08u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B09u; break;
        case 0x0B09u:
            vm->cpu.ip = 0x0B09u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B0Du; break;
        case 0x0B0Du:
            vm->cpu.ip = 0x0B0Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            st = pr_vm_call_far(vm, 0x0B13u, 0x03E0u, 0x0070u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B13u:
            vm->cpu.ip = 0x0B13u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Eu); }
            pc = 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B1Cu : 0x0B19u; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            pc = 0x0C49u; break;
        case 0x0B1Cu:
            vm->cpu.ip = 0x0B1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B1Fu; break;
        case 0x0B1Fu:
            vm->cpu.ip = 0x0B1Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B22u; break;
        case 0x0B22u:
            vm->cpu.ip = 0x0B22u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x0B24u; break;
        case 0x0B24u:
            vm->cpu.ip = 0x0B24u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B25u; break;
        case 0x0B25u:
            vm->cpu.ip = 0x0B25u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x0B28u; break;
        case 0x0B28u:
            vm->cpu.ip = 0x0B28u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B29u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B2Au; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            st = pr_vm_call_far(vm, 0x0B2Fu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B2Fu:
            vm->cpu.ip = 0x0B2Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B31u; break;
        case 0x0B31u:
            vm->cpu.ip = 0x0B31u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B36u : 0x0B33u; break;
        case 0x0B33u:
            vm->cpu.ip = 0x0B33u;
            pc = 0x0C49u; break;
        case 0x0B36u:
            vm->cpu.ip = 0x0B36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B3Cu; break;
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x0B3Eu; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B3Fu; break;
        case 0x0B3Fu:
            vm->cpu.ip = 0x0B3Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x0B42u; break;
        case 0x0B42u:
            vm->cpu.ip = 0x0B42u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B43u; break;
        case 0x0B43u:
            vm->cpu.ip = 0x0B43u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B44u; break;
        case 0x0B44u:
            vm->cpu.ip = 0x0B44u;
            st = pr_vm_call_far(vm, 0x0B49u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B49u:
            vm->cpu.ip = 0x0B49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B4Bu; break;
        case 0x0B4Bu:
            vm->cpu.ip = 0x0B4Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0B50u : 0x0B4Du; break;
        case 0x0B4Du:
            vm->cpu.ip = 0x0B4Du;
            pc = 0x0C49u; break;
        case 0x0B50u:
            vm->cpu.ip = 0x0B50u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B53u; break;
        case 0x0B53u:
            vm->cpu.ip = 0x0B53u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B56u; break;
        case 0x0B56u:
            vm->cpu.ip = 0x0B56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x20u));
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B59u; break;
        case 0x0B59u:
            vm->cpu.ip = 0x0B59u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x0B5Cu; break;
        case 0x0B5Cu:
            vm->cpu.ip = 0x0B5Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B5Du; break;
        case 0x0B5Du:
            vm->cpu.ip = 0x0B5Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B5Eu; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            st = pr_vm_call_far(vm, 0x0B63u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B63u:
            vm->cpu.ip = 0x0B63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B65u; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B6Au : 0x0B67u; break;
        case 0x0B67u:
            vm->cpu.ip = 0x0B67u;
            pc = 0x0C49u; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B6Du; break;
        case 0x0B6Du:
            vm->cpu.ip = 0x0B6Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B70u; break;
        case 0x0B70u:
            vm->cpu.ip = 0x0B70u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Fu));
            pc = 0x0B72u; break;
        case 0x0B72u:
            vm->cpu.ip = 0x0B72u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x0B76u; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B77u; break;
        case 0x0B77u:
            vm->cpu.ip = 0x0B77u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B78u; break;
        case 0x0B78u:
            vm->cpu.ip = 0x0B78u;
            st = pr_vm_call_far(vm, 0x0B7Du, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B7Fu; break;
        case 0x0B7Fu:
            vm->cpu.ip = 0x0B7Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0B84u : 0x0B81u; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            pc = 0x0C49u; break;
        case 0x0B84u:
            vm->cpu.ip = 0x0B84u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B87u; break;
        case 0x0B87u:
            vm->cpu.ip = 0x0B87u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Du));
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B8Du; break;
        case 0x0B8Du:
            vm->cpu.ip = 0x0B8Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x0B90u; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B91u; break;
        case 0x0B91u:
            vm->cpu.ip = 0x0B91u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B92u; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            st = pr_vm_call_far(vm, 0x0B97u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B97u:
            vm->cpu.ip = 0x0B97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B99u; break;
        case 0x0B99u:
            vm->cpu.ip = 0x0B99u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B9Eu : 0x0B9Bu; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            pc = 0x0C49u; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0BA1u; break;
        case 0x0BA1u:
            vm->cpu.ip = 0x0BA1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BA6u; break;
        case 0x0BA6u:
            vm->cpu.ip = 0x0BA6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BA7u; break;
        case 0x0BA7u:
            vm->cpu.ip = 0x0BA7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BA9u; break;
        case 0x0BA9u:
            vm->cpu.ip = 0x0BA9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BAAu; break;
        case 0x0BAAu:
            vm->cpu.ip = 0x0BAAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            st = pr_vm_call_near(vm, 0x0BAEu, 0x0D63u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BB1u; break;
        case 0x0BB1u:
            vm->cpu.ip = 0x0BB1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BB5u; break;
        case 0x0BB5u:
            vm->cpu.ip = 0x0BB5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BFCu : 0x0BB7u; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0BBAu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BBDu; break;
        case 0x0BBDu:
            vm->cpu.ip = 0x0BBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x0BBFu; break;
        case 0x0BBFu:
            vm->cpu.ip = 0x0BBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0BC3u; break;
        case 0x0BC3u:
            vm->cpu.ip = 0x0BC3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC4u; break;
        case 0x0BC4u:
            vm->cpu.ip = 0x0BC4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0BC6u; break;
        case 0x0BC6u:
            vm->cpu.ip = 0x0BC6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC7u; break;
        case 0x0BC7u:
            vm->cpu.ip = 0x0BC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BC9u; break;
        case 0x0BC9u:
            vm->cpu.ip = 0x0BC9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BCCu; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BCDu; break;
        case 0x0BCDu:
            vm->cpu.ip = 0x0BCDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0BD0u; break;
        case 0x0BD0u:
            vm->cpu.ip = 0x0BD0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BD1u; break;
        case 0x0BD1u:
            vm->cpu.ip = 0x0BD1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x0BD4u; break;
        case 0x0BD4u:
            vm->cpu.ip = 0x0BD4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BD5u; break;
        case 0x0BD5u:
            vm->cpu.ip = 0x0BD5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            vm->cpu.di = (uint16_t)(0x0ABBu);
            pc = 0x0BD9u; break;
        case 0x0BD9u:
            vm->cpu.ip = 0x0BD9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BDAu; break;
        case 0x0BDAu:
            vm->cpu.ip = 0x0BDAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            st = pr_vm_call_far(vm, 0x0BE0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BE1u; break;
        case 0x0BE1u:
            vm->cpu.ip = 0x0BE1u;
            st = pr_vm_call_near(vm, 0x0BE4u, 0x1656u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BE4u:
            vm->cpu.ip = 0x0BE4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x0BE6u; break;
        case 0x0BE6u:
            vm->cpu.ip = 0x0BE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BE7u; break;
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BEDu; break;
        case 0x0BEDu:
            vm->cpu.ip = 0x0BEDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0BF0u; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0BF3u; break;
        case 0x0BF3u:
            vm->cpu.ip = 0x0BF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BF5u; break;
        case 0x0BF5u:
            vm->cpu.ip = 0x0BF5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BF7u; break;
        case 0x0BF7u:
            vm->cpu.ip = 0x0BF7u;
            st = pr_vm_call_near(vm, 0x0BFAu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BFAu:
            vm->cpu.ip = 0x0BFAu;
            pc = 0x0C49u; break;
        case 0x0BFCu:
            vm->cpu.ip = 0x0BFCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C02u; break;
        case 0x0C02u:
            vm->cpu.ip = 0x0C02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x0C04u; break;
        case 0x0C04u:
            vm->cpu.ip = 0x0C04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C05u; break;
        case 0x0C05u:
            vm->cpu.ip = 0x0C05u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C07u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C08u; break;
        case 0x0C08u:
            vm->cpu.ip = 0x0C08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0C0Au; break;
        case 0x0C0Au:
            vm->cpu.ip = 0x0C0Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C0Bu; break;
        case 0x0C0Bu:
            vm->cpu.ip = 0x0C0Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C0Cu; break;
        case 0x0C0Cu:
            vm->cpu.ip = 0x0C0Cu;
            st = pr_vm_call_near(vm, 0x0C0Fu, 0x0DE3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C11u; break;
        case 0x0C11u:
            vm->cpu.ip = 0x0C11u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0C12u; break;
        case 0x0C12u:
            vm->cpu.ip = 0x0C12u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C13u; break;
        case 0x0C13u:
            vm->cpu.ip = 0x0C13u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0C15u; break;
        case 0x0C15u:
            vm->cpu.ip = 0x0C15u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C16u; break;
        case 0x0C16u:
            vm->cpu.ip = 0x0C16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C18u; break;
        case 0x0C18u:
            vm->cpu.ip = 0x0C18u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C19u; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C1Cu; break;
        case 0x0C1Cu:
            vm->cpu.ip = 0x0C1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0C1Fu; break;
        case 0x0C1Fu:
            vm->cpu.ip = 0x0C1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C20u; break;
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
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
            vm->cpu.di = (uint16_t)(0x0ACBu);
            pc = 0x0C28u; break;
        case 0x0C28u:
            vm->cpu.ip = 0x0C28u;
            pr_vm_push16(vm, vm->cpu.cs);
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
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C30u; break;
        case 0x0C30u:
            vm->cpu.ip = 0x0C30u;
            st = pr_vm_call_near(vm, 0x0C33u, 0x1656u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x0C35u; break;
        case 0x0C35u:
            vm->cpu.ip = 0x0C35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C36u; break;
        case 0x0C36u:
            vm->cpu.ip = 0x0C36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C39u; break;
        case 0x0C39u:
            vm->cpu.ip = 0x0C39u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C3Cu; break;
        case 0x0C3Cu:
            vm->cpu.ip = 0x0C3Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0C3Fu; break;
        case 0x0C3Fu:
            vm->cpu.ip = 0x0C3Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0C42u; break;
        case 0x0C42u:
            vm->cpu.ip = 0x0C42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C44u; break;
        case 0x0C44u:
            vm->cpu.ip = 0x0C44u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C45u; break;
        case 0x0C45u:
            vm->cpu.ip = 0x0C45u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C46u; break;
        case 0x0C46u:
            vm->cpu.ip = 0x0C46u;
            st = pr_vm_call_near(vm, 0x0C49u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C49u:
            vm->cpu.ip = 0x0C49u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0C4Bu; break;
        case 0x0C4Bu:
            vm->cpu.ip = 0x0C4Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0C4Cu; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0ae7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_0ae7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
