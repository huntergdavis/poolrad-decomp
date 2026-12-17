#include "poolrad/batch16d_vm.h"

/* OVL_0086_206F: canonical_seg=0x0086 entry=0x206F reachable_end=0x220F (416 code B, 424 bound B) */
pr_vm_status pr_vm_body_ovl_0086_206f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x206Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x206Fu:
            vm->cpu.ip = 0x206Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2070u; break;
        case 0x2070u:
            vm->cpu.ip = 0x2070u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2072u; break;
        case 0x2072u:
            vm->cpu.ip = 0x2072u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x2075u; break;
        case 0x2075u:
            vm->cpu.ip = 0x2075u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x207Au; break;
        case 0x207Au:
            vm->cpu.ip = 0x207Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x207Du; break;
        case 0x207Du:
            vm->cpu.ip = 0x207Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x207Eu; break;
        case 0x207Eu:
            vm->cpu.ip = 0x207Eu;
            st = pr_vm_call_far(vm, 0x2083u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2083u:
            vm->cpu.ip = 0x2083u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2086u; break;
        case 0x2086u:
            vm->cpu.ip = 0x2086u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(0x00u));
            pc = 0x208Bu; break;
        case 0x208Bu:
            vm->cpu.ip = 0x208Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x208Eu; break;
        case 0x208Eu:
            vm->cpu.ip = 0x208Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x2092u; break;
        case 0x2092u:
            vm->cpu.ip = 0x2092u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x2095u; break;
        case 0x2095u:
            vm->cpu.ip = 0x2095u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x2098u; break;
        case 0x2098u:
            vm->cpu.ip = 0x2098u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x209Bu; break;
        case 0x209Bu:
            vm->cpu.ip = 0x209Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x209Eu; break;
        case 0x209Eu:
            vm->cpu.ip = 0x209Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x20A3u : 0x20A0u; break;
        case 0x20A0u:
            vm->cpu.ip = 0x20A0u;
            pc = 0x220Bu; break;
        case 0x20A3u:
            vm->cpu.ip = 0x20A3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x20A7u; break;
        case 0x20A7u:
            vm->cpu.ip = 0x20A7u;
            pc = pr_cc_a(&vm->cpu) ? 0x20ACu : 0x20A9u; break;
        case 0x20A9u:
            vm->cpu.ip = 0x20A9u;
            pc = 0x220Bu; break;
        case 0x20ACu:
            vm->cpu.ip = 0x20ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x20AFu; break;
        case 0x20AFu:
            vm->cpu.ip = 0x20AFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x20B5u; break;
        case 0x20B5u:
            vm->cpu.ip = 0x20B5u;
            pc = pr_cc_e(&vm->cpu) ? 0x20BAu : 0x20B7u; break;
        case 0x20B7u:
            vm->cpu.ip = 0x20B7u;
            pc = 0x21F5u; break;
        case 0x20BAu:
            vm->cpu.ip = 0x20BAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x20BDu; break;
        case 0x20BDu:
            vm->cpu.ip = 0x20BDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x009Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x20C3u; break;
        case 0x20C3u:
            vm->cpu.ip = 0x20C3u;
            pc = pr_cc_e(&vm->cpu) ? 0x20C8u : 0x20C5u; break;
        case 0x20C5u:
            vm->cpu.ip = 0x20C5u;
            pc = 0x21F5u; break;
        case 0x20C8u:
            vm->cpu.ip = 0x20C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x20CBu; break;
        case 0x20CBu:
            vm->cpu.ip = 0x20CBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x20CEu; break;
        case 0x20CEu:
            vm->cpu.ip = 0x20CEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x20D1u; break;
        case 0x20D1u:
            vm->cpu.ip = 0x20D1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x20D4u; break;
        case 0x20D4u:
            vm->cpu.ip = 0x20D4u;
            st = pr_vm_call_far(vm, 0x20D9u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20D9u:
            vm->cpu.ip = 0x20D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20DAu; break;
        case 0x20DAu:
            vm->cpu.ip = 0x20DAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x20DDu; break;
        case 0x20DDu:
            vm->cpu.ip = 0x20DDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x20E0u; break;
        case 0x20E0u:
            vm->cpu.ip = 0x20E0u;
            st = pr_vm_call_far(vm, 0x20E5u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20E5u:
            vm->cpu.ip = 0x20E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20E6u; break;
        case 0x20E6u:
            vm->cpu.ip = 0x20E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x20E8u; break;
        case 0x20E8u:
            vm->cpu.ip = 0x20E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20E9u; break;
        case 0x20E9u:
            vm->cpu.ip = 0x20E9u;
            st = pr_vm_call_far(vm, 0x20EEu, 0x03E0u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20EEu:
            vm->cpu.ip = 0x20EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x20F0u; break;
        case 0x20F0u:
            vm->cpu.ip = 0x20F0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x20F5u : 0x20F2u; break;
        case 0x20F2u:
            vm->cpu.ip = 0x20F2u;
            pc = 0x21F5u; break;
        case 0x20F5u:
            vm->cpu.ip = 0x20F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x20F8u; break;
        case 0x20F8u:
            vm->cpu.ip = 0x20F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20F9u; break;
        case 0x20F9u:
            vm->cpu.ip = 0x20F9u;
            st = pr_vm_call_far(vm, 0x20FEu, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20FEu:
            vm->cpu.ip = 0x20FEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2100u; break;
        case 0x2100u:
            vm->cpu.ip = 0x2100u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2102u; break;
        case 0x2102u:
            vm->cpu.ip = 0x2102u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2105u; break;
        case 0x2105u:
            vm->cpu.ip = 0x2105u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x210Au; break;
        case 0x210Au:
            vm->cpu.ip = 0x210Au;
            pr_vm_cbw(vm);
            pc = 0x210Bu; break;
        case 0x210Bu:
            vm->cpu.ip = 0x210Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x210Du; break;
        case 0x210Du:
            vm->cpu.ip = 0x210Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x210Fu; break;
        case 0x210Fu:
            vm->cpu.ip = 0x210Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2111u; break;
        case 0x2111u:
            vm->cpu.ip = 0x2111u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2114u; break;
        case 0x2114u:
            vm->cpu.ip = 0x2114u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2118u; break;
        case 0x2118u:
            vm->cpu.ip = 0x2118u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x211Du; break;
        case 0x211Du:
            vm->cpu.ip = 0x211Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2120u; break;
        case 0x2120u:
            vm->cpu.ip = 0x2120u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2125u; break;
        case 0x2125u:
            vm->cpu.ip = 0x2125u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2128u; break;
        case 0x2128u:
            vm->cpu.ip = 0x2128u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Fu), (uint8_t)(0x01u));
            pc = 0x212Eu; break;
        case 0x212Eu:
            vm->cpu.ip = 0x212Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2131u; break;
        case 0x2131u:
            vm->cpu.ip = 0x2131u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0076u), (uint8_t)(0x02u));
            pc = 0x2136u; break;
        case 0x2136u:
            vm->cpu.ip = 0x2136u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2139u; break;
        case 0x2139u:
            vm->cpu.ip = 0x2139u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Bu), (uint8_t)(0x00u));
            pc = 0x213Eu; break;
        case 0x213Eu:
            vm->cpu.ip = 0x213Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2141u; break;
        case 0x2141u:
            vm->cpu.ip = 0x2141u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0072u), (uint8_t)(0x06u));
            pc = 0x2146u; break;
        case 0x2146u:
            vm->cpu.ip = 0x2146u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x214Au; break;
        case 0x214Au:
            vm->cpu.ip = 0x214Au;
            pc = 0x214Fu; break;
        case 0x214Cu:
            vm->cpu.ip = 0x214Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x214Fu; break;
        case 0x214Fu:
            vm->cpu.ip = 0x214Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2152u; break;
        case 0x2152u:
            vm->cpu.ip = 0x2152u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2154u; break;
        case 0x2154u:
            vm->cpu.ip = 0x2154u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2157u; break;
        case 0x2157u:
            vm->cpu.ip = 0x2157u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2159u; break;
        case 0x2159u:
            vm->cpu.ip = 0x2159u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u), (uint8_t)(0x00u));
            pc = 0x215Eu; break;
        case 0x215Eu:
            vm->cpu.ip = 0x215Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x2162u; break;
        case 0x2162u:
            vm->cpu.ip = 0x2162u;
            pc = pr_cc_ne(&vm->cpu) ? 0x214Cu : 0x2164u; break;
        case 0x2164u:
            vm->cpu.ip = 0x2164u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2167u; break;
        case 0x2167u:
            vm->cpu.ip = 0x2167u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x216Du; break;
        case 0x216Du:
            vm->cpu.ip = 0x216Du;
            pc = pr_cc_be(&vm->cpu) ? 0x217Au : 0x216Fu; break;
        case 0x216Fu:
            vm->cpu.ip = 0x216Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2172u; break;
        case 0x2172u:
            vm->cpu.ip = 0x2172u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0084u), (uint8_t)(0xB2u));
            pc = 0x2178u; break;
        case 0x2178u:
            vm->cpu.ip = 0x2178u;
            pc = 0x2183u; break;
        case 0x217Au:
            vm->cpu.ip = 0x217Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x217Du; break;
        case 0x217Du:
            vm->cpu.ip = 0x217Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0084u), (uint8_t)(0xB3u));
            pc = 0x2183u; break;
        case 0x2183u:
            vm->cpu.ip = 0x2183u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2186u; break;
        case 0x2186u:
            vm->cpu.ip = 0x2186u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Fu), (uint8_t)(0x04u));
            pc = 0x218Cu; break;
        case 0x218Cu:
            vm->cpu.ip = 0x218Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2191u; break;
        case 0x2191u:
            vm->cpu.ip = 0x2191u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21A5u : 0x2193u; break;
        case 0x2193u:
            vm->cpu.ip = 0x2193u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2196u; break;
        case 0x2196u:
            vm->cpu.ip = 0x2196u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x219Bu; break;
        case 0x219Bu:
            vm->cpu.ip = 0x219Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x219Du; break;
        case 0x219Du:
            vm->cpu.ip = 0x219Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x21A1u; break;
        case 0x21A1u:
            vm->cpu.ip = 0x21A1u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x21A5u; break;
        case 0x21A5u:
            vm->cpu.ip = 0x21A5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x21A8u; break;
        case 0x21A8u:
            vm->cpu.ip = 0x21A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x21ABu; break;
        case 0x21ABu:
            vm->cpu.ip = 0x21ABu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x21AEu; break;
        case 0x21AEu:
            vm->cpu.ip = 0x21AEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x21B1u; break;
        case 0x21B1u:
            vm->cpu.ip = 0x21B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x21B5u; break;
        case 0x21B5u:
            vm->cpu.ip = 0x21B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21B6u; break;
        case 0x21B6u:
            vm->cpu.ip = 0x21B6u;
            st = pr_vm_call_far(vm, 0x21BBu, 0x00B0u, 0x008Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21BBu:
            vm->cpu.ip = 0x21BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x21BDu; break;
        case 0x21BDu:
            vm->cpu.ip = 0x21BDu;
            pc = pr_cc_e(&vm->cpu) ? 0x21F5u : 0x21BFu; break;
        case 0x21BFu:
            vm->cpu.ip = 0x21BFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x21C2u; break;
        case 0x21C2u:
            vm->cpu.ip = 0x21C2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x21C5u; break;
        case 0x21C5u:
            vm->cpu.ip = 0x21C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x20u));
            pc = 0x21C7u; break;
        case 0x21C7u:
            vm->cpu.ip = 0x21C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21C8u; break;
        case 0x21C8u:
            vm->cpu.ip = 0x21C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x21CAu; break;
        case 0x21CAu:
            vm->cpu.ip = 0x21CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21CFu; break;
        case 0x21CFu:
            vm->cpu.ip = 0x21CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x21D1u; break;
        case 0x21D1u:
            vm->cpu.ip = 0x21D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21D2u; break;
        case 0x21D2u:
            vm->cpu.ip = 0x21D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x21D4u; break;
        case 0x21D4u:
            vm->cpu.ip = 0x21D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21D5u; break;
        case 0x21D5u:
            vm->cpu.ip = 0x21D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x21D7u; break;
        case 0x21D7u:
            vm->cpu.ip = 0x21D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21D8u; break;
        case 0x21D8u:
            vm->cpu.ip = 0x21D8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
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
            vm->cpu.di = (uint16_t)(0x2063u);
            pc = 0x21E0u; break;
        case 0x21E0u:
            vm->cpu.ip = 0x21E0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21E1u; break;
        case 0x21E1u:
            vm->cpu.ip = 0x21E1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21E2u; break;
        case 0x21E2u:
            vm->cpu.ip = 0x21E2u;
            st = pr_vm_call_far(vm, 0x21E7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21E7u:
            vm->cpu.ip = 0x21E7u;
            st = pr_vm_call_far(vm, 0x21ECu, 0x00B0u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21ECu:
            vm->cpu.ip = 0x21ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x21EFu; break;
        case 0x21EFu:
            vm->cpu.ip = 0x21EFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x01u));
            pc = 0x21F5u; break;
        case 0x21F5u:
            vm->cpu.ip = 0x21F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x21F8u; break;
        case 0x21F8u:
            vm->cpu.ip = 0x21F8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x21FDu; break;
        case 0x21FDu:
            vm->cpu.ip = 0x21FDu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x2202u; break;
        case 0x2202u:
            vm->cpu.ip = 0x2202u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x2205u; break;
        case 0x2205u:
            vm->cpu.ip = 0x2205u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x2208u; break;
        case 0x2208u:
            vm->cpu.ip = 0x2208u;
            pc = 0x2098u; break;
        case 0x220Bu:
            vm->cpu.ip = 0x220Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x220Du; break;
        case 0x220Du:
            vm->cpu.ip = 0x220Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x220Eu; break;
        case 0x220Eu:
            vm->cpu.ip = 0x220Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_206f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_206f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
