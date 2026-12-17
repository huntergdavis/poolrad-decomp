#include "poolrad/batch16b_vm.h"

/* OVL_005E_20C3: canonical_seg=0x005E entry=0x20C3 reachable_end=0x23F5 (818 code B, 849 bound B) */
pr_vm_status pr_vm_body_ovl_005e_20c3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x20C3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x20C3u:
            vm->cpu.ip = 0x20C3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x20C4u; break;
        case 0x20C4u:
            vm->cpu.ip = 0x20C4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x20C6u; break;
        case 0x20C6u:
            vm->cpu.ip = 0x20C6u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0022u));
            pc = 0x20C9u; break;
        case 0x20C9u:
            vm->cpu.ip = 0x20C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x20CCu; break;
        case 0x20CCu:
            vm->cpu.ip = 0x20CCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x20D0u; break;
        case 0x20D0u:
            vm->cpu.ip = 0x20D0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(0x00u));
            pc = 0x20D5u; break;
        case 0x20D5u:
            vm->cpu.ip = 0x20D5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x00u));
            pc = 0x20DAu; break;
        case 0x20DAu:
            vm->cpu.ip = 0x20DAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x20DEu; break;
        case 0x20DEu:
            vm->cpu.ip = 0x20DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x20E2u; break;
        case 0x20E2u:
            vm->cpu.ip = 0x20E2u;
            st = pr_vm_call_far(vm, 0x20E7u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20E7u:
            vm->cpu.ip = 0x20E7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x20EAu; break;
        case 0x20EAu:
            vm->cpu.ip = 0x20EAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x20EEu; break;
        case 0x20EEu:
            vm->cpu.ip = 0x20EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x20F2u; break;
        case 0x20F2u:
            vm->cpu.ip = 0x20F2u;
            st = pr_vm_call_far(vm, 0x20F7u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20F7u:
            vm->cpu.ip = 0x20F7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x20FAu; break;
        case 0x20FAu:
            vm->cpu.ip = 0x20FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x20FDu; break;
        case 0x20FDu:
            vm->cpu.ip = 0x20FDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x20FFu; break;
        case 0x20FFu:
            vm->cpu.ip = 0x20FFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2101u; break;
        case 0x2101u:
            vm->cpu.ip = 0x2101u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2103u; break;
        case 0x2103u:
            vm->cpu.ip = 0x2103u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2105u; break;
        case 0x2105u:
            vm->cpu.ip = 0x2105u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3200u))));
            pc = 0x2109u; break;
        case 0x2109u:
            vm->cpu.ip = 0x2109u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x210Bu; break;
        case 0x210Bu:
            vm->cpu.ip = 0x210Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x210Du; break;
        case 0x210Du:
            vm->cpu.ip = 0x210Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x2125u : 0x210Fu; break;
        case 0x210Fu:
            vm->cpu.ip = 0x210Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2112u; break;
        case 0x2112u:
            vm->cpu.ip = 0x2112u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2116u; break;
        case 0x2116u:
            vm->cpu.ip = 0x2116u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C95u), (uint16_t)(vm->cpu.ax));
            pc = 0x2119u; break;
        case 0x2119u:
            vm->cpu.ip = 0x2119u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C97u), (uint16_t)(vm->cpu.dx));
            pc = 0x211Du; break;
        case 0x211Du:
            vm->cpu.ip = 0x211Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(0x01u));
            pc = 0x2122u; break;
        case 0x2122u:
            vm->cpu.ip = 0x2122u;
            pc = 0x23EFu; break;
        case 0x2125u:
            vm->cpu.ip = 0x2125u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x2127u; break;
        case 0x2127u:
            vm->cpu.ip = 0x2127u;
            pc = pr_cc_e(&vm->cpu) ? 0x212Cu : 0x2129u; break;
        case 0x2129u:
            vm->cpu.ip = 0x2129u;
            pc = 0x2216u; break;
        case 0x212Cu:
            vm->cpu.ip = 0x212Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x212Fu; break;
        case 0x212Fu:
            vm->cpu.ip = 0x212Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2130u; break;
        case 0x2130u:
            vm->cpu.ip = 0x2130u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x2133u; break;
        case 0x2133u:
            vm->cpu.ip = 0x2133u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2134u; break;
        case 0x2134u:
            vm->cpu.ip = 0x2134u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2136u; break;
        case 0x2136u:
            vm->cpu.ip = 0x2136u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2137u; break;
        case 0x2137u:
            vm->cpu.ip = 0x2137u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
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
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x213Du; break;
        case 0x213Du:
            vm->cpu.ip = 0x213Du;
            st = pr_vm_call_near(vm, 0x2140u, 0x1E16u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2140u:
            vm->cpu.ip = 0x2140u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2142u; break;
        case 0x2142u:
            vm->cpu.ip = 0x2142u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2147u : 0x2144u; break;
        case 0x2144u:
            vm->cpu.ip = 0x2144u;
            pc = 0x220Cu; break;
        case 0x2147u:
            vm->cpu.ip = 0x2147u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x214Bu; break;
        case 0x214Bu:
            vm->cpu.ip = 0x214Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2150u; break;
        case 0x2150u:
            vm->cpu.ip = 0x2150u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x2154u; break;
        case 0x2154u:
            vm->cpu.ip = 0x2154u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu))));
            pc = 0x2158u; break;
        case 0x2158u:
            vm->cpu.ip = 0x2158u;
            pc = pr_cc_e(&vm->cpu) ? 0x217Au : 0x215Au; break;
        case 0x215Au:
            vm->cpu.ip = 0x215Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x215Eu; break;
        case 0x215Eu:
            vm->cpu.ip = 0x215Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2163u; break;
        case 0x2163u:
            vm->cpu.ip = 0x2163u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x2167u; break;
        case 0x2167u:
            vm->cpu.ip = 0x2167u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x216Bu; break;
        case 0x216Bu:
            vm->cpu.ip = 0x216Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C95u), (uint16_t)(vm->cpu.ax));
            pc = 0x216Eu; break;
        case 0x216Eu:
            vm->cpu.ip = 0x216Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C97u), (uint16_t)(vm->cpu.dx));
            pc = 0x2172u; break;
        case 0x2172u:
            vm->cpu.ip = 0x2172u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(0x01u));
            pc = 0x2177u; break;
        case 0x2177u:
            vm->cpu.ip = 0x2177u;
            pc = 0x220Au; break;
        case 0x217Au:
            vm->cpu.ip = 0x217Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x217Du; break;
        case 0x217Du:
            vm->cpu.ip = 0x217Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x217Eu; break;
        case 0x217Eu:
            vm->cpu.ip = 0x217Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2181u; break;
        case 0x2181u:
            vm->cpu.ip = 0x2181u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2182u; break;
        case 0x2182u:
            vm->cpu.ip = 0x2182u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x2185u; break;
        case 0x2185u:
            vm->cpu.ip = 0x2185u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2187u; break;
        case 0x2187u:
            vm->cpu.ip = 0x2187u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2189u; break;
        case 0x2189u:
            vm->cpu.ip = 0x2189u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x218Bu; break;
        case 0x218Bu:
            vm->cpu.ip = 0x218Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x218Du; break;
        case 0x218Du:
            vm->cpu.ip = 0x218Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3200u))));
            pc = 0x2191u; break;
        case 0x2191u:
            vm->cpu.ip = 0x2191u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x2193u; break;
        case 0x2193u:
            vm->cpu.ip = 0x2193u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2195u; break;
        case 0x2195u:
            vm->cpu.ip = 0x2195u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x2198u; break;
        case 0x2198u:
            vm->cpu.ip = 0x2198u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x219Au; break;
        case 0x219Au:
            vm->cpu.ip = 0x219Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x219Bu; break;
        case 0x219Bu:
            vm->cpu.ip = 0x219Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x219Du; break;
        case 0x219Du:
            vm->cpu.ip = 0x219Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x219Eu; break;
        case 0x219Eu:
            vm->cpu.ip = 0x219Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x21A0u; break;
        case 0x21A0u:
            vm->cpu.ip = 0x21A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21A1u; break;
        case 0x21A1u:
            vm->cpu.ip = 0x21A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x21A5u; break;
        case 0x21A5u:
            vm->cpu.ip = 0x21A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x21A9u; break;
        case 0x21A9u:
            vm->cpu.ip = 0x21A9u;
            st = pr_vm_call_far(vm, 0x21AEu, 0x03DBu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21AEu:
            vm->cpu.ip = 0x21AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x21B1u; break;
        case 0x21B1u:
            vm->cpu.ip = 0x21B1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x21B4u; break;
        case 0x21B4u:
            vm->cpu.ip = 0x21B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x21B6u; break;
        case 0x21B6u:
            vm->cpu.ip = 0x21B6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x21B9u; break;
        case 0x21B9u:
            vm->cpu.ip = 0x21B9u;
            pc = pr_cc_a(&vm->cpu) ? 0x21FFu : 0x21BBu; break;
        case 0x21BBu:
            vm->cpu.ip = 0x21BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x21BEu; break;
        case 0x21BEu:
            vm->cpu.ip = 0x21BEu;
            pc = 0x21C3u; break;
        case 0x21C0u:
            vm->cpu.ip = 0x21C0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21C3u; break;
        case 0x21C3u:
            vm->cpu.ip = 0x21C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x21C6u; break;
        case 0x21C6u:
            vm->cpu.ip = 0x21C6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x21C8u; break;
        case 0x21C8u:
            vm->cpu.ip = 0x21C8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x21CAu; break;
        case 0x21CAu:
            vm->cpu.ip = 0x21CAu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x21CCu; break;
        case 0x21CCu:
            vm->cpu.ip = 0x21CCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x21D0u; break;
        case 0x21D0u:
            vm->cpu.ip = 0x21D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x21D4u; break;
        case 0x21D4u:
            vm->cpu.ip = 0x21D4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x21D6u; break;
        case 0x21D6u:
            vm->cpu.ip = 0x21D6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x21D8u; break;
        case 0x21D8u:
            vm->cpu.ip = 0x21D8u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x21DAu; break;
        case 0x21DAu:
            vm->cpu.ip = 0x21DAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x21DCu; break;
        case 0x21DCu:
            vm->cpu.ip = 0x21DCu;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x21E0u; break;
        case 0x21E0u:
            vm->cpu.ip = 0x21E0u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x21E4u; break;
        case 0x21E4u:
            vm->cpu.ip = 0x21E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x21E7u; break;
        case 0x21E7u:
            vm->cpu.ip = 0x21E7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x21E9u; break;
        case 0x21E9u:
            vm->cpu.ip = 0x21E9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x21EBu; break;
        case 0x21EBu:
            vm->cpu.ip = 0x21EBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x21EDu; break;
        case 0x21EDu:
            vm->cpu.ip = 0x21EDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x21EFu; break;
        case 0x21EFu:
            vm->cpu.ip = 0x21EFu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.cx));
            pc = 0x21F3u; break;
        case 0x21F3u:
            vm->cpu.ip = 0x21F3u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.bx));
            pc = 0x21F7u; break;
        case 0x21F7u:
            vm->cpu.ip = 0x21F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x21FAu; break;
        case 0x21FAu:
            vm->cpu.ip = 0x21FAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x21FDu; break;
        case 0x21FDu:
            vm->cpu.ip = 0x21FDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x21C0u : 0x21FFu; break;
        case 0x21FFu:
            vm->cpu.ip = 0x21FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x2202u; break;
        case 0x2202u:
            vm->cpu.ip = 0x2202u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2205u; break;
        case 0x2205u:
            vm->cpu.ip = 0x2205u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x220Au; break;
        case 0x220Au:
            vm->cpu.ip = 0x220Au;
            pc = 0x2213u; break;
        case 0x220Cu:
            vm->cpu.ip = 0x220Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x220Fu; break;
        case 0x220Fu:
            vm->cpu.ip = 0x220Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x2213u; break;
        case 0x2213u:
            vm->cpu.ip = 0x2213u;
            pc = 0x23EFu; break;
        case 0x2216u:
            vm->cpu.ip = 0x2216u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x2218u; break;
        case 0x2218u:
            vm->cpu.ip = 0x2218u;
            pc = pr_cc_ae(&vm->cpu) ? 0x221Du : 0x221Au; break;
        case 0x221Au:
            vm->cpu.ip = 0x221Au;
            pc = 0x22D6u; break;
        case 0x221Du:
            vm->cpu.ip = 0x221Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x221Fu; break;
        case 0x221Fu:
            vm->cpu.ip = 0x221Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x2224u : 0x2221u; break;
        case 0x2221u:
            vm->cpu.ip = 0x2221u;
            pc = 0x22D6u; break;
        case 0x2224u:
            vm->cpu.ip = 0x2224u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x2227u; break;
        case 0x2227u:
            vm->cpu.ip = 0x2227u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2228u; break;
        case 0x2228u:
            vm->cpu.ip = 0x2228u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x222Bu; break;
        case 0x222Bu:
            vm->cpu.ip = 0x222Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x222Cu; break;
        case 0x222Cu:
            vm->cpu.ip = 0x222Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x222Eu; break;
        case 0x222Eu:
            vm->cpu.ip = 0x222Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x222Fu; break;
        case 0x222Fu:
            vm->cpu.ip = 0x222Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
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
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2235u; break;
        case 0x2235u:
            vm->cpu.ip = 0x2235u;
            st = pr_vm_call_near(vm, 0x2238u, 0x1E16u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2238u:
            vm->cpu.ip = 0x2238u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x223Au; break;
        case 0x223Au:
            vm->cpu.ip = 0x223Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x223Fu : 0x223Cu; break;
        case 0x223Cu:
            vm->cpu.ip = 0x223Cu;
            pc = 0x22CCu; break;
        case 0x223Fu:
            vm->cpu.ip = 0x223Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x2242u; break;
        case 0x2242u:
            vm->cpu.ip = 0x2242u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2243u; break;
        case 0x2243u:
            vm->cpu.ip = 0x2243u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2246u; break;
        case 0x2246u:
            vm->cpu.ip = 0x2246u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2247u; break;
        case 0x2247u:
            vm->cpu.ip = 0x2247u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x224Au; break;
        case 0x224Au:
            vm->cpu.ip = 0x224Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x224Cu; break;
        case 0x224Cu:
            vm->cpu.ip = 0x224Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x224Eu; break;
        case 0x224Eu:
            vm->cpu.ip = 0x224Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2250u; break;
        case 0x2250u:
            vm->cpu.ip = 0x2250u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2252u; break;
        case 0x2252u:
            vm->cpu.ip = 0x2252u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3200u))));
            pc = 0x2256u; break;
        case 0x2256u:
            vm->cpu.ip = 0x2256u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x07u)));
            pc = 0x2258u; break;
        case 0x2258u:
            vm->cpu.ip = 0x2258u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x225Au; break;
        case 0x225Au:
            vm->cpu.ip = 0x225Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x225Bu; break;
        case 0x225Bu:
            vm->cpu.ip = 0x225Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x225Du; break;
        case 0x225Du:
            vm->cpu.ip = 0x225Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x225Eu; break;
        case 0x225Eu:
            vm->cpu.ip = 0x225Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2260u; break;
        case 0x2260u:
            vm->cpu.ip = 0x2260u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2261u; break;
        case 0x2261u:
            vm->cpu.ip = 0x2261u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x2265u; break;
        case 0x2265u:
            vm->cpu.ip = 0x2265u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x2269u; break;
        case 0x2269u:
            vm->cpu.ip = 0x2269u;
            st = pr_vm_call_far(vm, 0x226Eu, 0x03DBu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x226Eu:
            vm->cpu.ip = 0x226Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x2271u; break;
        case 0x2271u:
            vm->cpu.ip = 0x2271u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2274u; break;
        case 0x2274u:
            vm->cpu.ip = 0x2274u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2276u; break;
        case 0x2276u:
            vm->cpu.ip = 0x2276u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2279u; break;
        case 0x2279u:
            vm->cpu.ip = 0x2279u;
            pc = pr_cc_a(&vm->cpu) ? 0x22BFu : 0x227Bu; break;
        case 0x227Bu:
            vm->cpu.ip = 0x227Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x227Eu; break;
        case 0x227Eu:
            vm->cpu.ip = 0x227Eu;
            pc = 0x2283u; break;
        case 0x2280u:
            vm->cpu.ip = 0x2280u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2283u; break;
        case 0x2283u:
            vm->cpu.ip = 0x2283u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2286u; break;
        case 0x2286u:
            vm->cpu.ip = 0x2286u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2288u; break;
        case 0x2288u:
            vm->cpu.ip = 0x2288u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x228Au; break;
        case 0x228Au:
            vm->cpu.ip = 0x228Au;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x228Cu; break;
        case 0x228Cu:
            vm->cpu.ip = 0x228Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x228Eu; break;
        case 0x228Eu:
            vm->cpu.ip = 0x228Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x2290u; break;
        case 0x2290u:
            vm->cpu.ip = 0x2290u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x2294u; break;
        case 0x2294u:
            vm->cpu.ip = 0x2294u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2296u; break;
        case 0x2296u:
            vm->cpu.ip = 0x2296u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2298u; break;
        case 0x2298u:
            vm->cpu.ip = 0x2298u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x229Au; break;
        case 0x229Au:
            vm->cpu.ip = 0x229Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x229Cu; break;
        case 0x229Cu:
            vm->cpu.ip = 0x229Cu;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x22A0u; break;
        case 0x22A0u:
            vm->cpu.ip = 0x22A0u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x22A4u; break;
        case 0x22A4u:
            vm->cpu.ip = 0x22A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x22A7u; break;
        case 0x22A7u:
            vm->cpu.ip = 0x22A7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x22A9u; break;
        case 0x22A9u:
            vm->cpu.ip = 0x22A9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x22ABu; break;
        case 0x22ABu:
            vm->cpu.ip = 0x22ABu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x22ADu; break;
        case 0x22ADu:
            vm->cpu.ip = 0x22ADu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x22AFu; break;
        case 0x22AFu:
            vm->cpu.ip = 0x22AFu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.cx));
            pc = 0x22B3u; break;
        case 0x22B3u:
            vm->cpu.ip = 0x22B3u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.bx));
            pc = 0x22B7u; break;
        case 0x22B7u:
            vm->cpu.ip = 0x22B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x22BAu; break;
        case 0x22BAu:
            vm->cpu.ip = 0x22BAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x22BDu; break;
        case 0x22BDu:
            vm->cpu.ip = 0x22BDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2280u : 0x22BFu; break;
        case 0x22BFu:
            vm->cpu.ip = 0x22BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x22C2u; break;
        case 0x22C2u:
            vm->cpu.ip = 0x22C2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x22C5u; break;
        case 0x22C5u:
            vm->cpu.ip = 0x22C5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x22CAu; break;
        case 0x22CAu:
            vm->cpu.ip = 0x22CAu;
            pc = 0x22D3u; break;
        case 0x22CCu:
            vm->cpu.ip = 0x22CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x22CFu; break;
        case 0x22CFu:
            vm->cpu.ip = 0x22CFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x22D3u; break;
        case 0x22D3u:
            vm->cpu.ip = 0x22D3u;
            pc = 0x23EFu; break;
        case 0x22D6u:
            vm->cpu.ip = 0x22D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x22D9u; break;
        case 0x22D9u:
            vm->cpu.ip = 0x22D9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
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
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3200u))));
            pc = 0x22E5u; break;
        case 0x22E5u:
            vm->cpu.ip = 0x22E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x03u)));
            pc = 0x22E7u; break;
        case 0x22E7u:
            vm->cpu.ip = 0x22E7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x22E9u; break;
        case 0x22E9u:
            vm->cpu.ip = 0x22E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x22EAu; break;
        case 0x22EAu:
            vm->cpu.ip = 0x22EAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x22EDu; break;
        case 0x22EDu:
            vm->cpu.ip = 0x22EDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x22F1u; break;
        case 0x22F1u:
            vm->cpu.ip = 0x22F1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x22F5u; break;
        case 0x22F5u:
            vm->cpu.ip = 0x22F5u;
            pc = pr_cc_a(&vm->cpu) ? 0x22FAu : 0x22F7u; break;
        case 0x22F7u:
            vm->cpu.ip = 0x22F7u;
            pc = 0x23DCu; break;
        case 0x22FAu:
            vm->cpu.ip = 0x22FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x22FDu; break;
        case 0x22FDu:
            vm->cpu.ip = 0x22FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22FEu; break;
        case 0x22FEu:
            vm->cpu.ip = 0x22FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x2301u; break;
        case 0x2301u:
            vm->cpu.ip = 0x2301u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2302u; break;
        case 0x2302u:
            vm->cpu.ip = 0x2302u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2304u; break;
        case 0x2304u:
            vm->cpu.ip = 0x2304u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2305u; break;
        case 0x2305u:
            vm->cpu.ip = 0x2305u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x2308u; break;
        case 0x2308u:
            vm->cpu.ip = 0x2308u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2309u; break;
        case 0x2309u:
            vm->cpu.ip = 0x2309u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x230Au; break;
        case 0x230Au:
            vm->cpu.ip = 0x230Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x230Bu; break;
        case 0x230Bu:
            vm->cpu.ip = 0x230Bu;
            st = pr_vm_call_near(vm, 0x230Eu, 0x1E16u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x230Eu:
            vm->cpu.ip = 0x230Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2310u; break;
        case 0x2310u:
            vm->cpu.ip = 0x2310u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2315u : 0x2312u; break;
        case 0x2312u:
            vm->cpu.ip = 0x2312u;
            pc = 0x23D6u; break;
        case 0x2315u:
            vm->cpu.ip = 0x2315u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x00u));
            pc = 0x2319u; break;
        case 0x2319u:
            vm->cpu.ip = 0x2319u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x231Cu; break;
        case 0x231Cu:
            vm->cpu.ip = 0x231Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x231Fu; break;
        case 0x231Fu:
            vm->cpu.ip = 0x231Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2321u; break;
        case 0x2321u:
            vm->cpu.ip = 0x2321u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2324u; break;
        case 0x2324u:
            vm->cpu.ip = 0x2324u;
            pc = pr_cc_a(&vm->cpu) ? 0x2357u : 0x2326u; break;
        case 0x2326u:
            vm->cpu.ip = 0x2326u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2329u; break;
        case 0x2329u:
            vm->cpu.ip = 0x2329u;
            pc = 0x232Eu; break;
        case 0x232Bu:
            vm->cpu.ip = 0x232Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x232Eu; break;
        case 0x232Eu:
            vm->cpu.ip = 0x232Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2331u; break;
        case 0x2331u:
            vm->cpu.ip = 0x2331u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2333u; break;
        case 0x2333u:
            vm->cpu.ip = 0x2333u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2335u; break;
        case 0x2335u:
            vm->cpu.ip = 0x2335u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2337u; break;
        case 0x2337u:
            vm->cpu.ip = 0x2337u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2339u; break;
        case 0x2339u:
            vm->cpu.ip = 0x2339u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x233Du; break;
        case 0x233Du:
            vm->cpu.ip = 0x233Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x2341u; break;
        case 0x2341u:
            vm->cpu.ip = 0x2341u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x2344u; break;
        case 0x2344u:
            vm->cpu.ip = 0x2344u;
            pc = pr_cc_ne(&vm->cpu) ? 0x234Fu : 0x2346u; break;
        case 0x2346u:
            vm->cpu.ip = 0x2346u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2349u; break;
        case 0x2349u:
            vm->cpu.ip = 0x2349u;
            pc = pr_cc_ne(&vm->cpu) ? 0x234Fu : 0x234Bu; break;
        case 0x234Bu:
            vm->cpu.ip = 0x234Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x01u));
            pc = 0x234Fu; break;
        case 0x234Fu:
            vm->cpu.ip = 0x234Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2352u; break;
        case 0x2352u:
            vm->cpu.ip = 0x2352u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2355u; break;
        case 0x2355u:
            vm->cpu.ip = 0x2355u;
            pc = pr_cc_ne(&vm->cpu) ? 0x232Bu : 0x2357u; break;
        case 0x2357u:
            vm->cpu.ip = 0x2357u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x235Bu; break;
        case 0x235Bu:
            vm->cpu.ip = 0x235Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x237Eu : 0x235Du; break;
        case 0x235Du:
            vm->cpu.ip = 0x235Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2360u; break;
        case 0x2360u:
            vm->cpu.ip = 0x2360u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2363u; break;
        case 0x2363u:
            vm->cpu.ip = 0x2363u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x2366u; break;
        case 0x2366u:
            vm->cpu.ip = 0x2366u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2369u; break;
        case 0x2369u:
            vm->cpu.ip = 0x2369u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x236Bu; break;
        case 0x236Bu:
            vm->cpu.ip = 0x236Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x236Du; break;
        case 0x236Du:
            vm->cpu.ip = 0x236Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x236Fu; break;
        case 0x236Fu:
            vm->cpu.ip = 0x236Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2371u; break;
        case 0x2371u:
            vm->cpu.ip = 0x2371u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.cx));
            pc = 0x2375u; break;
        case 0x2375u:
            vm->cpu.ip = 0x2375u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.bx));
            pc = 0x2379u; break;
        case 0x2379u:
            vm->cpu.ip = 0x2379u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x237Cu; break;
        case 0x237Cu:
            vm->cpu.ip = 0x237Cu;
            pc = 0x239Du; break;
        case 0x237Eu:
            vm->cpu.ip = 0x237Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2382u; break;
        case 0x2382u:
            vm->cpu.ip = 0x2382u;
            pc = pr_cc_ne(&vm->cpu) ? 0x239Au : 0x2384u; break;
        case 0x2384u:
            vm->cpu.ip = 0x2384u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDFu));
            pc = 0x2387u; break;
        case 0x2387u:
            vm->cpu.ip = 0x2387u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2388u; break;
        case 0x2388u:
            vm->cpu.ip = 0x2388u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2389u; break;
        case 0x2389u:
            vm->cpu.ip = 0x2389u;
            vm->cpu.di = (uint16_t)(0x20ADu);
            pc = 0x238Cu; break;
        case 0x238Cu:
            vm->cpu.ip = 0x238Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x238Du; break;
        case 0x238Du:
            vm->cpu.ip = 0x238Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x238Eu; break;
        case 0x238Eu:
            vm->cpu.ip = 0x238Eu;
            st = pr_vm_call_far(vm, 0x2393u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2393u:
            vm->cpu.ip = 0x2393u;
            st = pr_vm_call_far(vm, 0x2398u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2398u:
            vm->cpu.ip = 0x2398u;
            pc = 0x239Du; break;
        case 0x239Au:
            vm->cpu.ip = 0x239Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x239Du; break;
        case 0x239Du:
            vm->cpu.ip = 0x239Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x23A0u; break;
        case 0x23A0u:
            vm->cpu.ip = 0x23A0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x23A2u; break;
        case 0x23A2u:
            vm->cpu.ip = 0x23A2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x23A4u; break;
        case 0x23A4u:
            vm->cpu.ip = 0x23A4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x23A6u; break;
        case 0x23A6u:
            vm->cpu.ip = 0x23A6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x23A8u; break;
        case 0x23A8u:
            vm->cpu.ip = 0x23A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x23ACu; break;
        case 0x23ACu:
            vm->cpu.ip = 0x23ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x23B0u; break;
        case 0x23B0u:
            vm->cpu.ip = 0x23B0u;
            st = pr_vm_call_far(vm, 0x23B5u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23B5u:
            vm->cpu.ip = 0x23B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23B6u; break;
        case 0x23B6u:
            vm->cpu.ip = 0x23B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x23B9u; break;
        case 0x23B9u:
            vm->cpu.ip = 0x23B9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x23BBu; break;
        case 0x23BBu:
            vm->cpu.ip = 0x23BBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x23BDu; break;
        case 0x23BDu:
            vm->cpu.ip = 0x23BDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x23BFu; break;
        case 0x23BFu:
            vm->cpu.ip = 0x23BFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x23C1u; break;
        case 0x23C1u:
            vm->cpu.ip = 0x23C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x23C5u; break;
        case 0x23C5u:
            vm->cpu.ip = 0x23C5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x23C9u; break;
        case 0x23C9u:
            vm->cpu.ip = 0x23C9u;
            st = pr_vm_call_far(vm, 0x23CEu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23CEu:
            vm->cpu.ip = 0x23CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23CFu; break;
        case 0x23CFu:
            vm->cpu.ip = 0x23CFu;
            st = pr_vm_call_far(vm, 0x23D4u, 0x03E0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23D4u:
            vm->cpu.ip = 0x23D4u;
            pc = 0x23D9u; break;
        case 0x23D6u:
            vm->cpu.ip = 0x23D6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x23D9u; break;
        case 0x23D9u:
            vm->cpu.ip = 0x23D9u;
            pc = 0x22F1u; break;
        case 0x23DCu:
            vm->cpu.ip = 0x23DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x23DFu; break;
        case 0x23DFu:
            vm->cpu.ip = 0x23DFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x23E2u; break;
        case 0x23E2u:
            vm->cpu.ip = 0x23E2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x23E6u; break;
        case 0x23E6u:
            vm->cpu.ip = 0x23E6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x23EFu : 0x23E8u; break;
        case 0x23E8u:
            vm->cpu.ip = 0x23E8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x23EBu; break;
        case 0x23EBu:
            vm->cpu.ip = 0x23EBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x23EFu; break;
        case 0x23EFu:
            vm->cpu.ip = 0x23EFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x23F1u; break;
        case 0x23F1u:
            vm->cpu.ip = 0x23F1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x23F2u; break;
        case 0x23F2u:
            vm->cpu.ip = 0x23F2u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_20c3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_20c3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
