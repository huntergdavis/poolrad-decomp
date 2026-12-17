#include "poolrad/batch16a_vm.h"

/* OVL_0033_1E31: canonical_seg=0x0033 entry=0x1E31 reachable_end=0x1F8D (348 code B, 348 bound B) */
pr_vm_status pr_vm_body_ovl_0033_1e31(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1E31u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1E31u:
            vm->cpu.ip = 0x1E31u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1E32u; break;
        case 0x1E32u:
            vm->cpu.ip = 0x1E32u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1E34u; break;
        case 0x1E34u:
            vm->cpu.ip = 0x1E34u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0022u));
            pc = 0x1E37u; break;
        case 0x1E37u:
            vm->cpu.ip = 0x1E37u;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x1E3Au; break;
        case 0x1E3Au:
            vm->cpu.ip = 0x1E3Au;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1E3Bu; break;
        case 0x1E3Bu:
            vm->cpu.ip = 0x1E3Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E3Cu; break;
        case 0x1E3Cu:
            vm->cpu.ip = 0x1E3Cu;
            st = pr_vm_call_far(vm, 0x1E41u, 0x03D0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E41u:
            vm->cpu.ip = 0x1E41u;
            vm->cpu.di = (uint16_t)(0x6B01u);
            pc = 0x1E44u; break;
        case 0x1E44u:
            vm->cpu.ip = 0x1E44u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1E45u; break;
        case 0x1E45u:
            vm->cpu.ip = 0x1E45u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E46u; break;
        case 0x1E46u:
            vm->cpu.ip = 0x1E46u;
            st = pr_vm_call_far(vm, 0x1E4Bu, 0x0464u, 0x2595u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E4Bu:
            vm->cpu.ip = 0x1E4Bu;
            vm->cpu.di = (uint16_t)(0x6B06u);
            pc = 0x1E4Eu; break;
        case 0x1E4Eu:
            vm->cpu.ip = 0x1E4Eu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1E4Fu; break;
        case 0x1E4Fu:
            vm->cpu.ip = 0x1E4Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E50u; break;
        case 0x1E50u:
            vm->cpu.ip = 0x1E50u;
            st = pr_vm_call_far(vm, 0x1E55u, 0x0464u, 0x2595u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E55u:
            vm->cpu.ip = 0x1E55u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B00u), (uint8_t)(0xFFu));
            pc = 0x1E5Au; break;
        case 0x1E5Au:
            vm->cpu.ip = 0x1E5Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B05u), (uint8_t)(0xFFu));
            pc = 0x1E5Fu; break;
        case 0x1E5Fu:
            vm->cpu.ip = 0x1E5Fu;
            st = pr_vm_call_far(vm, 0x1E64u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E64u:
            vm->cpu.ip = 0x1E64u;
            st = pr_vm_call_far(vm, 0x1E69u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E69u:
            vm->cpu.ip = 0x1E69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E6Bu; break;
        case 0x1E6Bu:
            vm->cpu.ip = 0x1E6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E6Cu; break;
        case 0x1E6Cu:
            vm->cpu.ip = 0x1E6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x1E6Eu; break;
        case 0x1E6Eu:
            vm->cpu.ip = 0x1E6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E6Fu; break;
        case 0x1E6Fu:
            vm->cpu.ip = 0x1E6Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1E71u; break;
        case 0x1E71u:
            vm->cpu.ip = 0x1E71u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E72u; break;
        case 0x1E72u:
            vm->cpu.ip = 0x1E72u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDFu));
            pc = 0x1E75u; break;
        case 0x1E75u:
            vm->cpu.ip = 0x1E75u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E76u; break;
        case 0x1E76u:
            vm->cpu.ip = 0x1E76u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E77u; break;
        case 0x1E77u:
            vm->cpu.ip = 0x1E77u;
            vm->cpu.di = (uint16_t)(0x1E1Eu);
            pc = 0x1E7Au; break;
        case 0x1E7Au:
            vm->cpu.ip = 0x1E7Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E7Bu; break;
        case 0x1E7Bu:
            vm->cpu.ip = 0x1E7Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E7Cu; break;
        case 0x1E7Cu:
            vm->cpu.ip = 0x1E7Cu;
            st = pr_vm_call_far(vm, 0x1E81u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E81u:
            vm->cpu.ip = 0x1E81u;
            st = pr_vm_call_far(vm, 0x1E86u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E86u:
            vm->cpu.ip = 0x1E86u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6E30u), (uint8_t)(0x00u));
            pc = 0x1E8Bu; break;
        case 0x1E8Bu:
            vm->cpu.ip = 0x1E8Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DE3u), (uint8_t)(0x00u));
            pc = 0x1E90u; break;
        case 0x1E90u:
            vm->cpu.ip = 0x1E90u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6822u), (uint8_t)(0x00u));
            pc = 0x1E95u; break;
        case 0x1E95u:
            vm->cpu.ip = 0x1E95u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6715u), (uint8_t)(0x00u));
            pc = 0x1E9Au; break;
        case 0x1E9Au:
            vm->cpu.ip = 0x1E9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1E9Cu; break;
        case 0x1E9Cu:
            vm->cpu.ip = 0x1E9Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu), (uint16_t)(vm->cpu.ax));
            pc = 0x1E9Fu; break;
        case 0x1E9Fu:
            vm->cpu.ip = 0x1E9Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu), (uint16_t)(vm->cpu.ax));
            pc = 0x1EA2u; break;
        case 0x1EA2u:
            vm->cpu.ip = 0x1EA2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1EA4u; break;
        case 0x1EA4u:
            vm->cpu.ip = 0x1EA4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D9Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1EA7u; break;
        case 0x1EA7u:
            vm->cpu.ip = 0x1EA7u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D9Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x1EAAu; break;
        case 0x1EAAu:
            vm->cpu.ip = 0x1EAAu;
            vm->cpu.di = (uint16_t)(0x66DDu);
            pc = 0x1EADu; break;
        case 0x1EADu:
            vm->cpu.ip = 0x1EADu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1EAEu; break;
        case 0x1EAEu:
            vm->cpu.ip = 0x1EAEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EAFu; break;
        case 0x1EAFu:
            vm->cpu.ip = 0x1EAFu;
            vm->cpu.ax = (uint16_t)(0x0038u);
            pc = 0x1EB2u; break;
        case 0x1EB2u:
            vm->cpu.ip = 0x1EB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EB3u; break;
        case 0x1EB3u:
            vm->cpu.ip = 0x1EB3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1EB5u; break;
        case 0x1EB5u:
            vm->cpu.ip = 0x1EB5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EB6u; break;
        case 0x1EB6u:
            vm->cpu.ip = 0x1EB6u;
            st = pr_vm_call_far(vm, 0x1EBBu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EBBu:
            vm->cpu.ip = 0x1EBBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1EBFu; break;
        case 0x1EBFu:
            vm->cpu.ip = 0x1EBFu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1EC1u; break;
        case 0x1EC1u:
            vm->cpu.ip = 0x1EC1u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0666u), (uint16_t)(vm->cpu.ax));
            pc = 0x1EC6u; break;
        case 0x1EC6u:
            vm->cpu.ip = 0x1EC6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1ECAu; break;
        case 0x1ECAu:
            vm->cpu.ip = 0x1ECAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x058Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0064u); }
            pc = 0x1ED0u; break;
        case 0x1ED0u:
            vm->cpu.ip = 0x1ED0u;
            pc = pr_cc_be(&vm->cpu) ? 0x1EDDu : 0x1ED2u; break;
        case 0x1ED2u:
            vm->cpu.ip = 0x1ED2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1ED6u; break;
        case 0x1ED6u:
            vm->cpu.ip = 0x1ED6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x058Cu), (uint16_t)(0x0064u));
            pc = 0x1EDDu; break;
        case 0x1EDDu:
            vm->cpu.ip = 0x1EDDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EDEu; break;
        case 0x1EDEu:
            vm->cpu.ip = 0x1EDEu;
            st = pr_vm_call_near(vm, 0x1EE1u, 0x1244u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EE1u:
            vm->cpu.ip = 0x1EE1u;
            st = pr_vm_call_far(vm, 0x1EE6u, 0x0899u, 0x0122u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EE6u:
            vm->cpu.ip = 0x1EE6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EE7u; break;
        case 0x1EE7u:
            vm->cpu.ip = 0x1EE7u;
            st = pr_vm_call_near(vm, 0x1EEAu, 0x12E1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EEAu:
            vm->cpu.ip = 0x1EEAu;
            st = pr_vm_call_far(vm, 0x1EEFu, 0x0899u, 0x0122u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EEFu:
            vm->cpu.ip = 0x1EEFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EF0u; break;
        case 0x1EF0u:
            vm->cpu.ip = 0x1EF0u;
            st = pr_vm_call_near(vm, 0x1EF3u, 0x19F5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EF3u:
            vm->cpu.ip = 0x1EF3u;
            st = pr_vm_call_far(vm, 0x1EF8u, 0x0899u, 0x0122u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EF8u:
            vm->cpu.ip = 0x1EF8u;
            vm->cpu.ax = (uint16_t)(0x0018u);
            pc = 0x1EFBu; break;
        case 0x1EFBu:
            vm->cpu.ip = 0x1EFBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EFCu; break;
        case 0x1EFCu:
            vm->cpu.ip = 0x1EFCu;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x1EFFu; break;
        case 0x1EFFu:
            vm->cpu.ip = 0x1EFFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F00u; break;
        case 0x1F00u:
            vm->cpu.ip = 0x1F00u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1F02u; break;
        case 0x1F02u:
            vm->cpu.ip = 0x1F02u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F03u; break;
        case 0x1F03u:
            vm->cpu.ip = 0x1F03u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F05u; break;
        case 0x1F05u:
            vm->cpu.ip = 0x1F05u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F06u; break;
        case 0x1F06u:
            vm->cpu.ip = 0x1F06u;
            vm->cpu.di = (uint16_t)(0x6E36u);
            pc = 0x1F09u; break;
        case 0x1F09u:
            vm->cpu.ip = 0x1F09u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1F0Au; break;
        case 0x1F0Au:
            vm->cpu.ip = 0x1F0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F0Bu; break;
        case 0x1F0Bu:
            vm->cpu.ip = 0x1F0Bu;
            st = pr_vm_call_far(vm, 0x1F10u, 0x0464u, 0x248Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F10u:
            vm->cpu.ip = 0x1F10u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1F14u; break;
        case 0x1F14u:
            vm->cpu.ip = 0x1F14u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1F18u; break;
        case 0x1F18u:
            vm->cpu.ip = 0x1F18u;
            st = pr_vm_call_far(vm, 0x1F1Du, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F1Du:
            vm->cpu.ip = 0x1F1Du;
            pr_vm_cbw(vm);
            pc = 0x1F1Eu; break;
        case 0x1F1Eu:
            vm->cpu.ip = 0x1F1Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x1F21u; break;
        case 0x1F21u:
            vm->cpu.ip = 0x1F21u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1F25u; break;
        case 0x1F25u:
            vm->cpu.ip = 0x1F25u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F29u; break;
        case 0x1F29u:
            vm->cpu.ip = 0x1F29u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1F2Du; break;
        case 0x1F2Du:
            vm->cpu.ip = 0x1F2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1F31u; break;
        case 0x1F31u:
            vm->cpu.ip = 0x1F31u;
            st = pr_vm_call_far(vm, 0x1F36u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F36u:
            vm->cpu.ip = 0x1F36u;
            pr_vm_cbw(vm);
            pc = 0x1F37u; break;
        case 0x1F37u:
            vm->cpu.ip = 0x1F37u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x1F3Au; break;
        case 0x1F3Au:
            vm->cpu.ip = 0x1F3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1F3Eu; break;
        case 0x1F3Eu:
            vm->cpu.ip = 0x1F3Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F42u; break;
        case 0x1F42u:
            vm->cpu.ip = 0x1F42u;
            st = pr_vm_call_far(vm, 0x1F47u, 0x00BAu, 0x2B88u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F47u:
            vm->cpu.ip = 0x1F47u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1F4Au; break;
        case 0x1F4Au:
            vm->cpu.ip = 0x1F4Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1F4Eu; break;
        case 0x1F4Eu:
            vm->cpu.ip = 0x1F4Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F51u; break;
        case 0x1F51u:
            vm->cpu.ip = 0x1F51u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.dx));
            pc = 0x1F54u; break;
        case 0x1F54u:
            vm->cpu.ip = 0x1F54u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1F57u; break;
        case 0x1F57u:
            vm->cpu.ip = 0x1F57u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x1F5Au; break;
        case 0x1F5Au:
            vm->cpu.ip = 0x1F5Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1F7Fu : 0x1F5Cu; break;
        case 0x1F5Cu:
            vm->cpu.ip = 0x1F5Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1F5Eu; break;
        case 0x1F5Eu:
            vm->cpu.ip = 0x1F5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F5Fu; break;
        case 0x1F5Fu:
            vm->cpu.ip = 0x1F5Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1F62u; break;
        case 0x1F62u:
            vm->cpu.ip = 0x1F62u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1F65u; break;
        case 0x1F65u:
            vm->cpu.ip = 0x1F65u;
            st = pr_vm_call_far(vm, 0x1F6Au, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F6Au:
            vm->cpu.ip = 0x1F6Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1F6Du; break;
        case 0x1F6Du:
            vm->cpu.ip = 0x1F6Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1F72u; break;
        case 0x1F72u:
            vm->cpu.ip = 0x1F72u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1F77u; break;
        case 0x1F77u:
            vm->cpu.ip = 0x1F77u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F7Au; break;
        case 0x1F7Au:
            vm->cpu.ip = 0x1F7Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.dx));
            pc = 0x1F7Du; break;
        case 0x1F7Du:
            vm->cpu.ip = 0x1F7Du;
            pc = 0x1F54u; break;
        case 0x1F7Fu:
            vm->cpu.ip = 0x1F7Fu;
            st = pr_vm_call_far(vm, 0x1F84u, 0x0068u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F84u:
            vm->cpu.ip = 0x1F84u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x05u));
            pc = 0x1F89u; break;
        case 0x1F89u:
            vm->cpu.ip = 0x1F89u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1F8Bu; break;
        case 0x1F8Bu:
            vm->cpu.ip = 0x1F8Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1F8Cu; break;
        case 0x1F8Cu:
            vm->cpu.ip = 0x1F8Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0033_1e31(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0033u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0033_1e31(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
