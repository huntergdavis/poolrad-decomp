#include "poolrad/batch16c_vm.h"

/* OVL_006C_209F: canonical_seg=0x006C entry=0x209F reachable_end=0x28EE (2127 code B, 2319 bound B) */
pr_vm_status pr_vm_body_ovl_006c_209f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x209Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x209Fu:
            vm->cpu.ip = 0x209Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x20A0u; break;
        case 0x20A0u:
            vm->cpu.ip = 0x20A0u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x20A2u; break;
        case 0x20A2u:
            vm->cpu.ip = 0x20A2u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0114u));
            pc = 0x20A6u; break;
        case 0x20A6u:
            vm->cpu.ip = 0x20A6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x20AAu; break;
        case 0x20AAu:
            vm->cpu.ip = 0x20AAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00AEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x20B0u; break;
        case 0x20B0u:
            vm->cpu.ip = 0x20B0u;
            pc = pr_cc_g(&vm->cpu) ? 0x20BCu : 0x20B2u; break;
        case 0x20B2u:
            vm->cpu.ip = 0x20B2u;
            pc = pr_cc_l(&vm->cpu) ? 0x20E2u : 0x20B4u; break;
        case 0x20B4u:
            vm->cpu.ip = 0x20B4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00ACu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x20BAu; break;
        case 0x20BAu:
            vm->cpu.ip = 0x20BAu;
            pc = pr_cc_be(&vm->cpu) ? 0x20E2u : 0x20BCu; break;
        case 0x20BCu:
            vm->cpu.ip = 0x20BCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x20C0u; break;
        case 0x20C0u:
            vm->cpu.ip = 0x20C0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20C1u; break;
        case 0x20C1u:
            vm->cpu.ip = 0x20C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20C2u; break;
        case 0x20C2u:
            vm->cpu.ip = 0x20C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x20C6u; break;
        case 0x20C6u:
            vm->cpu.ip = 0x20C6u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x20C7u; break;
        case 0x20C7u:
            vm->cpu.ip = 0x20C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20C8u; break;
        case 0x20C8u:
            vm->cpu.ip = 0x20C8u;
            st = pr_vm_call_far(vm, 0x20CDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20CDu:
            vm->cpu.ip = 0x20CDu;
            vm->cpu.di = (uint16_t)(0x206Eu);
            pc = 0x20D0u; break;
        case 0x20D0u:
            vm->cpu.ip = 0x20D0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x20D1u; break;
        case 0x20D1u:
            vm->cpu.ip = 0x20D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20D2u; break;
        case 0x20D2u:
            vm->cpu.ip = 0x20D2u;
            st = pr_vm_call_far(vm, 0x20D7u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20D7u:
            vm->cpu.ip = 0x20D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x20D9u; break;
        case 0x20D9u:
            vm->cpu.ip = 0x20D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20DAu; break;
        case 0x20DAu:
            vm->cpu.ip = 0x20DAu;
            st = pr_vm_call_far(vm, 0x20DFu, 0x0709u, 0x0D68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20DFu:
            vm->cpu.ip = 0x20DFu;
            pc = 0x28EAu; break;
        case 0x20E2u:
            vm->cpu.ip = 0x20E2u;
            st = pr_vm_call_far(vm, 0x20E7u, 0x0085u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20E7u:
            vm->cpu.ip = 0x20E7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x20EBu; break;
        case 0x20EBu:
            vm->cpu.ip = 0x20EBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0010u));
            pc = 0x20EFu; break;
        case 0x20EFu:
            vm->cpu.ip = 0x20EFu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x20F0u; break;
        case 0x20F0u:
            vm->cpu.ip = 0x20F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20F1u; break;
        case 0x20F1u:
            vm->cpu.ip = 0x20F1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x20F4u; break;
        case 0x20F4u:
            vm->cpu.ip = 0x20F4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20F5u; break;
        case 0x20F5u:
            vm->cpu.ip = 0x20F5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20F6u; break;
        case 0x20F6u:
            vm->cpu.ip = 0x20F6u;
            vm->cpu.ax = (uint16_t)(0x0006u);
            pc = 0x20F9u; break;
        case 0x20F9u:
            vm->cpu.ip = 0x20F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20FAu; break;
        case 0x20FAu:
            vm->cpu.ip = 0x20FAu;
            st = pr_vm_call_far(vm, 0x20FFu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20FFu:
            vm->cpu.ip = 0x20FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2103u; break;
        case 0x2103u:
            vm->cpu.ip = 0x2103u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u))));
            pc = 0x2107u; break;
        case 0x2107u:
            vm->cpu.ip = 0x2107u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x210Au; break;
        case 0x210Au:
            vm->cpu.ip = 0x210Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x210Eu; break;
        case 0x210Eu:
            vm->cpu.ip = 0x210Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x2112u; break;
        case 0x2112u:
            vm->cpu.ip = 0x2112u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2115u; break;
        case 0x2115u:
            vm->cpu.ip = 0x2115u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x06u));
            pc = 0x2119u; break;
        case 0x2119u:
            vm->cpu.ip = 0x2119u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x211Bu; break;
        case 0x211Bu:
            vm->cpu.ip = 0x211Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x211Cu; break;
        case 0x211Cu:
            vm->cpu.ip = 0x211Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x211Du; break;
        case 0x211Du:
            vm->cpu.ip = 0x211Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x211Eu; break;
        case 0x211Eu:
            vm->cpu.ip = 0x211Eu;
            st = pr_vm_call_near(vm, 0x2121u, 0x2033u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2121u:
            vm->cpu.ip = 0x2121u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x2125u; break;
        case 0x2125u:
            vm->cpu.ip = 0x2125u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2127u; break;
        case 0x2127u:
            vm->cpu.ip = 0x2127u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2128u; break;
        case 0x2128u:
            vm->cpu.ip = 0x2128u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2129u; break;
        case 0x2129u:
            vm->cpu.ip = 0x2129u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x212Au; break;
        case 0x212Au:
            vm->cpu.ip = 0x212Au;
            st = pr_vm_call_near(vm, 0x212Du, 0x2033u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x212Du:
            vm->cpu.ip = 0x212Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2131u; break;
        case 0x2131u:
            vm->cpu.ip = 0x2131u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.di));
            pc = 0x2134u; break;
        case 0x2134u:
            vm->cpu.ip = 0x2134u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.es));
            pc = 0x2137u; break;
        case 0x2137u:
            vm->cpu.ip = 0x2137u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x213Au; break;
        case 0x213Au:
            vm->cpu.ip = 0x213Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x213Bu; break;
        case 0x213Bu:
            vm->cpu.ip = 0x213Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x213Cu; break;
        case 0x213Cu:
            vm->cpu.ip = 0x213Cu;
            vm->cpu.di = (uint16_t)(0x2082u);
            pc = 0x213Fu; break;
        case 0x213Fu:
            vm->cpu.ip = 0x213Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2140u; break;
        case 0x2140u:
            vm->cpu.ip = 0x2140u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2141u; break;
        case 0x2141u:
            vm->cpu.ip = 0x2141u;
            st = pr_vm_call_far(vm, 0x2146u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2146u:
            vm->cpu.ip = 0x2146u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCBu));
            pc = 0x2149u; break;
        case 0x2149u:
            vm->cpu.ip = 0x2149u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x214Au; break;
        case 0x214Au:
            vm->cpu.ip = 0x214Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x214Bu; break;
        case 0x214Bu:
            vm->cpu.ip = 0x214Bu;
            vm->cpu.di = (uint16_t)(0x2095u);
            pc = 0x214Eu; break;
        case 0x214Eu:
            vm->cpu.ip = 0x214Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x214Fu; break;
        case 0x214Fu:
            vm->cpu.ip = 0x214Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2150u; break;
        case 0x2150u:
            vm->cpu.ip = 0x2150u;
            st = pr_vm_call_far(vm, 0x2155u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2155u:
            vm->cpu.ip = 0x2155u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x2157u; break;
        case 0x2157u:
            vm->cpu.ip = 0x2157u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2158u; break;
        case 0x2158u:
            vm->cpu.ip = 0x2158u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x215Au; break;
        case 0x215Au:
            vm->cpu.ip = 0x215Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x215Bu; break;
        case 0x215Bu:
            vm->cpu.ip = 0x215Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x215Du; break;
        case 0x215Du:
            vm->cpu.ip = 0x215Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x215Eu; break;
        case 0x215Eu:
            vm->cpu.ip = 0x215Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2160u; break;
        case 0x2160u:
            vm->cpu.ip = 0x2160u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2161u; break;
        case 0x2161u:
            vm->cpu.ip = 0x2161u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2163u; break;
        case 0x2163u:
            vm->cpu.ip = 0x2163u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2164u; break;
        case 0x2164u:
            vm->cpu.ip = 0x2164u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x2167u; break;
        case 0x2167u:
            vm->cpu.ip = 0x2167u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2168u; break;
        case 0x2168u:
            vm->cpu.ip = 0x2168u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2169u; break;
        case 0x2169u:
            vm->cpu.ip = 0x2169u;
            st = pr_vm_call_far(vm, 0x216Eu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x216Eu:
            vm->cpu.ip = 0x216Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2171u; break;
        case 0x2171u:
            vm->cpu.ip = 0x2171u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2173u; break;
        case 0x2173u:
            vm->cpu.ip = 0x2173u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2174u; break;
        case 0x2174u:
            vm->cpu.ip = 0x2174u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2175u; break;
        case 0x2175u:
            vm->cpu.ip = 0x2175u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2176u; break;
        case 0x2176u:
            vm->cpu.ip = 0x2176u;
            st = pr_vm_call_near(vm, 0x2179u, 0x2033u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2179u:
            vm->cpu.ip = 0x2179u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x217Du; break;
        case 0x217Du:
            vm->cpu.ip = 0x217Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x2182u : 0x217Fu; break;
        case 0x217Fu:
            vm->cpu.ip = 0x217Fu;
            pc = 0x284Eu; break;
        case 0x2182u:
            vm->cpu.ip = 0x2182u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x2185u; break;
        case 0x2185u:
            vm->cpu.ip = 0x2185u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x2187u; break;
        case 0x2187u:
            vm->cpu.ip = 0x2187u;
            pc = pr_cc_e(&vm->cpu) ? 0x218Du : 0x2189u; break;
        case 0x2189u:
            vm->cpu.ip = 0x2189u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x218Bu; break;
        case 0x218Bu:
            vm->cpu.ip = 0x218Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x219Du : 0x218Du; break;
        case 0x218Du:
            vm->cpu.ip = 0x218Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2190u; break;
        case 0x2190u:
            vm->cpu.ip = 0x2190u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x2194u; break;
        case 0x2194u:
            vm->cpu.ip = 0x2194u;
            pc = pr_cc_be(&vm->cpu) ? 0x219Au : 0x2196u; break;
        case 0x2196u:
            vm->cpu.ip = 0x2196u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x219Au; break;
        case 0x219Au:
            vm->cpu.ip = 0x219Au;
            pc = 0x284Cu; break;
        case 0x219Du:
            vm->cpu.ip = 0x219Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x219Fu; break;
        case 0x219Fu:
            vm->cpu.ip = 0x219Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x21B1u : 0x21A1u; break;
        case 0x21A1u:
            vm->cpu.ip = 0x21A1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21A4u; break;
        case 0x21A4u:
            vm->cpu.ip = 0x21A4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x21A8u; break;
        case 0x21A8u:
            vm->cpu.ip = 0x21A8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21AEu : 0x21AAu; break;
        case 0x21AAu:
            vm->cpu.ip = 0x21AAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x06u));
            pc = 0x21AEu; break;
        case 0x21AEu:
            vm->cpu.ip = 0x21AEu;
            pc = 0x284Cu; break;
        case 0x21B1u:
            vm->cpu.ip = 0x21B1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x21B3u; break;
        case 0x21B3u:
            vm->cpu.ip = 0x21B3u;
            pc = pr_cc_e(&vm->cpu) ? 0x21B8u : 0x21B5u; break;
        case 0x21B5u:
            vm->cpu.ip = 0x21B5u;
            pc = 0x2562u; break;
        case 0x21B8u:
            vm->cpu.ip = 0x21B8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x21BCu; break;
        case 0x21BCu:
            vm->cpu.ip = 0x21BCu;
            pc = pr_cc_b(&vm->cpu) ? 0x21C1u : 0x21BEu; break;
        case 0x21BEu:
            vm->cpu.ip = 0x21BEu;
            pc = 0x2521u; break;
        case 0x21C1u:
            vm->cpu.ip = 0x21C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x21C4u; break;
        case 0x21C4u:
            vm->cpu.ip = 0x21C4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x21C7u; break;
        case 0x21C7u:
            vm->cpu.ip = 0x21C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x21CAu; break;
        case 0x21CAu:
            vm->cpu.ip = 0x21CAu;
            pr_vm_cbw(vm);
            pc = 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x21D0u; break;
        case 0x21D0u:
            vm->cpu.ip = 0x21D0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21D4u; break;
        case 0x21D4u:
            vm->cpu.ip = 0x21D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x21D7u; break;
        case 0x21D7u:
            vm->cpu.ip = 0x21D7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x21D9u; break;
        case 0x21D9u:
            vm->cpu.ip = 0x21D9u;
            pc = pr_cc_e(&vm->cpu) ? 0x21DEu : 0x21DBu; break;
        case 0x21DBu:
            vm->cpu.ip = 0x21DBu;
            pc = 0x2285u; break;
        case 0x21DEu:
            vm->cpu.ip = 0x21DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x21E1u; break;
        case 0x21E1u:
            vm->cpu.ip = 0x21E1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0016u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x21E6u; break;
        case 0x21E6u:
            vm->cpu.ip = 0x21E6u;
            pc = pr_cc_be(&vm->cpu) ? 0x21FFu : 0x21E8u; break;
        case 0x21E8u:
            vm->cpu.ip = 0x21E8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x21EBu; break;
        case 0x21EBu:
            vm->cpu.ip = 0x21EBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0016u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21EFu; break;
        case 0x21EFu:
            vm->cpu.ip = 0x21EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x21F2u; break;
        case 0x21F2u:
            vm->cpu.ip = 0x21F2u;
            pr_vm_cbw(vm);
            pc = 0x21F3u; break;
        case 0x21F3u:
            vm->cpu.ip = 0x21F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x21F6u; break;
        case 0x21F6u:
            vm->cpu.ip = 0x21F6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x21F8u; break;
        case 0x21F8u:
            vm->cpu.ip = 0x21F8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21FCu; break;
        case 0x21FCu:
            vm->cpu.ip = 0x21FCu;
            pc = 0x2282u; break;
        case 0x21FFu:
            vm->cpu.ip = 0x21FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2202u; break;
        case 0x2202u:
            vm->cpu.ip = 0x2202u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x2207u; break;
        case 0x2207u:
            vm->cpu.ip = 0x2207u;
            pr_vm_cbw(vm);
            pc = 0x2208u; break;
        case 0x2208u:
            vm->cpu.ip = 0x2208u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x220Au; break;
        case 0x220Au:
            vm->cpu.ip = 0x220Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x220Du; break;
        case 0x220Du:
            vm->cpu.ip = 0x220Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2211u; break;
        case 0x2211u:
            vm->cpu.ip = 0x2211u;
            pr_vm_cbw(vm);
            pc = 0x2212u; break;
        case 0x2212u:
            vm->cpu.ip = 0x2212u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2214u; break;
        case 0x2214u:
            vm->cpu.ip = 0x2214u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2216u; break;
        case 0x2216u:
            vm->cpu.ip = 0x2216u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2218u; break;
        case 0x2218u:
            vm->cpu.ip = 0x2218u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x221Au; break;
        case 0x221Au:
            vm->cpu.ip = 0x221Au;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA3u))));
            pc = 0x221Eu; break;
        case 0x221Eu:
            vm->cpu.ip = 0x221Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2221u; break;
        case 0x2221u:
            vm->cpu.ip = 0x2221u;
            pr_vm_cbw(vm);
            pc = 0x2222u; break;
        case 0x2222u:
            vm->cpu.ip = 0x2222u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2225u; break;
        case 0x2225u:
            vm->cpu.ip = 0x2225u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2227u; break;
        case 0x2227u:
            vm->cpu.ip = 0x2227u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x222Bu; break;
        case 0x222Bu:
            vm->cpu.ip = 0x222Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x222Du; break;
        case 0x222Du:
            vm->cpu.ip = 0x222Du;
            pc = pr_cc_b(&vm->cpu) ? 0x2256u : 0x222Fu; break;
        case 0x222Fu:
            vm->cpu.ip = 0x222Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2232u; break;
        case 0x2232u:
            vm->cpu.ip = 0x2232u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x2236u; break;
        case 0x2236u:
            vm->cpu.ip = 0x2236u;
            pr_vm_cbw(vm);
            pc = 0x2237u; break;
        case 0x2237u:
            vm->cpu.ip = 0x2237u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2239u; break;
        case 0x2239u:
            vm->cpu.ip = 0x2239u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x223Bu; break;
        case 0x223Bu:
            vm->cpu.ip = 0x223Bu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x223Du; break;
        case 0x223Du:
            vm->cpu.ip = 0x223Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x223Fu; break;
        case 0x223Fu:
            vm->cpu.ip = 0x223Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x2241u; break;
        case 0x2241u:
            vm->cpu.ip = 0x2241u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x2245u; break;
        case 0x2245u:
            vm->cpu.ip = 0x2245u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2248u; break;
        case 0x2248u:
            vm->cpu.ip = 0x2248u;
            pr_vm_cbw(vm);
            pc = 0x2249u; break;
        case 0x2249u:
            vm->cpu.ip = 0x2249u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x224Cu; break;
        case 0x224Cu:
            vm->cpu.ip = 0x224Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x224Eu; break;
        case 0x224Eu:
            vm->cpu.ip = 0x224Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x2252u; break;
        case 0x2252u:
            vm->cpu.ip = 0x2252u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x2254u; break;
        case 0x2254u:
            vm->cpu.ip = 0x2254u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2282u : 0x2256u; break;
        case 0x2256u:
            vm->cpu.ip = 0x2256u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2259u; break;
        case 0x2259u:
            vm->cpu.ip = 0x2259u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x225Eu; break;
        case 0x225Eu:
            vm->cpu.ip = 0x225Eu;
            pr_vm_cbw(vm);
            pc = 0x225Fu; break;
        case 0x225Fu:
            vm->cpu.ip = 0x225Fu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2261u; break;
        case 0x2261u:
            vm->cpu.ip = 0x2261u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2264u; break;
        case 0x2264u:
            vm->cpu.ip = 0x2264u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2268u; break;
        case 0x2268u:
            vm->cpu.ip = 0x2268u;
            pr_vm_cbw(vm);
            pc = 0x2269u; break;
        case 0x2269u:
            vm->cpu.ip = 0x2269u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x226Bu; break;
        case 0x226Bu:
            vm->cpu.ip = 0x226Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x226Du; break;
        case 0x226Du:
            vm->cpu.ip = 0x226Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x226Fu; break;
        case 0x226Fu:
            vm->cpu.ip = 0x226Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x2271u; break;
        case 0x2271u:
            vm->cpu.ip = 0x2271u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA3u))));
            pc = 0x2275u; break;
        case 0x2275u:
            vm->cpu.ip = 0x2275u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2278u; break;
        case 0x2278u:
            vm->cpu.ip = 0x2278u;
            pr_vm_cbw(vm);
            pc = 0x2279u; break;
        case 0x2279u:
            vm->cpu.ip = 0x2279u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x227Cu; break;
        case 0x227Cu:
            vm->cpu.ip = 0x227Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x227Eu; break;
        case 0x227Eu:
            vm->cpu.ip = 0x227Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x2282u; break;
        case 0x2282u:
            vm->cpu.ip = 0x2282u;
            pc = 0x251Fu; break;
        case 0x2285u:
            vm->cpu.ip = 0x2285u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x2287u; break;
        case 0x2287u:
            vm->cpu.ip = 0x2287u;
            pc = pr_cc_ne(&vm->cpu) ? 0x22F5u : 0x2289u; break;
        case 0x2289u:
            vm->cpu.ip = 0x2289u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x228Cu; break;
        case 0x228Cu:
            vm->cpu.ip = 0x228Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2290u; break;
        case 0x2290u:
            vm->cpu.ip = 0x2290u;
            pr_vm_cbw(vm);
            pc = 0x2291u; break;
        case 0x2291u:
            vm->cpu.ip = 0x2291u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2293u; break;
        case 0x2293u:
            vm->cpu.ip = 0x2293u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2295u; break;
        case 0x2295u:
            vm->cpu.ip = 0x2295u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2297u; break;
        case 0x2297u:
            vm->cpu.ip = 0x2297u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA9u))));
            pc = 0x229Bu; break;
        case 0x229Bu:
            vm->cpu.ip = 0x229Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x229Eu; break;
        case 0x229Eu:
            vm->cpu.ip = 0x229Eu;
            pr_vm_cbw(vm);
            pc = 0x229Fu; break;
        case 0x229Fu:
            vm->cpu.ip = 0x229Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x22A2u; break;
        case 0x22A2u:
            vm->cpu.ip = 0x22A2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x22A4u; break;
        case 0x22A4u:
            vm->cpu.ip = 0x22A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x22A8u; break;
        case 0x22A8u:
            vm->cpu.ip = 0x22A8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x22AAu; break;
        case 0x22AAu:
            vm->cpu.ip = 0x22AAu;
            pc = pr_cc_b(&vm->cpu) ? 0x22D3u : 0x22ACu; break;
        case 0x22ACu:
            vm->cpu.ip = 0x22ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x22AFu; break;
        case 0x22AFu:
            vm->cpu.ip = 0x22AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x22B3u; break;
        case 0x22B3u:
            vm->cpu.ip = 0x22B3u;
            pr_vm_cbw(vm);
            pc = 0x22B4u; break;
        case 0x22B4u:
            vm->cpu.ip = 0x22B4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x22B6u; break;
        case 0x22B6u:
            vm->cpu.ip = 0x22B6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x22B8u; break;
        case 0x22B8u:
            vm->cpu.ip = 0x22B8u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x22BAu; break;
        case 0x22BAu:
            vm->cpu.ip = 0x22BAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x22BCu; break;
        case 0x22BCu:
            vm->cpu.ip = 0x22BCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x22BEu; break;
        case 0x22BEu:
            vm->cpu.ip = 0x22BEu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F82u))));
            pc = 0x22C2u; break;
        case 0x22C2u:
            vm->cpu.ip = 0x22C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x22C5u; break;
        case 0x22C5u:
            vm->cpu.ip = 0x22C5u;
            pr_vm_cbw(vm);
            pc = 0x22C6u; break;
        case 0x22C6u:
            vm->cpu.ip = 0x22C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x22C9u; break;
        case 0x22C9u:
            vm->cpu.ip = 0x22C9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x22CBu; break;
        case 0x22CBu:
            vm->cpu.ip = 0x22CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x22CFu; break;
        case 0x22CFu:
            vm->cpu.ip = 0x22CFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x22D1u; break;
        case 0x22D1u:
            vm->cpu.ip = 0x22D1u;
            pc = pr_cc_ae(&vm->cpu) ? 0x22F2u : 0x22D3u; break;
        case 0x22D3u:
            vm->cpu.ip = 0x22D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x22D6u; break;
        case 0x22D6u:
            vm->cpu.ip = 0x22D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x22DAu; break;
        case 0x22DAu:
            vm->cpu.ip = 0x22DAu;
            pr_vm_cbw(vm);
            pc = 0x22DBu; break;
        case 0x22DBu:
            vm->cpu.ip = 0x22DBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x22DDu; break;
        case 0x22DDu:
            vm->cpu.ip = 0x22DDu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x22DFu; break;
        case 0x22DFu:
            vm->cpu.ip = 0x22DFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x22E1u; break;
        case 0x22E1u:
            vm->cpu.ip = 0x22E1u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA9u))));
            pc = 0x22E5u; break;
        case 0x22E5u:
            vm->cpu.ip = 0x22E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x22E8u; break;
        case 0x22E8u:
            vm->cpu.ip = 0x22E8u;
            pr_vm_cbw(vm);
            pc = 0x22E9u; break;
        case 0x22E9u:
            vm->cpu.ip = 0x22E9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x22ECu; break;
        case 0x22ECu:
            vm->cpu.ip = 0x22ECu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x22EEu; break;
        case 0x22EEu:
            vm->cpu.ip = 0x22EEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x22F2u; break;
        case 0x22F2u:
            vm->cpu.ip = 0x22F2u;
            pc = 0x251Fu; break;
        case 0x22F5u:
            vm->cpu.ip = 0x22F5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x22F7u; break;
        case 0x22F7u:
            vm->cpu.ip = 0x22F7u;
            pc = pr_cc_e(&vm->cpu) ? 0x22FCu : 0x22F9u; break;
        case 0x22F9u:
            vm->cpu.ip = 0x22F9u;
            pc = 0x2389u; break;
        case 0x22FCu:
            vm->cpu.ip = 0x22FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x22FFu; break;
        case 0x22FFu:
            vm->cpu.ip = 0x22FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2303u; break;
        case 0x2303u:
            vm->cpu.ip = 0x2303u;
            pr_vm_cbw(vm);
            pc = 0x2304u; break;
        case 0x2304u:
            vm->cpu.ip = 0x2304u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2306u; break;
        case 0x2306u:
            vm->cpu.ip = 0x2306u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2308u; break;
        case 0x2308u:
            vm->cpu.ip = 0x2308u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x230Au; break;
        case 0x230Au:
            vm->cpu.ip = 0x230Au;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DABu))));
            pc = 0x230Eu; break;
        case 0x230Eu:
            vm->cpu.ip = 0x230Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2311u; break;
        case 0x2311u:
            vm->cpu.ip = 0x2311u;
            pr_vm_cbw(vm);
            pc = 0x2312u; break;
        case 0x2312u:
            vm->cpu.ip = 0x2312u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2315u; break;
        case 0x2315u:
            vm->cpu.ip = 0x2315u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2317u; break;
        case 0x2317u:
            vm->cpu.ip = 0x2317u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x231Bu; break;
        case 0x231Bu:
            vm->cpu.ip = 0x231Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x231Du; break;
        case 0x231Du:
            vm->cpu.ip = 0x231Du;
            pc = pr_cc_b(&vm->cpu) ? 0x2346u : 0x231Fu; break;
        case 0x231Fu:
            vm->cpu.ip = 0x231Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2322u; break;
        case 0x2322u:
            vm->cpu.ip = 0x2322u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x2326u; break;
        case 0x2326u:
            vm->cpu.ip = 0x2326u;
            pr_vm_cbw(vm);
            pc = 0x2327u; break;
        case 0x2327u:
            vm->cpu.ip = 0x2327u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2329u; break;
        case 0x2329u:
            vm->cpu.ip = 0x2329u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x232Bu; break;
        case 0x232Bu:
            vm->cpu.ip = 0x232Bu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x232Du; break;
        case 0x232Du:
            vm->cpu.ip = 0x232Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x232Fu; break;
        case 0x232Fu:
            vm->cpu.ip = 0x232Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x2331u; break;
        case 0x2331u:
            vm->cpu.ip = 0x2331u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F83u))));
            pc = 0x2335u; break;
        case 0x2335u:
            vm->cpu.ip = 0x2335u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2338u; break;
        case 0x2338u:
            vm->cpu.ip = 0x2338u;
            pr_vm_cbw(vm);
            pc = 0x2339u; break;
        case 0x2339u:
            vm->cpu.ip = 0x2339u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x233Cu; break;
        case 0x233Cu:
            vm->cpu.ip = 0x233Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x233Eu; break;
        case 0x233Eu:
            vm->cpu.ip = 0x233Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x2342u; break;
        case 0x2342u:
            vm->cpu.ip = 0x2342u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x2344u; break;
        case 0x2344u:
            vm->cpu.ip = 0x2344u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2365u : 0x2346u; break;
        case 0x2346u:
            vm->cpu.ip = 0x2346u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2349u; break;
        case 0x2349u:
            vm->cpu.ip = 0x2349u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x234Du; break;
        case 0x234Du:
            vm->cpu.ip = 0x234Du;
            pr_vm_cbw(vm);
            pc = 0x234Eu; break;
        case 0x234Eu:
            vm->cpu.ip = 0x234Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2350u; break;
        case 0x2350u:
            vm->cpu.ip = 0x2350u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2352u; break;
        case 0x2352u:
            vm->cpu.ip = 0x2352u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2354u; break;
        case 0x2354u:
            vm->cpu.ip = 0x2354u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DABu))));
            pc = 0x2358u; break;
        case 0x2358u:
            vm->cpu.ip = 0x2358u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x235Bu; break;
        case 0x235Bu:
            vm->cpu.ip = 0x235Bu;
            pr_vm_cbw(vm);
            pc = 0x235Cu; break;
        case 0x235Cu:
            vm->cpu.ip = 0x235Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x235Fu; break;
        case 0x235Fu:
            vm->cpu.ip = 0x235Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2361u; break;
        case 0x2361u:
            vm->cpu.ip = 0x2361u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x2365u; break;
        case 0x2365u:
            vm->cpu.ip = 0x2365u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2368u; break;
        case 0x2368u:
            vm->cpu.ip = 0x2368u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x236Eu; break;
        case 0x236Eu:
            vm->cpu.ip = 0x236Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x2379u : 0x2370u; break;
        case 0x2370u:
            vm->cpu.ip = 0x2370u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2373u; break;
        case 0x2373u:
            vm->cpu.ip = 0x2373u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B2u), (uint8_t)(0x01u));
            pc = 0x2379u; break;
        case 0x2379u:
            vm->cpu.ip = 0x2379u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x237Du; break;
        case 0x237Du:
            vm->cpu.ip = 0x237Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2381u; break;
        case 0x2381u:
            vm->cpu.ip = 0x2381u;
            st = pr_vm_call_far(vm, 0x2386u, 0x00ACu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2386u:
            vm->cpu.ip = 0x2386u;
            pc = 0x251Fu; break;
        case 0x2389u:
            vm->cpu.ip = 0x2389u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x238Bu; break;
        case 0x238Bu:
            vm->cpu.ip = 0x238Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x23F9u : 0x238Du; break;
        case 0x238Du:
            vm->cpu.ip = 0x238Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2390u; break;
        case 0x2390u:
            vm->cpu.ip = 0x2390u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2394u; break;
        case 0x2394u:
            vm->cpu.ip = 0x2394u;
            pr_vm_cbw(vm);
            pc = 0x2395u; break;
        case 0x2395u:
            vm->cpu.ip = 0x2395u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2397u; break;
        case 0x2397u:
            vm->cpu.ip = 0x2397u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2399u; break;
        case 0x2399u:
            vm->cpu.ip = 0x2399u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x239Bu; break;
        case 0x239Bu:
            vm->cpu.ip = 0x239Bu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DADu))));
            pc = 0x239Fu; break;
        case 0x239Fu:
            vm->cpu.ip = 0x239Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x23A2u; break;
        case 0x23A2u:
            vm->cpu.ip = 0x23A2u;
            pr_vm_cbw(vm);
            pc = 0x23A3u; break;
        case 0x23A3u:
            vm->cpu.ip = 0x23A3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x23A6u; break;
        case 0x23A6u:
            vm->cpu.ip = 0x23A6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x23A8u; break;
        case 0x23A8u:
            vm->cpu.ip = 0x23A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x23ACu; break;
        case 0x23ACu:
            vm->cpu.ip = 0x23ACu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x23AEu; break;
        case 0x23AEu:
            vm->cpu.ip = 0x23AEu;
            pc = pr_cc_b(&vm->cpu) ? 0x23D7u : 0x23B0u; break;
        case 0x23B0u:
            vm->cpu.ip = 0x23B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x23B3u; break;
        case 0x23B3u:
            vm->cpu.ip = 0x23B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x23B7u; break;
        case 0x23B7u:
            vm->cpu.ip = 0x23B7u;
            pr_vm_cbw(vm);
            pc = 0x23B8u; break;
        case 0x23B8u:
            vm->cpu.ip = 0x23B8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x23BAu; break;
        case 0x23BAu:
            vm->cpu.ip = 0x23BAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x23BCu; break;
        case 0x23BCu:
            vm->cpu.ip = 0x23BCu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x23BEu; break;
        case 0x23BEu:
            vm->cpu.ip = 0x23BEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x23C0u; break;
        case 0x23C0u:
            vm->cpu.ip = 0x23C0u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x23C2u; break;
        case 0x23C2u:
            vm->cpu.ip = 0x23C2u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F84u))));
            pc = 0x23C6u; break;
        case 0x23C6u:
            vm->cpu.ip = 0x23C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x23C9u; break;
        case 0x23C9u:
            vm->cpu.ip = 0x23C9u;
            pr_vm_cbw(vm);
            pc = 0x23CAu; break;
        case 0x23CAu:
            vm->cpu.ip = 0x23CAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x23CDu; break;
        case 0x23CDu:
            vm->cpu.ip = 0x23CDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x23CFu; break;
        case 0x23CFu:
            vm->cpu.ip = 0x23CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x23D3u; break;
        case 0x23D3u:
            vm->cpu.ip = 0x23D3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x23D5u; break;
        case 0x23D5u:
            vm->cpu.ip = 0x23D5u;
            pc = pr_cc_ae(&vm->cpu) ? 0x23F6u : 0x23D7u; break;
        case 0x23D7u:
            vm->cpu.ip = 0x23D7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x23DAu; break;
        case 0x23DAu:
            vm->cpu.ip = 0x23DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x23DEu; break;
        case 0x23DEu:
            vm->cpu.ip = 0x23DEu;
            pr_vm_cbw(vm);
            pc = 0x23DFu; break;
        case 0x23DFu:
            vm->cpu.ip = 0x23DFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x23E1u; break;
        case 0x23E1u:
            vm->cpu.ip = 0x23E1u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x23E3u; break;
        case 0x23E3u:
            vm->cpu.ip = 0x23E3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x23E5u; break;
        case 0x23E5u:
            vm->cpu.ip = 0x23E5u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DADu))));
            pc = 0x23E9u; break;
        case 0x23E9u:
            vm->cpu.ip = 0x23E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x23ECu; break;
        case 0x23ECu:
            vm->cpu.ip = 0x23ECu;
            pr_vm_cbw(vm);
            pc = 0x23EDu; break;
        case 0x23EDu:
            vm->cpu.ip = 0x23EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x23F0u; break;
        case 0x23F0u:
            vm->cpu.ip = 0x23F0u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x23F2u; break;
        case 0x23F2u:
            vm->cpu.ip = 0x23F2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x23F6u; break;
        case 0x23F6u:
            vm->cpu.ip = 0x23F6u;
            pc = 0x251Fu; break;
        case 0x23F9u:
            vm->cpu.ip = 0x23F9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x23FBu; break;
        case 0x23FBu:
            vm->cpu.ip = 0x23FBu;
            pc = pr_cc_e(&vm->cpu) ? 0x2400u : 0x23FDu; break;
        case 0x23FDu:
            vm->cpu.ip = 0x23FDu;
            pc = 0x24B2u; break;
        case 0x2400u:
            vm->cpu.ip = 0x2400u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2403u; break;
        case 0x2403u:
            vm->cpu.ip = 0x2403u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2407u; break;
        case 0x2407u:
            vm->cpu.ip = 0x2407u;
            pr_vm_cbw(vm);
            pc = 0x2408u; break;
        case 0x2408u:
            vm->cpu.ip = 0x2408u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x240Au; break;
        case 0x240Au:
            vm->cpu.ip = 0x240Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x240Cu; break;
        case 0x240Cu:
            vm->cpu.ip = 0x240Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x240Eu; break;
        case 0x240Eu:
            vm->cpu.ip = 0x240Eu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAFu))));
            pc = 0x2412u; break;
        case 0x2412u:
            vm->cpu.ip = 0x2412u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2415u; break;
        case 0x2415u:
            vm->cpu.ip = 0x2415u;
            pr_vm_cbw(vm);
            pc = 0x2416u; break;
        case 0x2416u:
            vm->cpu.ip = 0x2416u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2419u; break;
        case 0x2419u:
            vm->cpu.ip = 0x2419u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x241Bu; break;
        case 0x241Bu:
            vm->cpu.ip = 0x241Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x241Fu; break;
        case 0x241Fu:
            vm->cpu.ip = 0x241Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x2421u; break;
        case 0x2421u:
            vm->cpu.ip = 0x2421u;
            pc = pr_cc_b(&vm->cpu) ? 0x244Au : 0x2423u; break;
        case 0x2423u:
            vm->cpu.ip = 0x2423u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2426u; break;
        case 0x2426u:
            vm->cpu.ip = 0x2426u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x242Au; break;
        case 0x242Au:
            vm->cpu.ip = 0x242Au;
            pr_vm_cbw(vm);
            pc = 0x242Bu; break;
        case 0x242Bu:
            vm->cpu.ip = 0x242Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x242Du; break;
        case 0x242Du:
            vm->cpu.ip = 0x242Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x242Fu; break;
        case 0x242Fu:
            vm->cpu.ip = 0x242Fu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x2431u; break;
        case 0x2431u:
            vm->cpu.ip = 0x2431u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2433u; break;
        case 0x2433u:
            vm->cpu.ip = 0x2433u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x2435u; break;
        case 0x2435u:
            vm->cpu.ip = 0x2435u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F85u))));
            pc = 0x2439u; break;
        case 0x2439u:
            vm->cpu.ip = 0x2439u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x243Cu; break;
        case 0x243Cu:
            vm->cpu.ip = 0x243Cu;
            pr_vm_cbw(vm);
            pc = 0x243Du; break;
        case 0x243Du:
            vm->cpu.ip = 0x243Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2440u; break;
        case 0x2440u:
            vm->cpu.ip = 0x2440u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2442u; break;
        case 0x2442u:
            vm->cpu.ip = 0x2442u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x2446u; break;
        case 0x2446u:
            vm->cpu.ip = 0x2446u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x2448u; break;
        case 0x2448u:
            vm->cpu.ip = 0x2448u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2469u : 0x244Au; break;
        case 0x244Au:
            vm->cpu.ip = 0x244Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x244Du; break;
        case 0x244Du:
            vm->cpu.ip = 0x244Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2451u; break;
        case 0x2451u:
            vm->cpu.ip = 0x2451u;
            pr_vm_cbw(vm);
            pc = 0x2452u; break;
        case 0x2452u:
            vm->cpu.ip = 0x2452u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2454u; break;
        case 0x2454u:
            vm->cpu.ip = 0x2454u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2456u; break;
        case 0x2456u:
            vm->cpu.ip = 0x2456u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2458u; break;
        case 0x2458u:
            vm->cpu.ip = 0x2458u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAFu))));
            pc = 0x245Cu; break;
        case 0x245Cu:
            vm->cpu.ip = 0x245Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x245Fu; break;
        case 0x245Fu:
            vm->cpu.ip = 0x245Fu;
            pr_vm_cbw(vm);
            pc = 0x2460u; break;
        case 0x2460u:
            vm->cpu.ip = 0x2460u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2463u; break;
        case 0x2463u:
            vm->cpu.ip = 0x2463u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2465u; break;
        case 0x2465u:
            vm->cpu.ip = 0x2465u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x2469u; break;
        case 0x2469u:
            vm->cpu.ip = 0x2469u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x246Du; break;
        case 0x246Du:
            vm->cpu.ip = 0x246Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2471u; break;
        case 0x2471u:
            vm->cpu.ip = 0x2471u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2472u; break;
        case 0x2472u:
            vm->cpu.ip = 0x2472u;
            st = pr_vm_call_near(vm, 0x2475u, 0x408Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2475u:
            vm->cpu.ip = 0x2475u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2478u; break;
        case 0x2478u:
            vm->cpu.ip = 0x2478u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u)));
            pc = 0x247Cu; break;
        case 0x247Cu:
            vm->cpu.ip = 0x247Cu;
            pc = pr_cc_ae(&vm->cpu) ? 0x2491u : 0x247Eu; break;
        case 0x247Eu:
            vm->cpu.ip = 0x247Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2482u; break;
        case 0x2482u:
            vm->cpu.ip = 0x2482u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2486u; break;
        case 0x2486u:
            vm->cpu.ip = 0x2486u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2487u; break;
        case 0x2487u:
            vm->cpu.ip = 0x2487u;
            st = pr_vm_call_near(vm, 0x248Au, 0x408Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x248Au:
            vm->cpu.ip = 0x248Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x248Du; break;
        case 0x248Du:
            vm->cpu.ip = 0x248Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2491u; break;
        case 0x2491u:
            vm->cpu.ip = 0x2491u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2494u; break;
        case 0x2494u:
            vm->cpu.ip = 0x2494u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x2498u; break;
        case 0x2498u:
            vm->cpu.ip = 0x2498u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x249Bu; break;
        case 0x249Bu:
            vm->cpu.ip = 0x249Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x24A0u; break;
        case 0x24A0u:
            vm->cpu.ip = 0x24A0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x06u));
            pc = 0x24A4u; break;
        case 0x24A4u:
            vm->cpu.ip = 0x24A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x24A6u; break;
        case 0x24A6u:
            vm->cpu.ip = 0x24A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24A7u; break;
        case 0x24A7u:
            vm->cpu.ip = 0x24A7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x24A8u; break;
        case 0x24A8u:
            vm->cpu.ip = 0x24A8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x24A9u; break;
        case 0x24A9u:
            vm->cpu.ip = 0x24A9u;
            st = pr_vm_call_near(vm, 0x24ACu, 0x2033u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24ACu:
            vm->cpu.ip = 0x24ACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x04u));
            pc = 0x24B0u; break;
        case 0x24B0u:
            vm->cpu.ip = 0x24B0u;
            pc = 0x251Fu; break;
        case 0x24B2u:
            vm->cpu.ip = 0x24B2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x24B4u; break;
        case 0x24B4u:
            vm->cpu.ip = 0x24B4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x251Fu : 0x24B6u; break;
        case 0x24B6u:
            vm->cpu.ip = 0x24B6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x24B9u; break;
        case 0x24B9u:
            vm->cpu.ip = 0x24B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x24BDu; break;
        case 0x24BDu:
            vm->cpu.ip = 0x24BDu;
            pr_vm_cbw(vm);
            pc = 0x24BEu; break;
        case 0x24BEu:
            vm->cpu.ip = 0x24BEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x24C0u; break;
        case 0x24C0u:
            vm->cpu.ip = 0x24C0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x24C2u; break;
        case 0x24C2u:
            vm->cpu.ip = 0x24C2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x24C4u; break;
        case 0x24C4u:
            vm->cpu.ip = 0x24C4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB1u))));
            pc = 0x24C8u; break;
        case 0x24C8u:
            vm->cpu.ip = 0x24C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x24CBu; break;
        case 0x24CBu:
            vm->cpu.ip = 0x24CBu;
            pr_vm_cbw(vm);
            pc = 0x24CCu; break;
        case 0x24CCu:
            vm->cpu.ip = 0x24CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x24CFu; break;
        case 0x24CFu:
            vm->cpu.ip = 0x24CFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x24D1u; break;
        case 0x24D1u:
            vm->cpu.ip = 0x24D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x24D5u; break;
        case 0x24D5u:
            vm->cpu.ip = 0x24D5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x24D7u; break;
        case 0x24D7u:
            vm->cpu.ip = 0x24D7u;
            pc = pr_cc_b(&vm->cpu) ? 0x2500u : 0x24D9u; break;
        case 0x24D9u:
            vm->cpu.ip = 0x24D9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x24DCu; break;
        case 0x24DCu:
            vm->cpu.ip = 0x24DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x24E0u; break;
        case 0x24E0u:
            vm->cpu.ip = 0x24E0u;
            pr_vm_cbw(vm);
            pc = 0x24E1u; break;
        case 0x24E1u:
            vm->cpu.ip = 0x24E1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x24E3u; break;
        case 0x24E3u:
            vm->cpu.ip = 0x24E3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x24E5u; break;
        case 0x24E5u:
            vm->cpu.ip = 0x24E5u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x24E7u; break;
        case 0x24E7u:
            vm->cpu.ip = 0x24E7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x24E9u; break;
        case 0x24E9u:
            vm->cpu.ip = 0x24E9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x24EBu; break;
        case 0x24EBu:
            vm->cpu.ip = 0x24EBu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F86u))));
            pc = 0x24EFu; break;
        case 0x24EFu:
            vm->cpu.ip = 0x24EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x24F2u; break;
        case 0x24F2u:
            vm->cpu.ip = 0x24F2u;
            pr_vm_cbw(vm);
            pc = 0x24F3u; break;
        case 0x24F3u:
            vm->cpu.ip = 0x24F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x24F6u; break;
        case 0x24F6u:
            vm->cpu.ip = 0x24F6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x24F8u; break;
        case 0x24F8u:
            vm->cpu.ip = 0x24F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x24FCu; break;
        case 0x24FCu:
            vm->cpu.ip = 0x24FCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x24FEu; break;
        case 0x24FEu:
            vm->cpu.ip = 0x24FEu;
            pc = pr_cc_ae(&vm->cpu) ? 0x251Fu : 0x2500u; break;
        case 0x2500u:
            vm->cpu.ip = 0x2500u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2503u; break;
        case 0x2503u:
            vm->cpu.ip = 0x2503u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2507u; break;
        case 0x2507u:
            vm->cpu.ip = 0x2507u;
            pr_vm_cbw(vm);
            pc = 0x2508u; break;
        case 0x2508u:
            vm->cpu.ip = 0x2508u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x250Au; break;
        case 0x250Au:
            vm->cpu.ip = 0x250Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x250Cu; break;
        case 0x250Cu:
            vm->cpu.ip = 0x250Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x250Eu; break;
        case 0x250Eu:
            vm->cpu.ip = 0x250Eu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB1u))));
            pc = 0x2512u; break;
        case 0x2512u:
            vm->cpu.ip = 0x2512u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2515u; break;
        case 0x2515u:
            vm->cpu.ip = 0x2515u;
            pr_vm_cbw(vm);
            pc = 0x2516u; break;
        case 0x2516u:
            vm->cpu.ip = 0x2516u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2519u; break;
        case 0x2519u:
            vm->cpu.ip = 0x2519u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x251Bu; break;
        case 0x251Bu:
            vm->cpu.ip = 0x251Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x251Fu; break;
        case 0x251Fu:
            vm->cpu.ip = 0x251Fu;
            pc = 0x255Fu; break;
        case 0x2521u:
            vm->cpu.ip = 0x2521u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2524u; break;
        case 0x2524u:
            vm->cpu.ip = 0x2524u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2528u; break;
        case 0x2528u:
            vm->cpu.ip = 0x2528u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x252Cu; break;
        case 0x252Cu:
            vm->cpu.ip = 0x252Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2530u; break;
        case 0x2530u:
            vm->cpu.ip = 0x2530u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2531u; break;
        case 0x2531u:
            vm->cpu.ip = 0x2531u;
            st = pr_vm_call_near(vm, 0x2534u, 0x3FB3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2534u:
            vm->cpu.ip = 0x2534u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2537u; break;
        case 0x2537u:
            vm->cpu.ip = 0x2537u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u)));
            pc = 0x253Bu; break;
        case 0x253Bu:
            vm->cpu.ip = 0x253Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x2550u : 0x253Du; break;
        case 0x253Du:
            vm->cpu.ip = 0x253Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2541u; break;
        case 0x2541u:
            vm->cpu.ip = 0x2541u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2545u; break;
        case 0x2545u:
            vm->cpu.ip = 0x2545u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2546u; break;
        case 0x2546u:
            vm->cpu.ip = 0x2546u;
            st = pr_vm_call_near(vm, 0x2549u, 0x3FB3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2549u:
            vm->cpu.ip = 0x2549u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x254Cu; break;
        case 0x254Cu:
            vm->cpu.ip = 0x254Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2550u; break;
        case 0x2550u:
            vm->cpu.ip = 0x2550u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2553u; break;
        case 0x2553u:
            vm->cpu.ip = 0x2553u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x2557u; break;
        case 0x2557u:
            vm->cpu.ip = 0x2557u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x255Au; break;
        case 0x255Au:
            vm->cpu.ip = 0x255Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x255Fu; break;
        case 0x255Fu:
            vm->cpu.ip = 0x255Fu;
            pc = 0x284Cu; break;
        case 0x2562u:
            vm->cpu.ip = 0x2562u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x2564u; break;
        case 0x2564u:
            vm->cpu.ip = 0x2564u;
            pc = pr_cc_e(&vm->cpu) ? 0x2569u : 0x2566u; break;
        case 0x2566u:
            vm->cpu.ip = 0x2566u;
            pc = 0x284Cu; break;
        case 0x2569u:
            vm->cpu.ip = 0x2569u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x256Du; break;
        case 0x256Du:
            vm->cpu.ip = 0x256Du;
            pc = pr_cc_b(&vm->cpu) ? 0x2572u : 0x256Fu; break;
        case 0x256Fu:
            vm->cpu.ip = 0x256Fu;
            pc = 0x280Eu; break;
        case 0x2572u:
            vm->cpu.ip = 0x2572u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x2575u; break;
        case 0x2575u:
            vm->cpu.ip = 0x2575u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2578u; break;
        case 0x2578u:
            vm->cpu.ip = 0x2578u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x257Bu; break;
        case 0x257Bu:
            vm->cpu.ip = 0x257Bu;
            pr_vm_cbw(vm);
            pc = 0x257Cu; break;
        case 0x257Cu:
            vm->cpu.ip = 0x257Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x257Fu; break;
        case 0x257Fu:
            vm->cpu.ip = 0x257Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2581u; break;
        case 0x2581u:
            vm->cpu.ip = 0x2581u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2585u; break;
        case 0x2585u:
            vm->cpu.ip = 0x2585u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2588u; break;
        case 0x2588u:
            vm->cpu.ip = 0x2588u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x258Au; break;
        case 0x258Au:
            vm->cpu.ip = 0x258Au;
            pc = pr_cc_e(&vm->cpu) ? 0x258Fu : 0x258Cu; break;
        case 0x258Cu:
            vm->cpu.ip = 0x258Cu;
            pc = 0x2638u; break;
        case 0x258Fu:
            vm->cpu.ip = 0x258Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2592u; break;
        case 0x2592u:
            vm->cpu.ip = 0x2592u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x2597u; break;
        case 0x2597u:
            vm->cpu.ip = 0x2597u;
            pr_vm_cbw(vm);
            pc = 0x2598u; break;
        case 0x2598u:
            vm->cpu.ip = 0x2598u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x259Au; break;
        case 0x259Au:
            vm->cpu.ip = 0x259Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x259Du; break;
        case 0x259Du:
            vm->cpu.ip = 0x259Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x25A1u; break;
        case 0x25A1u:
            vm->cpu.ip = 0x25A1u;
            pr_vm_cbw(vm);
            pc = 0x25A2u; break;
        case 0x25A2u:
            vm->cpu.ip = 0x25A2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x25A4u; break;
        case 0x25A4u:
            vm->cpu.ip = 0x25A4u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x25A6u; break;
        case 0x25A6u:
            vm->cpu.ip = 0x25A6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x25A8u; break;
        case 0x25A8u:
            vm->cpu.ip = 0x25A8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x25AAu; break;
        case 0x25AAu:
            vm->cpu.ip = 0x25AAu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA5u))));
            pc = 0x25AEu; break;
        case 0x25AEu:
            vm->cpu.ip = 0x25AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x25B1u; break;
        case 0x25B1u:
            vm->cpu.ip = 0x25B1u;
            pr_vm_cbw(vm);
            pc = 0x25B2u; break;
        case 0x25B2u:
            vm->cpu.ip = 0x25B2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x25B5u; break;
        case 0x25B5u:
            vm->cpu.ip = 0x25B5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x25B7u; break;
        case 0x25B7u:
            vm->cpu.ip = 0x25B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x25BBu; break;
        case 0x25BBu:
            vm->cpu.ip = 0x25BBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x25BDu; break;
        case 0x25BDu:
            vm->cpu.ip = 0x25BDu;
            pc = pr_cc_be(&vm->cpu) ? 0x2635u : 0x25BFu; break;
        case 0x25BFu:
            vm->cpu.ip = 0x25BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x25C2u; break;
        case 0x25C2u:
            vm->cpu.ip = 0x25C2u;
            pr_vm_cbw(vm);
            pc = 0x25C3u; break;
        case 0x25C3u:
            vm->cpu.ip = 0x25C3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x25C6u; break;
        case 0x25C6u:
            vm->cpu.ip = 0x25C6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x25C8u; break;
        case 0x25C8u:
            vm->cpu.ip = 0x25C8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x12u); }
            pc = 0x25CDu; break;
        case 0x25CDu:
            vm->cpu.ip = 0x25CDu;
            pc = pr_cc_be(&vm->cpu) ? 0x2609u : 0x25CFu; break;
        case 0x25CFu:
            vm->cpu.ip = 0x25CFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x25D2u; break;
        case 0x25D2u:
            vm->cpu.ip = 0x25D2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0098u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x25D8u; break;
        case 0x25D8u:
            vm->cpu.ip = 0x25D8u;
            pc = pr_cc_le(&vm->cpu) ? 0x2609u : 0x25DAu; break;
        case 0x25DAu:
            vm->cpu.ip = 0x25DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x25DDu; break;
        case 0x25DDu:
            vm->cpu.ip = 0x25DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x25E2u; break;
        case 0x25E2u:
            vm->cpu.ip = 0x25E2u;
            pr_vm_cbw(vm);
            pc = 0x25E3u; break;
        case 0x25E3u:
            vm->cpu.ip = 0x25E3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x25E5u; break;
        case 0x25E5u:
            vm->cpu.ip = 0x25E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x25E8u; break;
        case 0x25E8u:
            vm->cpu.ip = 0x25E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x25ECu; break;
        case 0x25ECu:
            vm->cpu.ip = 0x25ECu;
            pr_vm_cbw(vm);
            pc = 0x25EDu; break;
        case 0x25EDu:
            vm->cpu.ip = 0x25EDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x25EFu; break;
        case 0x25EFu:
            vm->cpu.ip = 0x25EFu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x25F1u; break;
        case 0x25F1u:
            vm->cpu.ip = 0x25F1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x25F3u; break;
        case 0x25F3u:
            vm->cpu.ip = 0x25F3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x25F5u; break;
        case 0x25F5u:
            vm->cpu.ip = 0x25F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA7u))));
            pc = 0x25F9u; break;
        case 0x25F9u:
            vm->cpu.ip = 0x25F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x25FCu; break;
        case 0x25FCu:
            vm->cpu.ip = 0x25FCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u)));
            pc = 0x2600u; break;
        case 0x2600u:
            vm->cpu.ip = 0x2600u;
            pc = pr_cc_be(&vm->cpu) ? 0x2609u : 0x2602u; break;
        case 0x2602u:
            vm->cpu.ip = 0x2602u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2605u; break;
        case 0x2605u:
            vm->cpu.ip = 0x2605u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0016u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2609u; break;
        case 0x2609u:
            vm->cpu.ip = 0x2609u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x260Cu; break;
        case 0x260Cu:
            vm->cpu.ip = 0x260Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x2611u; break;
        case 0x2611u:
            vm->cpu.ip = 0x2611u;
            pr_vm_cbw(vm);
            pc = 0x2612u; break;
        case 0x2612u:
            vm->cpu.ip = 0x2612u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2614u; break;
        case 0x2614u:
            vm->cpu.ip = 0x2614u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2617u; break;
        case 0x2617u:
            vm->cpu.ip = 0x2617u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x261Bu; break;
        case 0x261Bu:
            vm->cpu.ip = 0x261Bu;
            pr_vm_cbw(vm);
            pc = 0x261Cu; break;
        case 0x261Cu:
            vm->cpu.ip = 0x261Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x261Eu; break;
        case 0x261Eu:
            vm->cpu.ip = 0x261Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2620u; break;
        case 0x2620u:
            vm->cpu.ip = 0x2620u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2622u; break;
        case 0x2622u:
            vm->cpu.ip = 0x2622u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x2624u; break;
        case 0x2624u:
            vm->cpu.ip = 0x2624u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA5u))));
            pc = 0x2628u; break;
        case 0x2628u:
            vm->cpu.ip = 0x2628u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x262Bu; break;
        case 0x262Bu:
            vm->cpu.ip = 0x262Bu;
            pr_vm_cbw(vm);
            pc = 0x262Cu; break;
        case 0x262Cu:
            vm->cpu.ip = 0x262Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x262Fu; break;
        case 0x262Fu:
            vm->cpu.ip = 0x262Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2631u; break;
        case 0x2631u:
            vm->cpu.ip = 0x2631u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x2635u; break;
        case 0x2635u:
            vm->cpu.ip = 0x2635u;
            pc = 0x280Cu; break;
        case 0x2638u:
            vm->cpu.ip = 0x2638u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x263Au; break;
        case 0x263Au:
            vm->cpu.ip = 0x263Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2681u : 0x263Cu; break;
        case 0x263Cu:
            vm->cpu.ip = 0x263Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x263Fu; break;
        case 0x263Fu:
            vm->cpu.ip = 0x263Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2643u; break;
        case 0x2643u:
            vm->cpu.ip = 0x2643u;
            pr_vm_cbw(vm);
            pc = 0x2644u; break;
        case 0x2644u:
            vm->cpu.ip = 0x2644u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2646u; break;
        case 0x2646u:
            vm->cpu.ip = 0x2646u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2648u; break;
        case 0x2648u:
            vm->cpu.ip = 0x2648u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x264Au; break;
        case 0x264Au:
            vm->cpu.ip = 0x264Au;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAAu))));
            pc = 0x264Eu; break;
        case 0x264Eu:
            vm->cpu.ip = 0x264Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2651u; break;
        case 0x2651u:
            vm->cpu.ip = 0x2651u;
            pr_vm_cbw(vm);
            pc = 0x2652u; break;
        case 0x2652u:
            vm->cpu.ip = 0x2652u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2655u; break;
        case 0x2655u:
            vm->cpu.ip = 0x2655u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2657u; break;
        case 0x2657u:
            vm->cpu.ip = 0x2657u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x265Bu; break;
        case 0x265Bu:
            vm->cpu.ip = 0x265Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x265Du; break;
        case 0x265Du:
            vm->cpu.ip = 0x265Du;
            pc = pr_cc_be(&vm->cpu) ? 0x267Eu : 0x265Fu; break;
        case 0x265Fu:
            vm->cpu.ip = 0x265Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2662u; break;
        case 0x2662u:
            vm->cpu.ip = 0x2662u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2666u; break;
        case 0x2666u:
            vm->cpu.ip = 0x2666u;
            pr_vm_cbw(vm);
            pc = 0x2667u; break;
        case 0x2667u:
            vm->cpu.ip = 0x2667u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2669u; break;
        case 0x2669u:
            vm->cpu.ip = 0x2669u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x266Bu; break;
        case 0x266Bu:
            vm->cpu.ip = 0x266Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x266Du; break;
        case 0x266Du:
            vm->cpu.ip = 0x266Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAAu))));
            pc = 0x2671u; break;
        case 0x2671u:
            vm->cpu.ip = 0x2671u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2674u; break;
        case 0x2674u:
            vm->cpu.ip = 0x2674u;
            pr_vm_cbw(vm);
            pc = 0x2675u; break;
        case 0x2675u:
            vm->cpu.ip = 0x2675u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2678u; break;
        case 0x2678u:
            vm->cpu.ip = 0x2678u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x267Au; break;
        case 0x267Au:
            vm->cpu.ip = 0x267Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x267Eu; break;
        case 0x267Eu:
            vm->cpu.ip = 0x267Eu;
            pc = 0x280Cu; break;
        case 0x2681u:
            vm->cpu.ip = 0x2681u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x2683u; break;
        case 0x2683u:
            vm->cpu.ip = 0x2683u;
            pc = pr_cc_ne(&vm->cpu) ? 0x26EBu : 0x2685u; break;
        case 0x2685u:
            vm->cpu.ip = 0x2685u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2688u; break;
        case 0x2688u:
            vm->cpu.ip = 0x2688u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x268Cu; break;
        case 0x268Cu:
            vm->cpu.ip = 0x268Cu;
            pr_vm_cbw(vm);
            pc = 0x268Du; break;
        case 0x268Du:
            vm->cpu.ip = 0x268Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x268Fu; break;
        case 0x268Fu:
            vm->cpu.ip = 0x268Fu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2691u; break;
        case 0x2691u:
            vm->cpu.ip = 0x2691u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2693u; break;
        case 0x2693u:
            vm->cpu.ip = 0x2693u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DACu))));
            pc = 0x2697u; break;
        case 0x2697u:
            vm->cpu.ip = 0x2697u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x269Au; break;
        case 0x269Au:
            vm->cpu.ip = 0x269Au;
            pr_vm_cbw(vm);
            pc = 0x269Bu; break;
        case 0x269Bu:
            vm->cpu.ip = 0x269Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x269Eu; break;
        case 0x269Eu:
            vm->cpu.ip = 0x269Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x26A0u; break;
        case 0x26A0u:
            vm->cpu.ip = 0x26A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x26A4u; break;
        case 0x26A4u:
            vm->cpu.ip = 0x26A4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x26A6u; break;
        case 0x26A6u:
            vm->cpu.ip = 0x26A6u;
            pc = pr_cc_be(&vm->cpu) ? 0x26C7u : 0x26A8u; break;
        case 0x26A8u:
            vm->cpu.ip = 0x26A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x26ABu; break;
        case 0x26ABu:
            vm->cpu.ip = 0x26ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x26AFu; break;
        case 0x26AFu:
            vm->cpu.ip = 0x26AFu;
            pr_vm_cbw(vm);
            pc = 0x26B0u; break;
        case 0x26B0u:
            vm->cpu.ip = 0x26B0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x26B2u; break;
        case 0x26B2u:
            vm->cpu.ip = 0x26B2u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x26B4u; break;
        case 0x26B4u:
            vm->cpu.ip = 0x26B4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x26B6u; break;
        case 0x26B6u:
            vm->cpu.ip = 0x26B6u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DACu))));
            pc = 0x26BAu; break;
        case 0x26BAu:
            vm->cpu.ip = 0x26BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x26BDu; break;
        case 0x26BDu:
            vm->cpu.ip = 0x26BDu;
            pr_vm_cbw(vm);
            pc = 0x26BEu; break;
        case 0x26BEu:
            vm->cpu.ip = 0x26BEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x26C1u; break;
        case 0x26C1u:
            vm->cpu.ip = 0x26C1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x26C3u; break;
        case 0x26C3u:
            vm->cpu.ip = 0x26C3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x26C7u; break;
        case 0x26C7u:
            vm->cpu.ip = 0x26C7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x26CAu; break;
        case 0x26CAu:
            vm->cpu.ip = 0x26CAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x26D0u; break;
        case 0x26D0u:
            vm->cpu.ip = 0x26D0u;
            pc = pr_cc_be(&vm->cpu) ? 0x26DBu : 0x26D2u; break;
        case 0x26D2u:
            vm->cpu.ip = 0x26D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x26D5u; break;
        case 0x26D5u:
            vm->cpu.ip = 0x26D5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B2u), (uint8_t)(0x01u));
            pc = 0x26DBu; break;
        case 0x26DBu:
            vm->cpu.ip = 0x26DBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x26DFu; break;
        case 0x26DFu:
            vm->cpu.ip = 0x26DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x26E3u; break;
        case 0x26E3u:
            vm->cpu.ip = 0x26E3u;
            st = pr_vm_call_far(vm, 0x26E8u, 0x00ACu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26E8u:
            vm->cpu.ip = 0x26E8u;
            pc = 0x280Cu; break;
        case 0x26EBu:
            vm->cpu.ip = 0x26EBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x26EDu; break;
        case 0x26EDu:
            vm->cpu.ip = 0x26EDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2734u : 0x26EFu; break;
        case 0x26EFu:
            vm->cpu.ip = 0x26EFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x26F2u; break;
        case 0x26F2u:
            vm->cpu.ip = 0x26F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x26F6u; break;
        case 0x26F6u:
            vm->cpu.ip = 0x26F6u;
            pr_vm_cbw(vm);
            pc = 0x26F7u; break;
        case 0x26F7u:
            vm->cpu.ip = 0x26F7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x26F9u; break;
        case 0x26F9u:
            vm->cpu.ip = 0x26F9u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x26FBu; break;
        case 0x26FBu:
            vm->cpu.ip = 0x26FBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x26FDu; break;
        case 0x26FDu:
            vm->cpu.ip = 0x26FDu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAEu))));
            pc = 0x2701u; break;
        case 0x2701u:
            vm->cpu.ip = 0x2701u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2704u; break;
        case 0x2704u:
            vm->cpu.ip = 0x2704u;
            pr_vm_cbw(vm);
            pc = 0x2705u; break;
        case 0x2705u:
            vm->cpu.ip = 0x2705u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2708u; break;
        case 0x2708u:
            vm->cpu.ip = 0x2708u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x270Au; break;
        case 0x270Au:
            vm->cpu.ip = 0x270Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x270Eu; break;
        case 0x270Eu:
            vm->cpu.ip = 0x270Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x2710u; break;
        case 0x2710u:
            vm->cpu.ip = 0x2710u;
            pc = pr_cc_be(&vm->cpu) ? 0x2731u : 0x2712u; break;
        case 0x2712u:
            vm->cpu.ip = 0x2712u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2715u; break;
        case 0x2715u:
            vm->cpu.ip = 0x2715u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2719u; break;
        case 0x2719u:
            vm->cpu.ip = 0x2719u;
            pr_vm_cbw(vm);
            pc = 0x271Au; break;
        case 0x271Au:
            vm->cpu.ip = 0x271Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x271Cu; break;
        case 0x271Cu:
            vm->cpu.ip = 0x271Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x271Eu; break;
        case 0x271Eu:
            vm->cpu.ip = 0x271Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2720u; break;
        case 0x2720u:
            vm->cpu.ip = 0x2720u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAEu))));
            pc = 0x2724u; break;
        case 0x2724u:
            vm->cpu.ip = 0x2724u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2727u; break;
        case 0x2727u:
            vm->cpu.ip = 0x2727u;
            pr_vm_cbw(vm);
            pc = 0x2728u; break;
        case 0x2728u:
            vm->cpu.ip = 0x2728u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x272Bu; break;
        case 0x272Bu:
            vm->cpu.ip = 0x272Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x272Du; break;
        case 0x272Du:
            vm->cpu.ip = 0x272Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x2731u; break;
        case 0x2731u:
            vm->cpu.ip = 0x2731u;
            pc = 0x280Cu; break;
        case 0x2734u:
            vm->cpu.ip = 0x2734u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2736u; break;
        case 0x2736u:
            vm->cpu.ip = 0x2736u;
            pc = pr_cc_e(&vm->cpu) ? 0x273Bu : 0x2738u; break;
        case 0x2738u:
            vm->cpu.ip = 0x2738u;
            pc = 0x27C6u; break;
        case 0x273Bu:
            vm->cpu.ip = 0x273Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x273Eu; break;
        case 0x273Eu:
            vm->cpu.ip = 0x273Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2742u; break;
        case 0x2742u:
            vm->cpu.ip = 0x2742u;
            pr_vm_cbw(vm);
            pc = 0x2743u; break;
        case 0x2743u:
            vm->cpu.ip = 0x2743u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2745u; break;
        case 0x2745u:
            vm->cpu.ip = 0x2745u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2747u; break;
        case 0x2747u:
            vm->cpu.ip = 0x2747u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2749u; break;
        case 0x2749u:
            vm->cpu.ip = 0x2749u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB0u))));
            pc = 0x274Du; break;
        case 0x274Du:
            vm->cpu.ip = 0x274Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2750u; break;
        case 0x2750u:
            vm->cpu.ip = 0x2750u;
            pr_vm_cbw(vm);
            pc = 0x2751u; break;
        case 0x2751u:
            vm->cpu.ip = 0x2751u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2754u; break;
        case 0x2754u:
            vm->cpu.ip = 0x2754u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2756u; break;
        case 0x2756u:
            vm->cpu.ip = 0x2756u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x275Au; break;
        case 0x275Au:
            vm->cpu.ip = 0x275Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x275Cu; break;
        case 0x275Cu:
            vm->cpu.ip = 0x275Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x277Du : 0x275Eu; break;
        case 0x275Eu:
            vm->cpu.ip = 0x275Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2761u; break;
        case 0x2761u:
            vm->cpu.ip = 0x2761u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2765u; break;
        case 0x2765u:
            vm->cpu.ip = 0x2765u;
            pr_vm_cbw(vm);
            pc = 0x2766u; break;
        case 0x2766u:
            vm->cpu.ip = 0x2766u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2768u; break;
        case 0x2768u:
            vm->cpu.ip = 0x2768u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x276Au; break;
        case 0x276Au:
            vm->cpu.ip = 0x276Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x276Cu; break;
        case 0x276Cu:
            vm->cpu.ip = 0x276Cu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB0u))));
            pc = 0x2770u; break;
        case 0x2770u:
            vm->cpu.ip = 0x2770u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2773u; break;
        case 0x2773u:
            vm->cpu.ip = 0x2773u;
            pr_vm_cbw(vm);
            pc = 0x2774u; break;
        case 0x2774u:
            vm->cpu.ip = 0x2774u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2777u; break;
        case 0x2777u:
            vm->cpu.ip = 0x2777u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2779u; break;
        case 0x2779u:
            vm->cpu.ip = 0x2779u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x277Du; break;
        case 0x277Du:
            vm->cpu.ip = 0x277Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2781u; break;
        case 0x2781u:
            vm->cpu.ip = 0x2781u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2785u; break;
        case 0x2785u:
            vm->cpu.ip = 0x2785u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2786u; break;
        case 0x2786u:
            vm->cpu.ip = 0x2786u;
            st = pr_vm_call_near(vm, 0x2789u, 0x3FB3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2789u:
            vm->cpu.ip = 0x2789u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x278Cu; break;
        case 0x278Cu:
            vm->cpu.ip = 0x278Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u)));
            pc = 0x2790u; break;
        case 0x2790u:
            vm->cpu.ip = 0x2790u;
            pc = pr_cc_be(&vm->cpu) ? 0x27A5u : 0x2792u; break;
        case 0x2792u:
            vm->cpu.ip = 0x2792u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2796u; break;
        case 0x2796u:
            vm->cpu.ip = 0x2796u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x279Au; break;
        case 0x279Au:
            vm->cpu.ip = 0x279Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x279Bu; break;
        case 0x279Bu:
            vm->cpu.ip = 0x279Bu;
            st = pr_vm_call_near(vm, 0x279Eu, 0x3FB3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x279Eu:
            vm->cpu.ip = 0x279Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x27A1u; break;
        case 0x27A1u:
            vm->cpu.ip = 0x27A1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27A5u; break;
        case 0x27A5u:
            vm->cpu.ip = 0x27A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x27A8u; break;
        case 0x27A8u:
            vm->cpu.ip = 0x27A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x27ACu; break;
        case 0x27ACu:
            vm->cpu.ip = 0x27ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x27AFu; break;
        case 0x27AFu:
            vm->cpu.ip = 0x27AFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27B4u; break;
        case 0x27B4u:
            vm->cpu.ip = 0x27B4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x06u));
            pc = 0x27B8u; break;
        case 0x27B8u:
            vm->cpu.ip = 0x27B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x27BAu; break;
        case 0x27BAu:
            vm->cpu.ip = 0x27BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27BBu; break;
        case 0x27BBu:
            vm->cpu.ip = 0x27BBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x27BCu; break;
        case 0x27BCu:
            vm->cpu.ip = 0x27BCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x27BDu; break;
        case 0x27BDu:
            vm->cpu.ip = 0x27BDu;
            st = pr_vm_call_near(vm, 0x27C0u, 0x2033u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27C0u:
            vm->cpu.ip = 0x27C0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x04u));
            pc = 0x27C4u; break;
        case 0x27C4u:
            vm->cpu.ip = 0x27C4u;
            pc = 0x280Cu; break;
        case 0x27C6u:
            vm->cpu.ip = 0x27C6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x27C8u; break;
        case 0x27C8u:
            vm->cpu.ip = 0x27C8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x280Cu : 0x27CAu; break;
        case 0x27CAu:
            vm->cpu.ip = 0x27CAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x27CDu; break;
        case 0x27CDu:
            vm->cpu.ip = 0x27CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x27D1u; break;
        case 0x27D1u:
            vm->cpu.ip = 0x27D1u;
            pr_vm_cbw(vm);
            pc = 0x27D2u; break;
        case 0x27D2u:
            vm->cpu.ip = 0x27D2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x27D4u; break;
        case 0x27D4u:
            vm->cpu.ip = 0x27D4u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x27D6u; break;
        case 0x27D6u:
            vm->cpu.ip = 0x27D6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x27D8u; break;
        case 0x27D8u:
            vm->cpu.ip = 0x27D8u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB2u))));
            pc = 0x27DCu; break;
        case 0x27DCu:
            vm->cpu.ip = 0x27DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x27DFu; break;
        case 0x27DFu:
            vm->cpu.ip = 0x27DFu;
            pr_vm_cbw(vm);
            pc = 0x27E0u; break;
        case 0x27E0u:
            vm->cpu.ip = 0x27E0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x27E3u; break;
        case 0x27E3u:
            vm->cpu.ip = 0x27E3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x27E5u; break;
        case 0x27E5u:
            vm->cpu.ip = 0x27E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x27E9u; break;
        case 0x27E9u:
            vm->cpu.ip = 0x27E9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x27EBu; break;
        case 0x27EBu:
            vm->cpu.ip = 0x27EBu;
            pc = pr_cc_be(&vm->cpu) ? 0x280Cu : 0x27EDu; break;
        case 0x27EDu:
            vm->cpu.ip = 0x27EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x27F0u; break;
        case 0x27F0u:
            vm->cpu.ip = 0x27F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x27F4u; break;
        case 0x27F4u:
            vm->cpu.ip = 0x27F4u;
            pr_vm_cbw(vm);
            pc = 0x27F5u; break;
        case 0x27F5u:
            vm->cpu.ip = 0x27F5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x27F7u; break;
        case 0x27F7u:
            vm->cpu.ip = 0x27F7u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x27F9u; break;
        case 0x27F9u:
            vm->cpu.ip = 0x27F9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x27FBu; break;
        case 0x27FBu:
            vm->cpu.ip = 0x27FBu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB2u))));
            pc = 0x27FFu; break;
        case 0x27FFu:
            vm->cpu.ip = 0x27FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2802u; break;
        case 0x2802u:
            vm->cpu.ip = 0x2802u;
            pr_vm_cbw(vm);
            pc = 0x2803u; break;
        case 0x2803u:
            vm->cpu.ip = 0x2803u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2806u; break;
        case 0x2806u:
            vm->cpu.ip = 0x2806u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2808u; break;
        case 0x2808u:
            vm->cpu.ip = 0x2808u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x280Cu; break;
        case 0x280Cu:
            vm->cpu.ip = 0x280Cu;
            pc = 0x284Cu; break;
        case 0x280Eu:
            vm->cpu.ip = 0x280Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2811u; break;
        case 0x2811u:
            vm->cpu.ip = 0x2811u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2815u; break;
        case 0x2815u:
            vm->cpu.ip = 0x2815u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2819u; break;
        case 0x2819u:
            vm->cpu.ip = 0x2819u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x281Du; break;
        case 0x281Du:
            vm->cpu.ip = 0x281Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x281Eu; break;
        case 0x281Eu:
            vm->cpu.ip = 0x281Eu;
            st = pr_vm_call_near(vm, 0x2821u, 0x408Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2821u:
            vm->cpu.ip = 0x2821u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2824u; break;
        case 0x2824u:
            vm->cpu.ip = 0x2824u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u)));
            pc = 0x2828u; break;
        case 0x2828u:
            vm->cpu.ip = 0x2828u;
            pc = pr_cc_ae(&vm->cpu) ? 0x283Du : 0x282Au; break;
        case 0x282Au:
            vm->cpu.ip = 0x282Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x282Eu; break;
        case 0x282Eu:
            vm->cpu.ip = 0x282Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2832u; break;
        case 0x2832u:
            vm->cpu.ip = 0x2832u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2833u; break;
        case 0x2833u:
            vm->cpu.ip = 0x2833u;
            st = pr_vm_call_near(vm, 0x2836u, 0x408Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2836u:
            vm->cpu.ip = 0x2836u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2839u; break;
        case 0x2839u:
            vm->cpu.ip = 0x2839u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x283Du; break;
        case 0x283Du:
            vm->cpu.ip = 0x283Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2840u; break;
        case 0x2840u:
            vm->cpu.ip = 0x2840u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x2844u; break;
        case 0x2844u:
            vm->cpu.ip = 0x2844u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2847u; break;
        case 0x2847u:
            vm->cpu.ip = 0x2847u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x284Cu; break;
        case 0x284Cu:
            vm->cpu.ip = 0x284Cu;
            pc = 0x28B4u; break;
        case 0x284Eu:
            vm->cpu.ip = 0x284Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x2851u; break;
        case 0x2851u:
            vm->cpu.ip = 0x2851u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x2853u; break;
        case 0x2853u:
            vm->cpu.ip = 0x2853u;
            pc = pr_cc_e(&vm->cpu) ? 0x2859u : 0x2855u; break;
        case 0x2855u:
            vm->cpu.ip = 0x2855u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2857u; break;
        case 0x2857u:
            vm->cpu.ip = 0x2857u;
            pc = pr_cc_ne(&vm->cpu) ? 0x28B4u : 0x2859u; break;
        case 0x2859u:
            vm->cpu.ip = 0x2859u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x00u));
            pc = 0x285Du; break;
        case 0x285Du:
            vm->cpu.ip = 0x285Du;
            pc = 0x2862u; break;
        case 0x285Fu:
            vm->cpu.ip = 0x285Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2862u; break;
        case 0x2862u:
            vm->cpu.ip = 0x2862u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2865u; break;
        case 0x2865u:
            vm->cpu.ip = 0x2865u;
            pr_vm_cbw(vm);
            pc = 0x2866u; break;
        case 0x2866u:
            vm->cpu.ip = 0x2866u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2868u; break;
        case 0x2868u:
            vm->cpu.ip = 0x2868u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFFAu))));
            pc = 0x286Bu; break;
        case 0x286Bu:
            vm->cpu.ip = 0x286Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x286Eu; break;
        case 0x286Eu:
            vm->cpu.ip = 0x286Eu;
            pr_vm_cbw(vm);
            pc = 0x286Fu; break;
        case 0x286Fu:
            vm->cpu.ip = 0x286Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2873u; break;
        case 0x2873u:
            vm->cpu.ip = 0x2873u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2875u; break;
        case 0x2875u:
            vm->cpu.ip = 0x2875u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x2879u; break;
        case 0x2879u:
            vm->cpu.ip = 0x2879u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x287Du; break;
        case 0x287Du:
            vm->cpu.ip = 0x287Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x285Fu : 0x287Fu; break;
        case 0x287Fu:
            vm->cpu.ip = 0x287Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x2882u; break;
        case 0x2882u:
            vm->cpu.ip = 0x2882u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2886u; break;
        case 0x2886u:
            vm->cpu.ip = 0x2886u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x288Au; break;
        case 0x288Au:
            vm->cpu.ip = 0x288Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x288Du; break;
        case 0x288Du:
            vm->cpu.ip = 0x288Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2891u; break;
        case 0x2891u:
            vm->cpu.ip = 0x2891u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2895u; break;
        case 0x2895u:
            vm->cpu.ip = 0x2895u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2898u; break;
        case 0x2898u:
            vm->cpu.ip = 0x2898u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x289Cu; break;
        case 0x289Cu:
            vm->cpu.ip = 0x289Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x28A0u; break;
        case 0x28A0u:
            vm->cpu.ip = 0x28A0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x28A5u; break;
        case 0x28A5u:
            vm->cpu.ip = 0x28A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x28A9u; break;
        case 0x28A9u:
            vm->cpu.ip = 0x28A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x28ADu; break;
        case 0x28ADu:
            vm->cpu.ip = 0x28ADu;
            st = pr_vm_call_far(vm, 0x28B2u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28B2u:
            vm->cpu.ip = 0x28B2u;
            pc = 0x28EAu; break;
        case 0x28B4u:
            vm->cpu.ip = 0x28B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x28B8u; break;
        case 0x28B8u:
            vm->cpu.ip = 0x28B8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x28BCu; break;
        case 0x28BCu:
            vm->cpu.ip = 0x28BCu;
            st = pr_vm_call_far(vm, 0x28C1u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28C1u:
            vm->cpu.ip = 0x28C1u;
            st = pr_vm_call_far(vm, 0x28C6u, 0x0085u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28C6u:
            vm->cpu.ip = 0x28C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x28C8u; break;
        case 0x28C8u:
            vm->cpu.ip = 0x28C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28C9u; break;
        case 0x28C9u:
            vm->cpu.ip = 0x28C9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x28CAu; break;
        case 0x28CAu:
            vm->cpu.ip = 0x28CAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x28CBu; break;
        case 0x28CBu:
            vm->cpu.ip = 0x28CBu;
            st = pr_vm_call_near(vm, 0x28CEu, 0x2033u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28CEu:
            vm->cpu.ip = 0x28CEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x28D2u; break;
        case 0x28D2u:
            vm->cpu.ip = 0x28D2u;
            pc = pr_cc_e(&vm->cpu) ? 0x28D7u : 0x28D4u; break;
        case 0x28D4u:
            vm->cpu.ip = 0x28D4u;
            pc = 0x2137u; break;
        case 0x28D7u:
            vm->cpu.ip = 0x28D7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x4Bu); }
            pc = 0x28DBu; break;
        case 0x28DBu:
            vm->cpu.ip = 0x28DBu;
            pc = pr_cc_e(&vm->cpu) ? 0x28E0u : 0x28DDu; break;
        case 0x28DDu:
            vm->cpu.ip = 0x28DDu;
            pc = 0x2137u; break;
        case 0x28E0u:
            vm->cpu.ip = 0x28E0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x28E4u; break;
        case 0x28E4u:
            vm->cpu.ip = 0x28E4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0085u), (uint8_t)(0x01u));
            pc = 0x28EAu; break;
        case 0x28EAu:
            vm->cpu.ip = 0x28EAu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x28ECu; break;
        case 0x28ECu:
            vm->cpu.ip = 0x28ECu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x28EDu; break;
        case 0x28EDu:
            vm->cpu.ip = 0x28EDu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_209f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006c_209f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
