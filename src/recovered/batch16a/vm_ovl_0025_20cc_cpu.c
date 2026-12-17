#include "poolrad/batch16a_vm.h"

/* OVL_0025_20CC: canonical_seg=0x0025 entry=0x20CC reachable_end=0x2215 (329 code B, 329 bound B) */
pr_vm_status pr_vm_body_ovl_0025_20cc(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x20CCu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x20CCu:
            vm->cpu.ip = 0x20CCu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x20CDu; break;
        case 0x20CDu:
            vm->cpu.ip = 0x20CDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x20CFu; break;
        case 0x20CFu:
            vm->cpu.ip = 0x20CFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0206u));
            pc = 0x20D3u; break;
        case 0x20D3u:
            vm->cpu.ip = 0x20D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x20D6u; break;
        case 0x20D6u:
            vm->cpu.ip = 0x20D6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x20DCu; break;
        case 0x20DCu:
            vm->cpu.ip = 0x20DCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x20E1u : 0x20DEu; break;
        case 0x20DEu:
            vm->cpu.ip = 0x20DEu;
            pc = 0x220Fu; break;
        case 0x20E1u:
            vm->cpu.ip = 0x20E1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x00u));
            pc = 0x20E6u; break;
        case 0x20E6u:
            vm->cpu.ip = 0x20E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x20E9u; break;
        case 0x20E9u:
            vm->cpu.ip = 0x20E9u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x20EBu; break;
        case 0x20EBu:
            vm->cpu.ip = 0x20EBu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x20ECu; break;
        case 0x20ECu:
            vm->cpu.ip = 0x20ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20EDu; break;
        case 0x20EDu:
            vm->cpu.ip = 0x20EDu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x20EFu; break;
        case 0x20EFu:
            vm->cpu.ip = 0x20EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20F0u; break;
        case 0x20F0u:
            vm->cpu.ip = 0x20F0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFBu));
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
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x20F9u; break;
        case 0x20F9u:
            vm->cpu.ip = 0x20F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20FAu; break;
        case 0x20FAu:
            vm->cpu.ip = 0x20FAu;
            st = pr_vm_call_far(vm, 0x20FFu, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20FFu:
            vm->cpu.ip = 0x20FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2102u; break;
        case 0x2102u:
            vm->cpu.ip = 0x2102u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x2107u; break;
        case 0x2107u:
            vm->cpu.ip = 0x2107u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2109u; break;
        case 0x2109u:
            vm->cpu.ip = 0x2109u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Au));
            pc = 0x210Cu; break;
        case 0x210Cu:
            vm->cpu.ip = 0x210Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x210Fu; break;
        case 0x210Fu:
            vm->cpu.ip = 0x210Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x2146u : 0x2111u; break;
        case 0x2111u:
            vm->cpu.ip = 0x2111u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFAu));
            pc = 0x2115u; break;
        case 0x2115u:
            vm->cpu.ip = 0x2115u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2116u; break;
        case 0x2116u:
            vm->cpu.ip = 0x2116u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2117u; break;
        case 0x2117u:
            vm->cpu.ip = 0x2117u;
            vm->cpu.di = (uint16_t)(0x207Eu);
            pc = 0x211Au; break;
        case 0x211Au:
            vm->cpu.ip = 0x211Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x211Bu; break;
        case 0x211Bu:
            vm->cpu.ip = 0x211Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x211Cu; break;
        case 0x211Cu:
            vm->cpu.ip = 0x211Cu;
            st = pr_vm_call_far(vm, 0x2121u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2121u:
            vm->cpu.ip = 0x2121u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2124u; break;
        case 0x2124u:
            vm->cpu.ip = 0x2124u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2125u; break;
        case 0x2125u:
            vm->cpu.ip = 0x2125u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2126u; break;
        case 0x2126u:
            vm->cpu.ip = 0x2126u;
            st = pr_vm_call_far(vm, 0x212Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x212Bu:
            vm->cpu.ip = 0x212Bu;
            vm->cpu.di = (uint16_t)(0x2081u);
            pc = 0x212Eu; break;
        case 0x212Eu:
            vm->cpu.ip = 0x212Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x212Fu; break;
        case 0x212Fu:
            vm->cpu.ip = 0x212Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2130u; break;
        case 0x2130u:
            vm->cpu.ip = 0x2130u;
            st = pr_vm_call_far(vm, 0x2135u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2135u:
            vm->cpu.ip = 0x2135u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x2139u; break;
        case 0x2139u:
            vm->cpu.ip = 0x2139u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x213Au; break;
        case 0x213Au:
            vm->cpu.ip = 0x213Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x213Bu; break;
        case 0x213Bu:
            vm->cpu.ip = 0x213Bu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x213Eu; break;
        case 0x213Eu:
            vm->cpu.ip = 0x213Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x213Fu; break;
        case 0x213Fu:
            vm->cpu.ip = 0x213Fu;
            st = pr_vm_call_far(vm, 0x2144u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2144u:
            vm->cpu.ip = 0x2144u;
            pc = 0x218Eu; break;
        case 0x2146u:
            vm->cpu.ip = 0x2146u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFAu));
            pc = 0x214Au; break;
        case 0x214Au:
            vm->cpu.ip = 0x214Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x214Bu; break;
        case 0x214Bu:
            vm->cpu.ip = 0x214Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x214Cu; break;
        case 0x214Cu:
            vm->cpu.ip = 0x214Cu;
            vm->cpu.di = (uint16_t)(0x207Eu);
            pc = 0x214Fu; break;
        case 0x214Fu:
            vm->cpu.ip = 0x214Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2150u; break;
        case 0x2150u:
            vm->cpu.ip = 0x2150u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2151u; break;
        case 0x2151u:
            vm->cpu.ip = 0x2151u;
            st = pr_vm_call_far(vm, 0x2156u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2156u:
            vm->cpu.ip = 0x2156u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2159u; break;
        case 0x2159u:
            vm->cpu.ip = 0x2159u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x215Au; break;
        case 0x215Au:
            vm->cpu.ip = 0x215Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x215Bu; break;
        case 0x215Bu:
            vm->cpu.ip = 0x215Bu;
            st = pr_vm_call_far(vm, 0x2160u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2160u:
            vm->cpu.ip = 0x2160u;
            vm->cpu.di = (uint16_t)(0x2089u);
            pc = 0x2163u; break;
        case 0x2163u:
            vm->cpu.ip = 0x2163u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2164u; break;
        case 0x2164u:
            vm->cpu.ip = 0x2164u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2165u; break;
        case 0x2165u:
            vm->cpu.ip = 0x2165u;
            st = pr_vm_call_far(vm, 0x216Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x216Au:
            vm->cpu.ip = 0x216Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFBu));
            pc = 0x216Eu; break;
        case 0x216Eu:
            vm->cpu.ip = 0x216Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x216Fu; break;
        case 0x216Fu:
            vm->cpu.ip = 0x216Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2170u; break;
        case 0x2170u:
            vm->cpu.ip = 0x2170u;
            st = pr_vm_call_far(vm, 0x2175u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2175u:
            vm->cpu.ip = 0x2175u;
            vm->cpu.di = (uint16_t)(0x2096u);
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
            st = pr_vm_call_far(vm, 0x217Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x217Fu:
            vm->cpu.ip = 0x217Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x2183u; break;
        case 0x2183u:
            vm->cpu.ip = 0x2183u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2184u; break;
        case 0x2184u:
            vm->cpu.ip = 0x2184u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2185u; break;
        case 0x2185u:
            vm->cpu.ip = 0x2185u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x2188u; break;
        case 0x2188u:
            vm->cpu.ip = 0x2188u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2189u; break;
        case 0x2189u:
            vm->cpu.ip = 0x2189u;
            st = pr_vm_call_far(vm, 0x218Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x218Eu:
            vm->cpu.ip = 0x218Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x5E25u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x16u); }
            pc = 0x2193u; break;
        case 0x2193u:
            vm->cpu.ip = 0x2193u;
            pc = pr_cc_be(&vm->cpu) ? 0x21B9u : 0x2195u; break;
        case 0x2195u:
            vm->cpu.ip = 0x2195u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x11u));
            pc = 0x219Au; break;
        case 0x219Au:
            vm->cpu.ip = 0x219Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x01u));
            pc = 0x219Fu; break;
        case 0x219Fu:
            vm->cpu.ip = 0x219Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x21A1u; break;
        case 0x21A1u:
            vm->cpu.ip = 0x21A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21A2u; break;
        case 0x21A2u:
            vm->cpu.ip = 0x21A2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x21A6u; break;
        case 0x21A6u:
            vm->cpu.ip = 0x21A6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21A7u; break;
        case 0x21A7u:
            vm->cpu.ip = 0x21A7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21A8u; break;
        case 0x21A8u:
            vm->cpu.ip = 0x21A8u;
            vm->cpu.di = (uint16_t)(0x20A9u);
            pc = 0x21ABu; break;
        case 0x21ABu:
            vm->cpu.ip = 0x21ABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21ACu; break;
        case 0x21ACu:
            vm->cpu.ip = 0x21ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21ADu; break;
        case 0x21ADu:
            vm->cpu.ip = 0x21ADu;
            st = pr_vm_call_far(vm, 0x21B2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21B2u:
            vm->cpu.ip = 0x21B2u;
            st = pr_vm_call_far(vm, 0x21B7u, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21B7u:
            vm->cpu.ip = 0x21B7u;
            pc = 0x21BEu; break;
        case 0x21B9u:
            vm->cpu.ip = 0x21B9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x00u));
            pc = 0x21BEu; break;
        case 0x21BEu:
            vm->cpu.ip = 0x21BEu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x26u));
            pc = 0x21C3u; break;
        case 0x21C3u:
            vm->cpu.ip = 0x21C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x21C5u; break;
        case 0x21C5u:
            vm->cpu.ip = 0x21C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21C6u; break;
        case 0x21C6u:
            vm->cpu.ip = 0x21C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x21C8u; break;
        case 0x21C8u:
            vm->cpu.ip = 0x21C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21C9u; break;
        case 0x21C9u:
            vm->cpu.ip = 0x21C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21CCu; break;
        case 0x21CCu:
            vm->cpu.ip = 0x21CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21CFu; break;
        case 0x21CFu:
            vm->cpu.ip = 0x21CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x21D1u; break;
        case 0x21D1u:
            vm->cpu.ip = 0x21D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21D2u; break;
        case 0x21D2u:
            vm->cpu.ip = 0x21D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu))));
            pc = 0x21D6u; break;
        case 0x21D6u:
            vm->cpu.ip = 0x21D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21D7u; break;
        case 0x21D7u:
            vm->cpu.ip = 0x21D7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x21DBu; break;
        case 0x21DBu:
            vm->cpu.ip = 0x21DBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21DCu; break;
        case 0x21DCu:
            vm->cpu.ip = 0x21DCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21DDu; break;
        case 0x21DDu:
            vm->cpu.ip = 0x21DDu;
            st = pr_vm_call_far(vm, 0x21E2u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21E2u:
            vm->cpu.ip = 0x21E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x21E5u; break;
        case 0x21E5u:
            vm->cpu.ip = 0x21E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x21E8u; break;
        case 0x21E8u:
            vm->cpu.ip = 0x21E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x21EBu; break;
        case 0x21EBu:
            vm->cpu.ip = 0x21EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21ECu; break;
        case 0x21ECu:
            vm->cpu.ip = 0x21ECu;
            st = pr_vm_call_far(vm, 0x21F1u, 0x00BAu, 0x2228u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21F1u:
            vm->cpu.ip = 0x21F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x21F3u; break;
        case 0x21F3u:
            vm->cpu.ip = 0x21F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21F4u; break;
        case 0x21F4u:
            vm->cpu.ip = 0x21F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x21F6u; break;
        case 0x21F6u:
            vm->cpu.ip = 0x21F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21F7u; break;
        case 0x21F7u:
            vm->cpu.ip = 0x21F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x21F9u; break;
        case 0x21F9u:
            vm->cpu.ip = 0x21F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21FAu; break;
        case 0x21FAu:
            vm->cpu.ip = 0x21FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x21FCu; break;
        case 0x21FCu:
            vm->cpu.ip = 0x21FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21FDu; break;
        case 0x21FDu:
            vm->cpu.ip = 0x21FDu;
            st = pr_vm_call_far(vm, 0x2202u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2202u:
            vm->cpu.ip = 0x2202u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2206u; break;
        case 0x2206u:
            vm->cpu.ip = 0x2206u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x220Au; break;
        case 0x220Au:
            vm->cpu.ip = 0x220Au;
            st = pr_vm_call_far(vm, 0x220Fu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x220Fu:
            vm->cpu.ip = 0x220Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2211u; break;
        case 0x2211u:
            vm->cpu.ip = 0x2211u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2212u; break;
        case 0x2212u:
            vm->cpu.ip = 0x2212u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_20cc(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_20cc(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
