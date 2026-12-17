#include "poolrad/batch16a_vm.h"

/* OVL_0031_03E4: canonical_seg=0x0031 entry=0x03E4 reachable_end=0x0545 (353 code B, 353 bound B) */
pr_vm_status pr_vm_body_ovl_0031_03e4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x03E4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x03E5u; break;
        case 0x03E5u:
            vm->cpu.ip = 0x03E5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x03E7u; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x03EAu; break;
        case 0x03EAu:
            vm->cpu.ip = 0x03EAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x03EEu; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x03F6u; break;
        case 0x03F6u:
            vm->cpu.ip = 0x03F6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x07u));
            pc = 0x03FAu; break;
        case 0x03FAu:
            vm->cpu.ip = 0x03FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x03FCu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x03FFu; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            st = pr_vm_call_far(vm, 0x0405u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0408u; break;
        case 0x0408u:
            vm->cpu.ip = 0x0408u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            pc = pr_cc_ne(&vm->cpu) ? 0x041Au : 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            pc = 0x0520u; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0420u; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            st = pr_vm_call_far(vm, 0x0425u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            pr_vm_cbw(vm);
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0428u; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6814u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x042Du; break;
        case 0x042Du:
            vm->cpu.ip = 0x042Du;
            pc = pr_cc_a(&vm->cpu) ? 0x0432u : 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pc = 0x0520u; break;
        case 0x0432u:
            vm->cpu.ip = 0x0432u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x043Cu; break;
        case 0x043Cu:
            vm->cpu.ip = 0x043Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0441u : 0x043Eu; break;
        case 0x043Eu:
            vm->cpu.ip = 0x043Eu;
            pc = 0x0520u; break;
        case 0x0441u:
            vm->cpu.ip = 0x0441u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x0451u : 0x044Eu; break;
        case 0x044Eu:
            vm->cpu.ip = 0x044Eu;
            pc = 0x0520u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0454u; break;
        case 0x0454u:
            vm->cpu.ip = 0x0454u;
            pc = 0x0459u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0459u; break;
        case 0x0459u:
            vm->cpu.ip = 0x0459u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x045Cu; break;
        case 0x045Cu:
            vm->cpu.ip = 0x045Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0461u; break;
        case 0x0461u:
            vm->cpu.ip = 0x0461u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0466u; break;
        case 0x0466u:
            vm->cpu.ip = 0x0466u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x0472u; break;
        case 0x0472u:
            vm->cpu.ip = 0x0472u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0477u : 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            pc = 0x0512u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x047Au; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0482u : 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            pc = 0x0512u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du))));
            pc = 0x0489u; break;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0493u; break;
        case 0x0493u:
            vm->cpu.ip = 0x0493u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0495u; break;
        case 0x0495u:
            vm->cpu.ip = 0x0495u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0497u; break;
        case 0x0497u:
            vm->cpu.ip = 0x0497u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x049Bu; break;
        case 0x049Bu:
            vm->cpu.ip = 0x049Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5582u))));
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            st = pr_vm_call_far(vm, 0x04ADu, 0x0096u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x04AFu; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x04FEu : 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x04B4u; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pc = pr_cc_ae(&vm->cpu) ? 0x04FEu : 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x04BEu; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04C3u; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            pc = pr_cc_e(&vm->cpu) ? 0x04FEu : 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04C9u; break;
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            pc = pr_cc_be(&vm->cpu) ? 0x04FEu : 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x38u); }
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pc = pr_cc_be(&vm->cpu) ? 0x04DCu : 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0017u));
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04E2u; break;
        case 0x04E2u:
            vm->cpu.ip = 0x04E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x04E5u; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04EAu; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04EBu; break;
        case 0x04EBu:
            vm->cpu.ip = 0x04EBu;
            st = pr_vm_call_near(vm, 0x04EEu, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            pc = pr_cc_e(&vm->cpu) ? 0x04FEu : 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x04F5u; break;
        case 0x04F5u:
            vm->cpu.ip = 0x04F5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0501u; break;
        case 0x0501u:
            vm->cpu.ip = 0x0501u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0505u; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0509u; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x050Cu; break;
        case 0x050Cu:
            vm->cpu.ip = 0x050Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x050Fu; break;
        case 0x050Fu:
            vm->cpu.ip = 0x050Fu;
            pc = 0x046Cu; break;
        case 0x0512u:
            vm->cpu.ip = 0x0512u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0518u; break;
        case 0x0518u:
            vm->cpu.ip = 0x0518u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x051Bu; break;
        case 0x051Bu:
            vm->cpu.ip = 0x051Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0520u : 0x051Du; break;
        case 0x051Du:
            vm->cpu.ip = 0x051Du;
            pc = 0x0456u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x0523u; break;
        case 0x0523u:
            vm->cpu.ip = 0x0523u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            pc = pr_cc_e(&vm->cpu) ? 0x053Cu : 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x052Bu; break;
        case 0x052Bu:
            vm->cpu.ip = 0x052Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x052Eu; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0532u; break;
        case 0x0532u:
            vm->cpu.ip = 0x0532u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            st = pr_vm_call_far(vm, 0x0538u, 0x0085u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x053Cu; break;
        case 0x053Cu:
            vm->cpu.ip = 0x053Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0542u; break;
        case 0x0542u:
            vm->cpu.ip = 0x0542u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_03e4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_03e4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
