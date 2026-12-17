#include "poolrad/batch16c_vm.h"

/* OVL_0077_2156: canonical_seg=0x0077 entry=0x2156 reachable_end=0x2476 (800 code B, 849 bound B) */
pr_vm_status pr_vm_body_ovl_0077_2156(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2156u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2156u:
            vm->cpu.ip = 0x2156u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2157u; break;
        case 0x2157u:
            vm->cpu.ip = 0x2157u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2159u; break;
        case 0x2159u:
            vm->cpu.ip = 0x2159u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0234u));
            pc = 0x215Du; break;
        case 0x215Du:
            vm->cpu.ip = 0x215Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x471Au)));
            pc = 0x2160u; break;
        case 0x2160u:
            vm->cpu.ip = 0x2160u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x471Cu)));
            pc = 0x2164u; break;
        case 0x2164u:
            vm->cpu.ip = 0x2164u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x2167u; break;
        case 0x2167u:
            vm->cpu.ip = 0x2167u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x216Au; break;
        case 0x216Au:
            vm->cpu.ip = 0x216Au;
            st = pr_vm_call_far(vm, 0x216Fu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x216Fu:
            vm->cpu.ip = 0x216Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC3u));
            pc = 0x2173u; break;
        case 0x2173u:
            vm->cpu.ip = 0x2173u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2174u; break;
        case 0x2174u:
            vm->cpu.ip = 0x2174u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2175u; break;
        case 0x2175u:
            vm->cpu.ip = 0x2175u;
            vm->cpu.di = (uint16_t)(0x211Au);
            pc = 0x2178u; break;
        case 0x2178u:
            vm->cpu.ip = 0x2178u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2179u; break;
        case 0x2179u:
            vm->cpu.ip = 0x2179u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x217Au; break;
        case 0x217Au:
            vm->cpu.ip = 0x217Au;
            st = pr_vm_call_far(vm, 0x217Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x217Fu:
            vm->cpu.ip = 0x217Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2181u; break;
        case 0x2181u:
            vm->cpu.ip = 0x2181u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2182u; break;
        case 0x2182u:
            vm->cpu.ip = 0x2182u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x2185u; break;
        case 0x2185u:
            vm->cpu.ip = 0x2185u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2186u; break;
        case 0x2186u:
            vm->cpu.ip = 0x2186u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2187u; break;
        case 0x2187u:
            vm->cpu.ip = 0x2187u;
            st = pr_vm_call_far(vm, 0x218Cu, 0x00BAu, 0x2C48u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x218Cu:
            vm->cpu.ip = 0x218Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x218Fu; break;
        case 0x218Fu:
            vm->cpu.ip = 0x218Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2192u; break;
        case 0x2192u:
            vm->cpu.ip = 0x2192u;
            pc = pr_cc_ne(&vm->cpu) ? 0x219Cu : 0x2194u; break;
        case 0x2194u:
            vm->cpu.ip = 0x2194u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECFu), (uint8_t)(0x01u));
            pc = 0x2199u; break;
        case 0x2199u:
            vm->cpu.ip = 0x2199u;
            pc = 0x2468u; break;
        case 0x219Cu:
            vm->cpu.ip = 0x219Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x219Du; break;
        case 0x219Du:
            vm->cpu.ip = 0x219Du;
            st = pr_vm_call_near(vm, 0x21A0u, 0x004Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21A0u:
            vm->cpu.ip = 0x21A0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21A1u; break;
        case 0x21A1u:
            vm->cpu.ip = 0x21A1u;
            st = pr_vm_call_near(vm, 0x21A4u, 0x050Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21A4u:
            vm->cpu.ip = 0x21A4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x21A7u; break;
        case 0x21A7u:
            vm->cpu.ip = 0x21A7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x21AAu; break;
        case 0x21AAu:
            vm->cpu.ip = 0x21AAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x471Au), (uint16_t)(vm->cpu.ax));
            pc = 0x21ADu; break;
        case 0x21ADu:
            vm->cpu.ip = 0x21ADu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x471Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x21B1u; break;
        case 0x21B1u:
            vm->cpu.ip = 0x21B1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x21B3u; break;
        case 0x21B3u:
            vm->cpu.ip = 0x21B3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x21B6u; break;
        case 0x21B6u:
            vm->cpu.ip = 0x21B6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x21B9u; break;
        case 0x21B9u:
            vm->cpu.ip = 0x21B9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x21BBu; break;
        case 0x21BBu:
            vm->cpu.ip = 0x21BBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x21BEu; break;
        case 0x21BEu:
            vm->cpu.ip = 0x21BEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x21C1u; break;
        case 0x21C1u:
            vm->cpu.ip = 0x21C1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x21C3u; break;
        case 0x21C3u:
            vm->cpu.ip = 0x21C3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x21C6u; break;
        case 0x21C6u:
            vm->cpu.ip = 0x21C6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x21C9u; break;
        case 0x21C9u:
            vm->cpu.ip = 0x21C9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x21D2u; break;
        case 0x21D2u:
            vm->cpu.ip = 0x21D2u;
            pc = 0x21D7u; break;
        case 0x21D4u:
            vm->cpu.ip = 0x21D4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21D7u; break;
        case 0x21D7u:
            vm->cpu.ip = 0x21D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x21DAu; break;
        case 0x21DAu:
            vm->cpu.ip = 0x21DAu;
            pr_vm_cbw(vm);
            pc = 0x21DBu; break;
        case 0x21DBu:
            vm->cpu.ip = 0x21DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x21DDu; break;
        case 0x21DDu:
            vm->cpu.ip = 0x21DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x21E1u; break;
        case 0x21E1u:
            vm->cpu.ip = 0x21E1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x21E3u; break;
        case 0x21E3u:
            vm->cpu.ip = 0x21E3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0088u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x21E9u; break;
        case 0x21E9u:
            vm->cpu.ip = 0x21E9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21EEu : 0x21EBu; break;
        case 0x21EBu:
            vm->cpu.ip = 0x21EBu;
            pc = 0x2309u; break;
        case 0x21EEu:
            vm->cpu.ip = 0x21EEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x21F1u; break;
        case 0x21F1u:
            vm->cpu.ip = 0x21F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x21F4u; break;
        case 0x21F4u:
            vm->cpu.ip = 0x21F4u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x21F7u; break;
        case 0x21F7u:
            vm->cpu.ip = 0x21F7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2217u : 0x21F9u; break;
        case 0x21F9u:
            vm->cpu.ip = 0x21F9u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x21FCu; break;
        case 0x21FCu:
            vm->cpu.ip = 0x21FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21FDu; break;
        case 0x21FDu:
            vm->cpu.ip = 0x21FDu;
            st = pr_vm_call_far(vm, 0x2202u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2202u:
            vm->cpu.ip = 0x2202u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x2205u; break;
        case 0x2205u:
            vm->cpu.ip = 0x2205u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x2208u; break;
        case 0x2208u:
            vm->cpu.ip = 0x2208u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x220Bu; break;
        case 0x220Bu:
            vm->cpu.ip = 0x220Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x220Du; break;
        case 0x220Du:
            vm->cpu.ip = 0x220Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x2211u; break;
        case 0x2211u:
            vm->cpu.ip = 0x2211u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x2215u; break;
        case 0x2215u:
            vm->cpu.ip = 0x2215u;
            pc = 0x2243u; break;
        case 0x2217u:
            vm->cpu.ip = 0x2217u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x221Au; break;
        case 0x221Au:
            vm->cpu.ip = 0x221Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x221Du; break;
        case 0x221Du:
            vm->cpu.ip = 0x221Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x2220u; break;
        case 0x2220u:
            vm->cpu.ip = 0x2220u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x2223u; break;
        case 0x2223u:
            vm->cpu.ip = 0x2223u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x2226u; break;
        case 0x2226u:
            vm->cpu.ip = 0x2226u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2227u; break;
        case 0x2227u:
            vm->cpu.ip = 0x2227u;
            st = pr_vm_call_far(vm, 0x222Cu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x222Cu:
            vm->cpu.ip = 0x222Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x222Fu; break;
        case 0x222Fu:
            vm->cpu.ip = 0x222Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x2232u; break;
        case 0x2232u:
            vm->cpu.ip = 0x2232u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2235u; break;
        case 0x2235u:
            vm->cpu.ip = 0x2235u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2238u; break;
        case 0x2238u:
            vm->cpu.ip = 0x2238u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x223Bu; break;
        case 0x223Bu:
            vm->cpu.ip = 0x223Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x223Fu; break;
        case 0x223Fu:
            vm->cpu.ip = 0x223Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x2243u; break;
        case 0x2243u:
            vm->cpu.ip = 0x2243u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2246u; break;
        case 0x2246u:
            vm->cpu.ip = 0x2246u;
            pr_vm_cbw(vm);
            pc = 0x2247u; break;
        case 0x2247u:
            vm->cpu.ip = 0x2247u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2249u; break;
        case 0x2249u:
            vm->cpu.ip = 0x2249u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x224Du; break;
        case 0x224Du:
            vm->cpu.ip = 0x224Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x224Fu; break;
        case 0x224Fu:
            vm->cpu.ip = 0x224Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x2254u; break;
        case 0x2254u:
            vm->cpu.ip = 0x2254u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2256u; break;
        case 0x2256u:
            vm->cpu.ip = 0x2256u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2257u; break;
        case 0x2257u:
            vm->cpu.ip = 0x2257u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2258u; break;
        case 0x2258u:
            vm->cpu.ip = 0x2258u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x225Au; break;
        case 0x225Au:
            vm->cpu.ip = 0x225Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x225Bu; break;
        case 0x225Bu:
            vm->cpu.ip = 0x225Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD8u));
            pc = 0x225Eu; break;
        case 0x225Eu:
            vm->cpu.ip = 0x225Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x225Fu; break;
        case 0x225Fu:
            vm->cpu.ip = 0x225Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2260u; break;
        case 0x2260u:
            vm->cpu.ip = 0x2260u;
            vm->cpu.ax = (uint16_t)(0x000Fu);
            pc = 0x2263u; break;
        case 0x2263u:
            vm->cpu.ip = 0x2263u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2264u; break;
        case 0x2264u:
            vm->cpu.ip = 0x2264u;
            st = pr_vm_call_far(vm, 0x2269u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2269u:
            vm->cpu.ip = 0x2269u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x226Cu; break;
        case 0x226Cu:
            vm->cpu.ip = 0x226Cu;
            pr_vm_cbw(vm);
            pc = 0x226Du; break;
        case 0x226Du:
            vm->cpu.ip = 0x226Du;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x2270u; break;
        case 0x2270u:
            vm->cpu.ip = 0x2270u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2272u; break;
        case 0x2272u:
            vm->cpu.ip = 0x2272u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2274u; break;
        case 0x2274u:
            vm->cpu.ip = 0x2274u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0FFAu))));
            pc = 0x2278u; break;
        case 0x2278u:
            vm->cpu.ip = 0x2278u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x227Au; break;
        case 0x227Au:
            vm->cpu.ip = 0x227Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x227Cu; break;
        case 0x227Cu:
            vm->cpu.ip = 0x227Cu;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x227Fu; break;
        case 0x227Fu:
            vm->cpu.ip = 0x227Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2281u; break;
        case 0x2281u:
            vm->cpu.ip = 0x2281u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2284u; break;
        case 0x2284u:
            vm->cpu.ip = 0x2284u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x00u));
            pc = 0x2288u; break;
        case 0x2288u:
            vm->cpu.ip = 0x2288u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x228Bu; break;
        case 0x228Bu:
            vm->cpu.ip = 0x228Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x228Eu; break;
        case 0x228Eu:
            vm->cpu.ip = 0x228Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x2291u; break;
        case 0x2291u:
            vm->cpu.ip = 0x2291u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2295u; break;
        case 0x2295u:
            vm->cpu.ip = 0x2295u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2297u; break;
        case 0x2297u:
            vm->cpu.ip = 0x2297u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECCu)));
            pc = 0x229Bu; break;
        case 0x229Bu:
            vm->cpu.ip = 0x229Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x22B9u : 0x229Du; break;
        case 0x229Du:
            vm->cpu.ip = 0x229Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x22A0u; break;
        case 0x22A0u:
            vm->cpu.ip = 0x22A0u;
            pc = 0x22A5u; break;
        case 0x22A2u:
            vm->cpu.ip = 0x22A2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x22A5u; break;
        case 0x22A5u:
            vm->cpu.ip = 0x22A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x22A8u; break;
        case 0x22A8u:
            vm->cpu.ip = 0x22A8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x22AAu; break;
        case 0x22AAu:
            vm->cpu.ip = 0x22AAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x22ACu; break;
        case 0x22ACu:
            vm->cpu.ip = 0x22ACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFD3u), (uint8_t)(0x20u));
            pc = 0x22B0u; break;
        case 0x22B0u:
            vm->cpu.ip = 0x22B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x22B3u; break;
        case 0x22B3u:
            vm->cpu.ip = 0x22B3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECCu)));
            pc = 0x22B7u; break;
        case 0x22B7u:
            vm->cpu.ip = 0x22B7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x22A2u : 0x22B9u; break;
        case 0x22B9u:
            vm->cpu.ip = 0x22B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDCDu));
            pc = 0x22BDu; break;
        case 0x22BDu:
            vm->cpu.ip = 0x22BDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x22BEu; break;
        case 0x22BEu:
            vm->cpu.ip = 0x22BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22BFu; break;
        case 0x22BFu:
            vm->cpu.ip = 0x22BFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x22C2u; break;
        case 0x22C2u:
            vm->cpu.ip = 0x22C2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x22C3u; break;
        case 0x22C3u:
            vm->cpu.ip = 0x22C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22C4u; break;
        case 0x22C4u:
            vm->cpu.ip = 0x22C4u;
            st = pr_vm_call_far(vm, 0x22C9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22C9u:
            vm->cpu.ip = 0x22C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x22CCu; break;
        case 0x22CCu:
            vm->cpu.ip = 0x22CCu;
            pr_vm_cbw(vm);
            pc = 0x22CDu; break;
        case 0x22CDu:
            vm->cpu.ip = 0x22CDu;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x22D0u; break;
        case 0x22D0u:
            vm->cpu.ip = 0x22D0u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x22D2u; break;
        case 0x22D2u:
            vm->cpu.ip = 0x22D2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x22D4u; break;
        case 0x22D4u:
            vm->cpu.ip = 0x22D4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0FFAu));
            pc = 0x22D8u; break;
        case 0x22D8u:
            vm->cpu.ip = 0x22D8u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x22D9u; break;
        case 0x22D9u:
            vm->cpu.ip = 0x22D9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22DAu; break;
        case 0x22DAu:
            vm->cpu.ip = 0x22DAu;
            st = pr_vm_call_far(vm, 0x22DFu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22DFu:
            vm->cpu.ip = 0x22DFu;
            vm->cpu.di = (uint16_t)(0x2124u);
            pc = 0x22E2u; break;
        case 0x22E2u:
            vm->cpu.ip = 0x22E2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x22E3u; break;
        case 0x22E3u:
            vm->cpu.ip = 0x22E3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22E4u; break;
        case 0x22E4u:
            vm->cpu.ip = 0x22E4u;
            st = pr_vm_call_far(vm, 0x22E9u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22E9u:
            vm->cpu.ip = 0x22E9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD8u));
            pc = 0x22ECu; break;
        case 0x22ECu:
            vm->cpu.ip = 0x22ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x22EDu; break;
        case 0x22EDu:
            vm->cpu.ip = 0x22EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22EEu; break;
        case 0x22EEu:
            vm->cpu.ip = 0x22EEu;
            st = pr_vm_call_far(vm, 0x22F3u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22F3u:
            vm->cpu.ip = 0x22F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x22F6u; break;
        case 0x22F6u:
            vm->cpu.ip = 0x22F6u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x22F7u; break;
        case 0x22F7u:
            vm->cpu.ip = 0x22F7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22F8u; break;
        case 0x22F8u:
            vm->cpu.ip = 0x22F8u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x22FBu; break;
        case 0x22FBu:
            vm->cpu.ip = 0x22FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22FCu; break;
        case 0x22FCu:
            vm->cpu.ip = 0x22FCu;
            st = pr_vm_call_far(vm, 0x2301u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2301u:
            vm->cpu.ip = 0x2301u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2304u; break;
        case 0x2304u:
            vm->cpu.ip = 0x2304u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x00u));
            pc = 0x2309u; break;
        case 0x2309u:
            vm->cpu.ip = 0x2309u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x230Du; break;
        case 0x230Du:
            vm->cpu.ip = 0x230Du;
            pc = pr_cc_e(&vm->cpu) ? 0x2312u : 0x230Fu; break;
        case 0x230Fu:
            vm->cpu.ip = 0x230Fu;
            pc = 0x21D4u; break;
        case 0x2312u:
            vm->cpu.ip = 0x2312u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2315u; break;
        case 0x2315u:
            vm->cpu.ip = 0x2315u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2318u; break;
        case 0x2318u:
            vm->cpu.ip = 0x2318u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x231Bu; break;
        case 0x231Bu:
            vm->cpu.ip = 0x231Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x231Eu; break;
        case 0x231Eu:
            vm->cpu.ip = 0x231Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2320u; break;
        case 0x2320u:
            vm->cpu.ip = 0x2320u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x2323u; break;
        case 0x2323u:
            vm->cpu.ip = 0x2323u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECDu), (uint8_t)(0x01u));
            pc = 0x2328u; break;
        case 0x2328u:
            vm->cpu.ip = 0x2328u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEB9u));
            pc = 0x232Cu; break;
        case 0x232Cu:
            vm->cpu.ip = 0x232Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x232Du; break;
        case 0x232Du:
            vm->cpu.ip = 0x232Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x232Eu; break;
        case 0x232Eu:
            vm->cpu.ip = 0x232Eu;
            vm->cpu.di = (uint16_t)(0x2126u);
            pc = 0x2331u; break;
        case 0x2331u:
            vm->cpu.ip = 0x2331u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2332u; break;
        case 0x2332u:
            vm->cpu.ip = 0x2332u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2333u; break;
        case 0x2333u:
            vm->cpu.ip = 0x2333u;
            st = pr_vm_call_far(vm, 0x2338u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2338u:
            vm->cpu.ip = 0x2338u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEB8u));
            pc = 0x233Cu; break;
        case 0x233Cu:
            vm->cpu.ip = 0x233Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x233Du; break;
        case 0x233Du:
            vm->cpu.ip = 0x233Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x233Eu; break;
        case 0x233Eu:
            vm->cpu.ip = 0x233Eu;
            vm->cpu.di = (uint16_t)(0x213Au);
            pc = 0x2341u; break;
        case 0x2341u:
            vm->cpu.ip = 0x2341u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2342u; break;
        case 0x2342u:
            vm->cpu.ip = 0x2342u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2343u; break;
        case 0x2343u:
            vm->cpu.ip = 0x2343u;
            st = pr_vm_call_far(vm, 0x2348u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2348u:
            vm->cpu.ip = 0x2348u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x234Au; break;
        case 0x234Au:
            vm->cpu.ip = 0x234Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x234Bu; break;
        case 0x234Bu:
            vm->cpu.ip = 0x234Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x234Du; break;
        case 0x234Du:
            vm->cpu.ip = 0x234Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x234Eu; break;
        case 0x234Eu:
            vm->cpu.ip = 0x234Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x2350u; break;
        case 0x2350u:
            vm->cpu.ip = 0x2350u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2351u; break;
        case 0x2351u:
            vm->cpu.ip = 0x2351u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x2353u; break;
        case 0x2353u:
            vm->cpu.ip = 0x2353u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2354u; break;
        case 0x2354u:
            vm->cpu.ip = 0x2354u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x2356u; break;
        case 0x2356u:
            vm->cpu.ip = 0x2356u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2357u; break;
        case 0x2357u:
            vm->cpu.ip = 0x2357u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x2359u; break;
        case 0x2359u:
            vm->cpu.ip = 0x2359u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x235Au; break;
        case 0x235Au:
            vm->cpu.ip = 0x235Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x235Cu; break;
        case 0x235Cu:
            vm->cpu.ip = 0x235Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x235Du; break;
        case 0x235Du:
            vm->cpu.ip = 0x235Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2360u; break;
        case 0x2360u:
            vm->cpu.ip = 0x2360u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2363u; break;
        case 0x2363u:
            vm->cpu.ip = 0x2363u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2365u; break;
        case 0x2365u:
            vm->cpu.ip = 0x2365u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2366u; break;
        case 0x2366u:
            vm->cpu.ip = 0x2366u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECDu));
            pc = 0x236Au; break;
        case 0x236Au:
            vm->cpu.ip = 0x236Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x236Bu; break;
        case 0x236Bu:
            vm->cpu.ip = 0x236Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x236Cu; break;
        case 0x236Cu:
            vm->cpu.ip = 0x236Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x236Fu; break;
        case 0x236Fu:
            vm->cpu.ip = 0x236Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2370u; break;
        case 0x2370u:
            vm->cpu.ip = 0x2370u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2371u; break;
        case 0x2371u:
            vm->cpu.ip = 0x2371u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x2374u; break;
        case 0x2374u:
            vm->cpu.ip = 0x2374u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2375u; break;
        case 0x2375u:
            vm->cpu.ip = 0x2375u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2376u; break;
        case 0x2376u:
            vm->cpu.ip = 0x2376u;
            st = pr_vm_call_far(vm, 0x237Bu, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x237Bu:
            vm->cpu.ip = 0x237Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED2u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x237Fu; break;
        case 0x237Fu:
            vm->cpu.ip = 0x237Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2382u; break;
        case 0x2382u:
            vm->cpu.ip = 0x2382u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x2385u; break;
        case 0x2385u:
            vm->cpu.ip = 0x2385u;
            pc = pr_cc_ne(&vm->cpu) ? 0x238Fu : 0x2387u; break;
        case 0x2387u:
            vm->cpu.ip = 0x2387u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECEu), (uint8_t)(0x01u));
            pc = 0x238Cu; break;
        case 0x238Cu:
            vm->cpu.ip = 0x238Cu;
            pc = 0x244Cu; break;
        case 0x238Fu:
            vm->cpu.ip = 0x238Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED3u), (uint8_t)(0x00u));
            pc = 0x2394u; break;
        case 0x2394u:
            vm->cpu.ip = 0x2394u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2397u; break;
        case 0x2397u:
            vm->cpu.ip = 0x2397u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2398u; break;
        case 0x2398u:
            vm->cpu.ip = 0x2398u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2399u; break;
        case 0x2399u:
            vm->cpu.ip = 0x2399u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED3u));
            pc = 0x239Du; break;
        case 0x239Du:
            vm->cpu.ip = 0x239Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x239Eu; break;
        case 0x239Eu:
            vm->cpu.ip = 0x239Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x239Fu; break;
        case 0x239Fu:
            vm->cpu.ip = 0x239Fu;
            st = pr_vm_call_far(vm, 0x23A4u, 0x008Fu, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23A4u:
            vm->cpu.ip = 0x23A4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x23A7u; break;
        case 0x23A7u:
            vm->cpu.ip = 0x23A7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDCDu));
            pc = 0x23ABu; break;
        case 0x23ABu:
            vm->cpu.ip = 0x23ABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x23ACu; break;
        case 0x23ACu:
            vm->cpu.ip = 0x23ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23ADu; break;
        case 0x23ADu:
            vm->cpu.ip = 0x23ADu;
            vm->cpu.di = (uint16_t)(0x213Bu);
            pc = 0x23B0u; break;
        case 0x23B0u:
            vm->cpu.ip = 0x23B0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x23B1u; break;
        case 0x23B1u:
            vm->cpu.ip = 0x23B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23B2u; break;
        case 0x23B2u:
            vm->cpu.ip = 0x23B2u;
            st = pr_vm_call_far(vm, 0x23B7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23B7u:
            vm->cpu.ip = 0x23B7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED3u));
            pc = 0x23BBu; break;
        case 0x23BBu:
            vm->cpu.ip = 0x23BBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x23BCu; break;
        case 0x23BCu:
            vm->cpu.ip = 0x23BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23BDu; break;
        case 0x23BDu:
            vm->cpu.ip = 0x23BDu;
            st = pr_vm_call_far(vm, 0x23C2u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23C2u:
            vm->cpu.ip = 0x23C2u;
            vm->cpu.di = (uint16_t)(0x2145u);
            pc = 0x23C5u; break;
        case 0x23C5u:
            vm->cpu.ip = 0x23C5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x23C6u; break;
        case 0x23C6u:
            vm->cpu.ip = 0x23C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23C7u; break;
        case 0x23C7u:
            vm->cpu.ip = 0x23C7u;
            st = pr_vm_call_far(vm, 0x23CCu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23CCu:
            vm->cpu.ip = 0x23CCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED3u));
            pc = 0x23D0u; break;
        case 0x23D0u:
            vm->cpu.ip = 0x23D0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x23D1u; break;
        case 0x23D1u:
            vm->cpu.ip = 0x23D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23D2u; break;
        case 0x23D2u:
            vm->cpu.ip = 0x23D2u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x23D5u; break;
        case 0x23D5u:
            vm->cpu.ip = 0x23D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23D6u; break;
        case 0x23D6u:
            vm->cpu.ip = 0x23D6u;
            st = pr_vm_call_far(vm, 0x23DBu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23DBu:
            vm->cpu.ip = 0x23DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x23DEu; break;
        case 0x23DEu:
            vm->cpu.ip = 0x23DEu;
            pr_vm_cbw(vm);
            pc = 0x23DFu; break;
        case 0x23DFu:
            vm->cpu.ip = 0x23DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x23E1u; break;
        case 0x23E1u:
            vm->cpu.ip = 0x23E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x23E5u; break;
        case 0x23E5u:
            vm->cpu.ip = 0x23E5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x23E7u; break;
        case 0x23E7u:
            vm->cpu.ip = 0x23E7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x23ECu; break;
        case 0x23ECu:
            vm->cpu.ip = 0x23ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED3u));
            pc = 0x23F0u; break;
        case 0x23F0u:
            vm->cpu.ip = 0x23F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x23F1u; break;
        case 0x23F1u:
            vm->cpu.ip = 0x23F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23F2u; break;
        case 0x23F2u:
            vm->cpu.ip = 0x23F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x23F4u; break;
        case 0x23F4u:
            vm->cpu.ip = 0x23F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23F5u; break;
        case 0x23F5u:
            vm->cpu.ip = 0x23F5u;
            st = pr_vm_call_far(vm, 0x23FAu, 0x008Fu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23FAu:
            vm->cpu.ip = 0x23FAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED0u), (uint16_t)(vm->cpu.ax));
            pc = 0x23FEu; break;
        case 0x23FEu:
            vm->cpu.ip = 0x23FEu;
            vm->cpu.di = (uint16_t)(0x5D92u);
            pc = 0x2401u; break;
        case 0x2401u:
            vm->cpu.ip = 0x2401u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2402u; break;
        case 0x2402u:
            vm->cpu.ip = 0x2402u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2403u; break;
        case 0x2403u:
            vm->cpu.ip = 0x2403u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x2406u; break;
        case 0x2406u:
            vm->cpu.ip = 0x2406u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2407u; break;
        case 0x2407u:
            vm->cpu.ip = 0x2407u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2408u; break;
        case 0x2408u:
            vm->cpu.ip = 0x2408u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED0u)));
            pc = 0x240Cu; break;
        case 0x240Cu:
            vm->cpu.ip = 0x240Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x240Fu; break;
        case 0x240Fu:
            vm->cpu.ip = 0x240Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2410u; break;
        case 0x2410u:
            vm->cpu.ip = 0x2410u;
            st = pr_vm_call_far(vm, 0x2415u, 0x008Fu, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2415u:
            vm->cpu.ip = 0x2415u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECEu), (uint8_t)(0x01u));
            pc = 0x241Au; break;
        case 0x241Au:
            vm->cpu.ip = 0x241Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECFu), (uint8_t)(0x01u));
            pc = 0x241Fu; break;
        case 0x241Fu:
            vm->cpu.ip = 0x241Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x2423u; break;
        case 0x2423u:
            vm->cpu.ip = 0x2423u;
            pc = 0x2428u; break;
        case 0x2425u:
            vm->cpu.ip = 0x2425u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2428u; break;
        case 0x2428u:
            vm->cpu.ip = 0x2428u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x242Bu; break;
        case 0x242Bu:
            vm->cpu.ip = 0x242Bu;
            pr_vm_cbw(vm);
            pc = 0x242Cu; break;
        case 0x242Cu:
            vm->cpu.ip = 0x242Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x242Eu; break;
        case 0x242Eu:
            vm->cpu.ip = 0x242Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2432u; break;
        case 0x2432u:
            vm->cpu.ip = 0x2432u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2434u; break;
        case 0x2434u:
            vm->cpu.ip = 0x2434u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0088u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x243Au; break;
        case 0x243Au:
            vm->cpu.ip = 0x243Au;
            pc = pr_cc_be(&vm->cpu) ? 0x2446u : 0x243Cu; break;
        case 0x243Cu:
            vm->cpu.ip = 0x243Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECFu), (uint8_t)(0x00u));
            pc = 0x2441u; break;
        case 0x2441u:
            vm->cpu.ip = 0x2441u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFECEu), (uint8_t)(0x00u));
            pc = 0x2446u; break;
        case 0x2446u:
            vm->cpu.ip = 0x2446u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x244Au; break;
        case 0x244Au:
            vm->cpu.ip = 0x244Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2425u : 0x244Cu; break;
        case 0x244Cu:
            vm->cpu.ip = 0x244Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x244Fu; break;
        case 0x244Fu:
            vm->cpu.ip = 0x244Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x2452u; break;
        case 0x2452u:
            vm->cpu.ip = 0x2452u;
            pc = pr_cc_e(&vm->cpu) ? 0x245Eu : 0x2454u; break;
        case 0x2454u:
            vm->cpu.ip = 0x2454u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x2457u; break;
        case 0x2457u:
            vm->cpu.ip = 0x2457u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2458u; break;
        case 0x2458u:
            vm->cpu.ip = 0x2458u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2459u; break;
        case 0x2459u:
            vm->cpu.ip = 0x2459u;
            st = pr_vm_call_far(vm, 0x245Eu, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x245Eu:
            vm->cpu.ip = 0x245Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFECEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2463u; break;
        case 0x2463u:
            vm->cpu.ip = 0x2463u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2468u : 0x2465u; break;
        case 0x2465u:
            vm->cpu.ip = 0x2465u;
            pc = 0x21A0u; break;
        case 0x2468u:
            vm->cpu.ip = 0x2468u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFECFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x246Du; break;
        case 0x246Du:
            vm->cpu.ip = 0x246Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x2472u : 0x246Fu; break;
        case 0x246Fu:
            vm->cpu.ip = 0x246Fu;
            pc = 0x215Du; break;
        case 0x2472u:
            vm->cpu.ip = 0x2472u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2474u; break;
        case 0x2474u:
            vm->cpu.ip = 0x2474u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2475u; break;
        case 0x2475u:
            vm->cpu.ip = 0x2475u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_2156(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0077_2156(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
