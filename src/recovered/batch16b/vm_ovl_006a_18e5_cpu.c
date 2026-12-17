#include "poolrad/batch16b_vm.h"

/* OVL_006A_18E5: canonical_seg=0x006A entry=0x18E5 reachable_end=0x1A30 (331 code B, 434 bound B) */
pr_vm_status pr_vm_body_ovl_006a_18e5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x18E5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x18E5u:
            vm->cpu.ip = 0x18E5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x18E6u; break;
        case 0x18E6u:
            vm->cpu.ip = 0x18E6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x18E8u; break;
        case 0x18E8u:
            vm->cpu.ip = 0x18E8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Cu));
            pc = 0x18EBu; break;
        case 0x18EBu:
            vm->cpu.ip = 0x18EBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x18EFu; break;
        case 0x18EFu:
            vm->cpu.ip = 0x18EFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x18F4u; break;
        case 0x18F4u:
            vm->cpu.ip = 0x18F4u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u))));
            pc = 0x18F9u; break;
        case 0x18F9u:
            vm->cpu.ip = 0x18F9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1947u : 0x18FBu; break;
        case 0x18FBu:
            vm->cpu.ip = 0x18FBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x18FEu; break;
        case 0x18FEu:
            vm->cpu.ip = 0x18FEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1902u; break;
        case 0x1902u:
            vm->cpu.ip = 0x1902u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1906u; break;
        case 0x1906u:
            vm->cpu.ip = 0x1906u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1947u : 0x1908u; break;
        case 0x1908u:
            vm->cpu.ip = 0x1908u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x190Cu; break;
        case 0x190Cu:
            vm->cpu.ip = 0x190Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1947u : 0x190Eu; break;
        case 0x190Eu:
            vm->cpu.ip = 0x190Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x1911u; break;
        case 0x1911u:
            vm->cpu.ip = 0x1911u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1912u; break;
        case 0x1912u:
            vm->cpu.ip = 0x1912u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1913u; break;
        case 0x1913u:
            vm->cpu.ip = 0x1913u;
            vm->cpu.di = (uint16_t)(0x1877u);
            pc = 0x1916u; break;
        case 0x1916u:
            vm->cpu.ip = 0x1916u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1917u; break;
        case 0x1917u:
            vm->cpu.ip = 0x1917u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1918u; break;
        case 0x1918u:
            vm->cpu.ip = 0x1918u;
            st = pr_vm_call_far(vm, 0x191Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x191Du:
            vm->cpu.ip = 0x191Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x191Fu; break;
        case 0x191Fu:
            vm->cpu.ip = 0x191Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1920u; break;
        case 0x1920u:
            vm->cpu.ip = 0x1920u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1922u; break;
        case 0x1922u:
            vm->cpu.ip = 0x1922u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1923u; break;
        case 0x1923u:
            vm->cpu.ip = 0x1923u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1925u; break;
        case 0x1925u:
            vm->cpu.ip = 0x1925u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1926u; break;
        case 0x1926u:
            vm->cpu.ip = 0x1926u;
            st = pr_vm_call_far(vm, 0x192Bu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x192Bu:
            vm->cpu.ip = 0x192Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x192Du; break;
        case 0x192Du:
            vm->cpu.ip = 0x192Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1941u : 0x192Fu; break;
        case 0x192Fu:
            vm->cpu.ip = 0x192Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1931u; break;
        case 0x1931u:
            vm->cpu.ip = 0x1931u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1932u; break;
        case 0x1932u:
            vm->cpu.ip = 0x1932u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1934u; break;
        case 0x1934u:
            vm->cpu.ip = 0x1934u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1935u; break;
        case 0x1935u:
            vm->cpu.ip = 0x1935u;
            st = pr_vm_call_far(vm, 0x193Au, 0x0078u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x193Au:
            vm->cpu.ip = 0x193Au;
            st = pr_vm_call_far(vm, 0x193Fu, 0x0899u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x193Fu:
            vm->cpu.ip = 0x193Fu;
            pc = 0x1944u; break;
        case 0x1941u:
            vm->cpu.ip = 0x1941u;
            pc = 0x1A2Cu; break;
        case 0x1944u:
            vm->cpu.ip = 0x1944u;
            pc = 0x1A2Cu; break;
        case 0x1947u:
            vm->cpu.ip = 0x1947u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x194Bu; break;
        case 0x194Bu:
            vm->cpu.ip = 0x194Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x194Fu; break;
        case 0x194Fu:
            vm->cpu.ip = 0x194Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x1952u; break;
        case 0x1952u:
            vm->cpu.ip = 0x1952u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1953u; break;
        case 0x1953u:
            vm->cpu.ip = 0x1953u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1954u; break;
        case 0x1954u:
            vm->cpu.ip = 0x1954u;
            vm->cpu.di = (uint16_t)(0x1885u);
            pc = 0x1957u; break;
        case 0x1957u:
            vm->cpu.ip = 0x1957u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1958u; break;
        case 0x1958u:
            vm->cpu.ip = 0x1958u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1959u; break;
        case 0x1959u:
            vm->cpu.ip = 0x1959u;
            st = pr_vm_call_far(vm, 0x195Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x195Eu:
            vm->cpu.ip = 0x195Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1960u; break;
        case 0x1960u:
            vm->cpu.ip = 0x1960u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1961u; break;
        case 0x1961u:
            vm->cpu.ip = 0x1961u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1963u; break;
        case 0x1963u:
            vm->cpu.ip = 0x1963u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1964u; break;
        case 0x1964u:
            vm->cpu.ip = 0x1964u;
            st = pr_vm_call_far(vm, 0x1969u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1969u:
            vm->cpu.ip = 0x1969u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x196Cu; break;
        case 0x196Cu:
            vm->cpu.ip = 0x196Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x196Du; break;
        case 0x196Du:
            vm->cpu.ip = 0x196Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x196Eu; break;
        case 0x196Eu:
            vm->cpu.ip = 0x196Eu;
            vm->cpu.di = (uint16_t)(0x1892u);
            pc = 0x1971u; break;
        case 0x1971u:
            vm->cpu.ip = 0x1971u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1972u; break;
        case 0x1972u:
            vm->cpu.ip = 0x1972u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1973u; break;
        case 0x1973u:
            vm->cpu.ip = 0x1973u;
            st = pr_vm_call_far(vm, 0x1978u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1978u:
            vm->cpu.ip = 0x1978u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x197Au; break;
        case 0x197Au:
            vm->cpu.ip = 0x197Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x197Bu; break;
        case 0x197Bu:
            vm->cpu.ip = 0x197Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x197Du; break;
        case 0x197Du:
            vm->cpu.ip = 0x197Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x197Eu; break;
        case 0x197Eu:
            vm->cpu.ip = 0x197Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1980u; break;
        case 0x1980u:
            vm->cpu.ip = 0x1980u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1981u; break;
        case 0x1981u:
            vm->cpu.ip = 0x1981u;
            st = pr_vm_call_far(vm, 0x1986u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1986u:
            vm->cpu.ip = 0x1986u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x1988u; break;
        case 0x1988u:
            vm->cpu.ip = 0x1988u;
            pc = pr_cc_e(&vm->cpu) ? 0x198Du : 0x198Au; break;
        case 0x198Au:
            vm->cpu.ip = 0x198Au;
            pc = 0x1A0Au; break;
        case 0x198Du:
            vm->cpu.ip = 0x198Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1991u; break;
        case 0x1991u:
            vm->cpu.ip = 0x1991u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1997u; break;
        case 0x1997u:
            vm->cpu.ip = 0x1997u;
            pc = pr_cc_e(&vm->cpu) ? 0x19BDu : 0x1999u; break;
        case 0x1999u:
            vm->cpu.ip = 0x1999u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x199Du; break;
        case 0x199Du:
            vm->cpu.ip = 0x199Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x19A1u; break;
        case 0x19A1u:
            vm->cpu.ip = 0x19A1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x19A4u; break;
        case 0x19A4u:
            vm->cpu.ip = 0x19A4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x19A5u; break;
        case 0x19A5u:
            vm->cpu.ip = 0x19A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19A6u; break;
        case 0x19A6u:
            vm->cpu.ip = 0x19A6u;
            vm->cpu.di = (uint16_t)(0x18A4u);
            pc = 0x19A9u; break;
        case 0x19A9u:
            vm->cpu.ip = 0x19A9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19AAu; break;
        case 0x19AAu:
            vm->cpu.ip = 0x19AAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19ABu; break;
        case 0x19ABu:
            vm->cpu.ip = 0x19ABu;
            st = pr_vm_call_far(vm, 0x19B0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19B0u:
            vm->cpu.ip = 0x19B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x19B2u; break;
        case 0x19B2u:
            vm->cpu.ip = 0x19B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19B3u; break;
        case 0x19B3u:
            vm->cpu.ip = 0x19B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19B5u; break;
        case 0x19B5u:
            vm->cpu.ip = 0x19B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19B6u; break;
        case 0x19B6u:
            vm->cpu.ip = 0x19B6u;
            st = pr_vm_call_far(vm, 0x19BBu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19BBu:
            vm->cpu.ip = 0x19BBu;
            pc = 0x19DFu; break;
        case 0x19BDu:
            vm->cpu.ip = 0x19BDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x19C1u; break;
        case 0x19C1u:
            vm->cpu.ip = 0x19C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x19C5u; break;
        case 0x19C5u:
            vm->cpu.ip = 0x19C5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD9u));
            pc = 0x19C8u; break;
        case 0x19C8u:
            vm->cpu.ip = 0x19C8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x19C9u; break;
        case 0x19C9u:
            vm->cpu.ip = 0x19C9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19CAu; break;
        case 0x19CAu:
            vm->cpu.ip = 0x19CAu;
            vm->cpu.di = (uint16_t)(0x18B6u);
            pc = 0x19CDu; break;
        case 0x19CDu:
            vm->cpu.ip = 0x19CDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19CEu; break;
        case 0x19CEu:
            vm->cpu.ip = 0x19CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19CFu; break;
        case 0x19CFu:
            vm->cpu.ip = 0x19CFu;
            st = pr_vm_call_far(vm, 0x19D4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19D4u:
            vm->cpu.ip = 0x19D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D7u; break;
        case 0x19D7u:
            vm->cpu.ip = 0x19D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19D9u; break;
        case 0x19D9u:
            vm->cpu.ip = 0x19D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19DAu; break;
        case 0x19DAu:
            vm->cpu.ip = 0x19DAu;
            st = pr_vm_call_far(vm, 0x19DFu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19DFu:
            vm->cpu.ip = 0x19DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19E1u; break;
        case 0x19E1u:
            vm->cpu.ip = 0x19E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19E2u; break;
        case 0x19E2u:
            vm->cpu.ip = 0x19E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19E4u; break;
        case 0x19E4u:
            vm->cpu.ip = 0x19E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19E5u; break;
        case 0x19E5u:
            vm->cpu.ip = 0x19E5u;
            st = pr_vm_call_far(vm, 0x19EAu, 0x0078u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19EAu:
            vm->cpu.ip = 0x19EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x19ECu; break;
        case 0x19ECu:
            vm->cpu.ip = 0x19ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19EDu; break;
        case 0x19EDu:
            vm->cpu.ip = 0x19EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19EFu; break;
        case 0x19EFu:
            vm->cpu.ip = 0x19EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19F0u; break;
        case 0x19F0u:
            vm->cpu.ip = 0x19F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x19F2u; break;
        case 0x19F2u:
            vm->cpu.ip = 0x19F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19F3u; break;
        case 0x19F3u:
            vm->cpu.ip = 0x19F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x19F5u; break;
        case 0x19F5u:
            vm->cpu.ip = 0x19F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19F6u; break;
        case 0x19F6u:
            vm->cpu.ip = 0x19F6u;
            st = pr_vm_call_far(vm, 0x19FBu, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19FBu:
            vm->cpu.ip = 0x19FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x19FFu; break;
        case 0x19FFu:
            vm->cpu.ip = 0x19FFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1A03u; break;
        case 0x1A03u:
            vm->cpu.ip = 0x1A03u;
            st = pr_vm_call_far(vm, 0x1A08u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A08u:
            vm->cpu.ip = 0x1A08u;
            pc = 0x1A2Cu; break;
        case 0x1A0Au:
            vm->cpu.ip = 0x1A0Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1A0Eu; break;
        case 0x1A0Eu:
            vm->cpu.ip = 0x1A0Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1A12u; break;
        case 0x1A12u:
            vm->cpu.ip = 0x1A12u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1A15u; break;
        case 0x1A15u:
            vm->cpu.ip = 0x1A15u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A16u; break;
        case 0x1A16u:
            vm->cpu.ip = 0x1A16u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A17u; break;
        case 0x1A17u:
            vm->cpu.ip = 0x1A17u;
            vm->cpu.di = (uint16_t)(0x18CBu);
            pc = 0x1A1Au; break;
        case 0x1A1Au:
            vm->cpu.ip = 0x1A1Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A1Bu; break;
        case 0x1A1Bu:
            vm->cpu.ip = 0x1A1Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            st = pr_vm_call_far(vm, 0x1A21u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A21u:
            vm->cpu.ip = 0x1A21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1A23u; break;
        case 0x1A23u:
            vm->cpu.ip = 0x1A23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A24u; break;
        case 0x1A24u:
            vm->cpu.ip = 0x1A24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1A26u; break;
        case 0x1A26u:
            vm->cpu.ip = 0x1A26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A27u; break;
        case 0x1A27u:
            vm->cpu.ip = 0x1A27u;
            st = pr_vm_call_far(vm, 0x1A2Cu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A2Cu:
            vm->cpu.ip = 0x1A2Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1A2Eu; break;
        case 0x1A2Eu:
            vm->cpu.ip = 0x1A2Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1A2Fu; break;
        case 0x1A2Fu:
            vm->cpu.ip = 0x1A2Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_18e5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_18e5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
