#include "poolrad/batch16b_vm.h"

/* OVL_0038_2122: canonical_seg=0x0038 entry=0x2122 reachable_end=0x23A4 (642 code B, 642 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2122(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2122u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2122u:
            vm->cpu.ip = 0x2122u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2123u; break;
        case 0x2123u:
            vm->cpu.ip = 0x2123u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2125u; break;
        case 0x2125u:
            vm->cpu.ip = 0x2125u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0136u));
            pc = 0x2129u; break;
        case 0x2129u:
            vm->cpu.ip = 0x2129u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x212Du; break;
        case 0x212Du:
            vm->cpu.ip = 0x212Du;
            pc = pr_cc_be(&vm->cpu) ? 0x2158u : 0x212Fu; break;
        case 0x212Fu:
            vm->cpu.ip = 0x212Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECAu));
            pc = 0x2133u; break;
        case 0x2133u:
            vm->cpu.ip = 0x2133u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2134u; break;
        case 0x2134u:
            vm->cpu.ip = 0x2134u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2135u; break;
        case 0x2135u:
            vm->cpu.ip = 0x2135u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x2138u; break;
        case 0x2138u:
            vm->cpu.ip = 0x2138u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2139u; break;
        case 0x2139u:
            vm->cpu.ip = 0x2139u;
            st = pr_vm_call_far(vm, 0x213Eu, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x213Eu:
            vm->cpu.ip = 0x213Eu;
            vm->cpu.di = (uint16_t)(0x20DFu);
            pc = 0x2141u; break;
        case 0x2141u:
            vm->cpu.ip = 0x2141u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2142u; break;
        case 0x2142u:
            vm->cpu.ip = 0x2142u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2143u; break;
        case 0x2143u:
            vm->cpu.ip = 0x2143u;
            st = pr_vm_call_far(vm, 0x2148u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2148u:
            vm->cpu.ip = 0x2148u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x214Bu; break;
        case 0x214Bu:
            vm->cpu.ip = 0x214Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x214Cu; break;
        case 0x214Cu:
            vm->cpu.ip = 0x214Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x214Du; break;
        case 0x214Du:
            vm->cpu.ip = 0x214Du;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2150u; break;
        case 0x2150u:
            vm->cpu.ip = 0x2150u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2151u; break;
        case 0x2151u:
            vm->cpu.ip = 0x2151u;
            st = pr_vm_call_far(vm, 0x2156u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2156u:
            vm->cpu.ip = 0x2156u;
            pc = 0x216Bu; break;
        case 0x2158u:
            vm->cpu.ip = 0x2158u;
            vm->cpu.di = (uint16_t)(0x20E7u);
            pc = 0x215Bu; break;
        case 0x215Bu:
            vm->cpu.ip = 0x215Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x215Cu; break;
        case 0x215Cu:
            vm->cpu.ip = 0x215Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x215Du; break;
        case 0x215Du:
            vm->cpu.ip = 0x215Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x2160u; break;
        case 0x2160u:
            vm->cpu.ip = 0x2160u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2161u; break;
        case 0x2161u:
            vm->cpu.ip = 0x2161u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2162u; break;
        case 0x2162u:
            vm->cpu.ip = 0x2162u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2165u; break;
        case 0x2165u:
            vm->cpu.ip = 0x2165u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2166u; break;
        case 0x2166u:
            vm->cpu.ip = 0x2166u;
            st = pr_vm_call_far(vm, 0x216Bu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x216Bu:
            vm->cpu.ip = 0x216Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x216Eu; break;
        case 0x216Eu:
            vm->cpu.ip = 0x216Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2171u; break;
        case 0x2171u:
            vm->cpu.ip = 0x2171u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECAu));
            pc = 0x2175u; break;
        case 0x2175u:
            vm->cpu.ip = 0x2175u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2176u; break;
        case 0x2176u:
            vm->cpu.ip = 0x2176u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2177u; break;
        case 0x2177u:
            vm->cpu.ip = 0x2177u;
            vm->cpu.di = (uint16_t)(0x20EFu);
            pc = 0x217Au; break;
        case 0x217Au:
            vm->cpu.ip = 0x217Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x217Bu; break;
        case 0x217Bu:
            vm->cpu.ip = 0x217Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x217Cu; break;
        case 0x217Cu:
            vm->cpu.ip = 0x217Cu;
            st = pr_vm_call_far(vm, 0x2181u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2181u:
            vm->cpu.ip = 0x2181u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x2184u; break;
        case 0x2184u:
            vm->cpu.ip = 0x2184u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2185u; break;
        case 0x2185u:
            vm->cpu.ip = 0x2185u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2186u; break;
        case 0x2186u:
            vm->cpu.ip = 0x2186u;
            st = pr_vm_call_far(vm, 0x218Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x218Bu:
            vm->cpu.ip = 0x218Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x218Du; break;
        case 0x218Du:
            vm->cpu.ip = 0x218Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x218Eu; break;
        case 0x218Eu:
            vm->cpu.ip = 0x218Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2190u; break;
        case 0x2190u:
            vm->cpu.ip = 0x2190u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2191u; break;
        case 0x2191u:
            vm->cpu.ip = 0x2191u;
            st = pr_vm_call_far(vm, 0x2196u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2196u:
            vm->cpu.ip = 0x2196u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2199u; break;
        case 0x2199u:
            vm->cpu.ip = 0x2199u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x219Fu; break;
        case 0x219Fu:
            vm->cpu.ip = 0x219Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x21C8u : 0x21A1u; break;
        case 0x21A1u:
            vm->cpu.ip = 0x21A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x21A4u; break;
        case 0x21A4u:
            vm->cpu.ip = 0x21A4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x21A7u; break;
        case 0x21A7u:
            vm->cpu.ip = 0x21A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x21A9u; break;
        case 0x21A9u:
            vm->cpu.ip = 0x21A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21AAu; break;
        case 0x21AAu:
            vm->cpu.ip = 0x21AAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBAu));
            pc = 0x21ADu; break;
        case 0x21ADu:
            vm->cpu.ip = 0x21ADu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21AEu; break;
        case 0x21AEu:
            vm->cpu.ip = 0x21AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21AFu; break;
        case 0x21AFu:
            vm->cpu.ip = 0x21AFu;
            vm->cpu.di = (uint16_t)(0x20FBu);
            pc = 0x21B2u; break;
        case 0x21B2u:
            vm->cpu.ip = 0x21B2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21B3u; break;
        case 0x21B3u:
            vm->cpu.ip = 0x21B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21B4u; break;
        case 0x21B4u:
            vm->cpu.ip = 0x21B4u;
            st = pr_vm_call_far(vm, 0x21B9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21B9u:
            vm->cpu.ip = 0x21B9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21BAu; break;
        case 0x21BAu:
            vm->cpu.ip = 0x21BAu;
            st = pr_vm_call_near(vm, 0x21BDu, 0x0058u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21BDu:
            vm->cpu.ip = 0x21BDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x21C0u; break;
        case 0x21C0u:
            vm->cpu.ip = 0x21C0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(0x00u));
            pc = 0x21C5u; break;
        case 0x21C5u:
            vm->cpu.ip = 0x21C5u;
            pc = 0x239Eu; break;
        case 0x21C8u:
            vm->cpu.ip = 0x21C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x21D0u; break;
        case 0x21D0u:
            vm->cpu.ip = 0x21D0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u)));
            pc = 0x21D3u; break;
        case 0x21D3u:
            vm->cpu.ip = 0x21D3u;
            pc = pr_cc_be(&vm->cpu) ? 0x21D8u : 0x21D5u; break;
        case 0x21D5u:
            vm->cpu.ip = 0x21D5u;
            pc = 0x239Eu; break;
        case 0x21D8u:
            vm->cpu.ip = 0x21D8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x21DBu; break;
        case 0x21DBu:
            vm->cpu.ip = 0x21DBu;
            pc = 0x21E0u; break;
        case 0x21DDu:
            vm->cpu.ip = 0x21DDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21E0u; break;
        case 0x21E0u:
            vm->cpu.ip = 0x21E0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x21E3u; break;
        case 0x21E3u:
            vm->cpu.ip = 0x21E3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x21E9u; break;
        case 0x21E9u:
            vm->cpu.ip = 0x21E9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21EEu : 0x21EBu; break;
        case 0x21EBu:
            vm->cpu.ip = 0x21EBu;
            pc = 0x2393u; break;
        case 0x21EEu:
            vm->cpu.ip = 0x21EEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x21F1u; break;
        case 0x21F1u:
            vm->cpu.ip = 0x21F1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0074u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21F5u; break;
        case 0x21F5u:
            vm->cpu.ip = 0x21F5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint8_t)(0x00u));
            pc = 0x21F9u; break;
        case 0x21F9u:
            vm->cpu.ip = 0x21F9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCEu), (uint8_t)(0x00u));
            pc = 0x21FDu; break;
        case 0x21FDu:
            vm->cpu.ip = 0x21FDu;
            pc = 0x2202u; break;
        case 0x21FFu:
            vm->cpu.ip = 0x21FFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2202u; break;
        case 0x2202u:
            vm->cpu.ip = 0x2202u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCEu))));
            pc = 0x2205u; break;
        case 0x2205u:
            vm->cpu.ip = 0x2205u;
            pr_vm_cbw(vm);
            pc = 0x2206u; break;
        case 0x2206u:
            vm->cpu.ip = 0x2206u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2209u; break;
        case 0x2209u:
            vm->cpu.ip = 0x2209u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x220Bu; break;
        case 0x220Bu:
            vm->cpu.ip = 0x220Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x2210u; break;
        case 0x2210u:
            vm->cpu.ip = 0x2210u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCCu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2213u; break;
        case 0x2213u:
            vm->cpu.ip = 0x2213u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2217u; break;
        case 0x2217u:
            vm->cpu.ip = 0x2217u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21FFu : 0x2219u; break;
        case 0x2219u:
            vm->cpu.ip = 0x2219u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x221Cu; break;
        case 0x221Cu:
            vm->cpu.ip = 0x221Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x221Eu; break;
        case 0x221Eu:
            vm->cpu.ip = 0x221Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2220u; break;
        case 0x2220u:
            vm->cpu.ip = 0x2220u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2223u; break;
        case 0x2223u:
            vm->cpu.ip = 0x2223u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x2227u; break;
        case 0x2227u:
            vm->cpu.ip = 0x2227u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2229u; break;
        case 0x2229u:
            vm->cpu.ip = 0x2229u;
            pr_vm_cwd(vm);
            pc = 0x222Au; break;
        case 0x222Au:
            vm->cpu.ip = 0x222Au;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x222Cu; break;
        case 0x222Cu:
            vm->cpu.ip = 0x222Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x222Fu; break;
        case 0x222Fu:
            vm->cpu.ip = 0x222Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBCu));
            pc = 0x2232u; break;
        case 0x2232u:
            vm->cpu.ip = 0x2232u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2233u; break;
        case 0x2233u:
            vm->cpu.ip = 0x2233u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2234u; break;
        case 0x2234u:
            vm->cpu.ip = 0x2234u;
            vm->cpu.di = (uint16_t)(0x210Bu);
            pc = 0x2237u; break;
        case 0x2237u:
            vm->cpu.ip = 0x2237u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2238u; break;
        case 0x2238u:
            vm->cpu.ip = 0x2238u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2239u; break;
        case 0x2239u:
            vm->cpu.ip = 0x2239u;
            st = pr_vm_call_far(vm, 0x223Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x223Eu:
            vm->cpu.ip = 0x223Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2241u; break;
        case 0x2241u:
            vm->cpu.ip = 0x2241u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x2245u; break;
        case 0x2245u:
            vm->cpu.ip = 0x2245u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2246u; break;
        case 0x2246u:
            vm->cpu.ip = 0x2246u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2249u; break;
        case 0x2249u:
            vm->cpu.ip = 0x2249u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x224Eu; break;
        case 0x224Eu:
            vm->cpu.ip = 0x224Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x224Fu; break;
        case 0x224Fu:
            vm->cpu.ip = 0x224Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2252u; break;
        case 0x2252u:
            vm->cpu.ip = 0x2252u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0075u))));
            pc = 0x2256u; break;
        case 0x2256u:
            vm->cpu.ip = 0x2256u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2257u; break;
        case 0x2257u:
            vm->cpu.ip = 0x2257u;
            st = pr_vm_call_far(vm, 0x225Cu, 0x03EEu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x225Cu:
            vm->cpu.ip = 0x225Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu))));
            pc = 0x225Fu; break;
        case 0x225Fu:
            vm->cpu.ip = 0x225Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2262u; break;
        case 0x2262u:
            vm->cpu.ip = 0x2262u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2264u; break;
        case 0x2264u:
            vm->cpu.ip = 0x2264u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u)));
            pc = 0x2267u; break;
        case 0x2267u:
            vm->cpu.ip = 0x2267u;
            pc = pr_cc_a(&vm->cpu) ? 0x22B7u : 0x2269u; break;
        case 0x2269u:
            vm->cpu.ip = 0x2269u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x226Cu; break;
        case 0x226Cu:
            vm->cpu.ip = 0x226Cu;
            pc = 0x2271u; break;
        case 0x226Eu:
            vm->cpu.ip = 0x226Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2271u; break;
        case 0x2271u:
            vm->cpu.ip = 0x2271u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2274u; break;
        case 0x2274u:
            vm->cpu.ip = 0x2274u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2279u; break;
        case 0x2279u:
            vm->cpu.ip = 0x2279u;
            pc = pr_cc_be(&vm->cpu) ? 0x2282u : 0x227Bu; break;
        case 0x227Bu:
            vm->cpu.ip = 0x227Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x227Eu; break;
        case 0x227Eu:
            vm->cpu.ip = 0x227Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2282u; break;
        case 0x2282u:
            vm->cpu.ip = 0x2282u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2285u; break;
        case 0x2285u:
            vm->cpu.ip = 0x2285u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x228Bu; break;
        case 0x228Bu:
            vm->cpu.ip = 0x228Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x2295u : 0x228Du; break;
        case 0x228Du:
            vm->cpu.ip = 0x228Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2290u; break;
        case 0x2290u:
            vm->cpu.ip = 0x2290u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2295u; break;
        case 0x2295u:
            vm->cpu.ip = 0x2295u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2298u; break;
        case 0x2298u:
            vm->cpu.ip = 0x2298u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x229Eu; break;
        case 0x229Eu:
            vm->cpu.ip = 0x229Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x22A8u : 0x22A0u; break;
        case 0x22A0u:
            vm->cpu.ip = 0x22A0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x22A3u; break;
        case 0x22A3u:
            vm->cpu.ip = 0x22A3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x22A8u; break;
        case 0x22A8u:
            vm->cpu.ip = 0x22A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x22ABu; break;
        case 0x22ABu:
            vm->cpu.ip = 0x22ABu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0075u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x22AFu; break;
        case 0x22AFu:
            vm->cpu.ip = 0x22AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu))));
            pc = 0x22B2u; break;
        case 0x22B2u:
            vm->cpu.ip = 0x22B2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u)));
            pc = 0x22B5u; break;
        case 0x22B5u:
            vm->cpu.ip = 0x22B5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x226Eu : 0x22B7u; break;
        case 0x22B7u:
            vm->cpu.ip = 0x22B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x22BAu; break;
        case 0x22BAu:
            vm->cpu.ip = 0x22BAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0073u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x22BFu; break;
        case 0x22BFu:
            vm->cpu.ip = 0x22BFu;
            pc = pr_cc_ge(&vm->cpu) ? 0x2311u : 0x22C1u; break;
        case 0x22C1u:
            vm->cpu.ip = 0x22C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x22C4u; break;
        case 0x22C4u:
            vm->cpu.ip = 0x22C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x22C7u; break;
        case 0x22C7u:
            vm->cpu.ip = 0x22C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x22C9u; break;
        case 0x22C9u:
            vm->cpu.ip = 0x22C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22CAu; break;
        case 0x22CAu:
            vm->cpu.ip = 0x22CAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB9u));
            pc = 0x22CDu; break;
        case 0x22CDu:
            vm->cpu.ip = 0x22CDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x22CEu; break;
        case 0x22CEu:
            vm->cpu.ip = 0x22CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22CFu; break;
        case 0x22CFu:
            vm->cpu.ip = 0x22CFu;
            vm->cpu.di = (uint16_t)(0x20FBu);
            pc = 0x22D2u; break;
        case 0x22D2u:
            vm->cpu.ip = 0x22D2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x22D3u; break;
        case 0x22D3u:
            vm->cpu.ip = 0x22D3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22D4u; break;
        case 0x22D4u:
            vm->cpu.ip = 0x22D4u;
            st = pr_vm_call_far(vm, 0x22D9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22D9u:
            vm->cpu.ip = 0x22D9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x22DAu; break;
        case 0x22DAu:
            vm->cpu.ip = 0x22DAu;
            st = pr_vm_call_near(vm, 0x22DDu, 0x0058u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22DDu:
            vm->cpu.ip = 0x22DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x22E0u; break;
        case 0x22E0u:
            vm->cpu.ip = 0x22E0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(0x00u));
            pc = 0x22E5u; break;
        case 0x22E5u:
            vm->cpu.ip = 0x22E5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x22E6u; break;
        case 0x22E6u:
            vm->cpu.ip = 0x22E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x22E7u; break;
        case 0x22E7u:
            vm->cpu.ip = 0x22E7u;
            st = pr_vm_call_near(vm, 0x22EAu, 0x2002u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22EAu:
            vm->cpu.ip = 0x22EAu;
            pr_vm_cbw(vm);
            pc = 0x22EBu; break;
        case 0x22EBu:
            vm->cpu.ip = 0x22EBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x22EEu; break;
        case 0x22EEu:
            vm->cpu.ip = 0x22EEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x22F0u; break;
        case 0x22F0u:
            vm->cpu.ip = 0x22F0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x22F6u; break;
        case 0x22F6u:
            vm->cpu.ip = 0x22F6u;
            pc = pr_cc_le(&vm->cpu) ? 0x230Fu : 0x22F8u; break;
        case 0x22F8u:
            vm->cpu.ip = 0x22F8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x22FCu; break;
        case 0x22FCu:
            vm->cpu.ip = 0x22FCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x230Fu : 0x22FEu; break;
        case 0x22FEu:
            vm->cpu.ip = 0x22FEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x22FFu; break;
        case 0x22FFu:
            vm->cpu.ip = 0x22FFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2300u; break;
        case 0x2300u:
            vm->cpu.ip = 0x2300u;
            st = pr_vm_call_near(vm, 0x2303u, 0x2002u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2303u:
            vm->cpu.ip = 0x2303u;
            pr_vm_cbw(vm);
            pc = 0x2304u; break;
        case 0x2304u:
            vm->cpu.ip = 0x2304u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2307u; break;
        case 0x2307u:
            vm->cpu.ip = 0x2307u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2309u; break;
        case 0x2309u:
            vm->cpu.ip = 0x2309u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u), (uint8_t)(0x00u));
            pc = 0x230Fu; break;
        case 0x230Fu:
            vm->cpu.ip = 0x230Fu;
            pc = 0x235Eu; break;
        case 0x2311u:
            vm->cpu.ip = 0x2311u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2312u; break;
        case 0x2312u:
            vm->cpu.ip = 0x2312u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2313u; break;
        case 0x2313u:
            vm->cpu.ip = 0x2313u;
            st = pr_vm_call_near(vm, 0x2316u, 0x2002u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2316u:
            vm->cpu.ip = 0x2316u;
            pr_vm_cbw(vm);
            pc = 0x2317u; break;
        case 0x2317u:
            vm->cpu.ip = 0x2317u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x231Au; break;
        case 0x231Au:
            vm->cpu.ip = 0x231Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x231Cu; break;
        case 0x231Cu:
            vm->cpu.ip = 0x231Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2321u; break;
        case 0x2321u:
            vm->cpu.ip = 0x2321u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2324u; break;
        case 0x2324u:
            vm->cpu.ip = 0x2324u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x232Au; break;
        case 0x232Au:
            vm->cpu.ip = 0x232Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2353u : 0x232Cu; break;
        case 0x232Cu:
            vm->cpu.ip = 0x232Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x232Fu; break;
        case 0x232Fu:
            vm->cpu.ip = 0x232Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x2335u; break;
        case 0x2335u:
            vm->cpu.ip = 0x2335u;
            pc = pr_cc_e(&vm->cpu) ? 0x2353u : 0x2337u; break;
        case 0x2337u:
            vm->cpu.ip = 0x2337u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x233Au; break;
        case 0x233Au:
            vm->cpu.ip = 0x233Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x233Du; break;
        case 0x233Du:
            vm->cpu.ip = 0x233Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x233Fu; break;
        case 0x233Fu:
            vm->cpu.ip = 0x233Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2340u; break;
        case 0x2340u:
            vm->cpu.ip = 0x2340u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBFu));
            pc = 0x2343u; break;
        case 0x2343u:
            vm->cpu.ip = 0x2343u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2344u; break;
        case 0x2344u:
            vm->cpu.ip = 0x2344u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2345u; break;
        case 0x2345u:
            vm->cpu.ip = 0x2345u;
            vm->cpu.di = (uint16_t)(0x2118u);
            pc = 0x2348u; break;
        case 0x2348u:
            vm->cpu.ip = 0x2348u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2349u; break;
        case 0x2349u:
            vm->cpu.ip = 0x2349u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x234Au; break;
        case 0x234Au:
            vm->cpu.ip = 0x234Au;
            st = pr_vm_call_far(vm, 0x234Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x234Fu:
            vm->cpu.ip = 0x234Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2350u; break;
        case 0x2350u:
            vm->cpu.ip = 0x2350u;
            st = pr_vm_call_near(vm, 0x2353u, 0x0058u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2353u:
            vm->cpu.ip = 0x2353u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2356u; break;
        case 0x2356u:
            vm->cpu.ip = 0x2356u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2359u; break;
        case 0x2359u:
            vm->cpu.ip = 0x2359u;
            st = pr_vm_call_far(vm, 0x235Eu, 0x00ACu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x235Eu:
            vm->cpu.ip = 0x235Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x235Fu; break;
        case 0x235Fu:
            vm->cpu.ip = 0x235Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2360u; break;
        case 0x2360u:
            vm->cpu.ip = 0x2360u;
            st = pr_vm_call_near(vm, 0x2363u, 0x2002u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2363u:
            vm->cpu.ip = 0x2363u;
            pr_vm_cbw(vm);
            pc = 0x2364u; break;
        case 0x2364u:
            vm->cpu.ip = 0x2364u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2367u; break;
        case 0x2367u:
            vm->cpu.ip = 0x2367u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2369u; break;
        case 0x2369u:
            vm->cpu.ip = 0x2369u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x236Eu; break;
        case 0x236Eu:
            vm->cpu.ip = 0x236Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2371u; break;
        case 0x2371u:
            vm->cpu.ip = 0x2371u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0073u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2375u; break;
        case 0x2375u:
            vm->cpu.ip = 0x2375u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu)));
            pc = 0x2378u; break;
        case 0x2378u:
            vm->cpu.ip = 0x2378u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u)));
            pc = 0x237Bu; break;
        case 0x237Bu:
            vm->cpu.ip = 0x237Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x237Eu; break;
        case 0x237Eu:
            vm->cpu.ip = 0x237Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ACu), (uint16_t)(vm->cpu.ax));
            pc = 0x2383u; break;
        case 0x2383u:
            vm->cpu.ip = 0x2383u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2388u; break;
        case 0x2388u:
            vm->cpu.ip = 0x2388u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x238Bu; break;
        case 0x238Bu:
            vm->cpu.ip = 0x238Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x238Eu; break;
        case 0x238Eu:
            vm->cpu.ip = 0x238Eu;
            st = pr_vm_call_far(vm, 0x2393u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2393u:
            vm->cpu.ip = 0x2393u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x2396u; break;
        case 0x2396u:
            vm->cpu.ip = 0x2396u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u)));
            pc = 0x2399u; break;
        case 0x2399u:
            vm->cpu.ip = 0x2399u;
            pc = pr_cc_e(&vm->cpu) ? 0x239Eu : 0x239Bu; break;
        case 0x239Bu:
            vm->cpu.ip = 0x239Bu;
            pc = 0x21DDu; break;
        case 0x239Eu:
            vm->cpu.ip = 0x239Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x23A0u; break;
        case 0x23A0u:
            vm->cpu.ip = 0x23A0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x23A1u; break;
        case 0x23A1u:
            vm->cpu.ip = 0x23A1u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2122(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_2122(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
