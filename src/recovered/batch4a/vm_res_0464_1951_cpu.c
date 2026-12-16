#include "poolrad/recovered/batch4a_vm.h"

/* RES_0464_1951: canonical_seg=0x0464 entry=0x1951 reachable_end=0x1B52 (513 code B, 513 bound B) */
pr_vm_status pr_vm_body_res_0464_1951(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1951u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1951u:
            vm->cpu.ip = 0x1951u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1952u; break;
        case 0x1952u:
            vm->cpu.ip = 0x1952u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1954u; break;
        case 0x1954u:
            vm->cpu.ip = 0x1954u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Au));
            pc = 0x1957u; break;
        case 0x1957u:
            vm->cpu.ip = 0x1957u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x195Au; break;
        case 0x195Au:
            vm->cpu.ip = 0x195Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x195Du; break;
        case 0x195Du:
            vm->cpu.ip = 0x195Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1962u : 0x195Fu; break;
        case 0x195Fu:
            vm->cpu.ip = 0x195Fu;
            pc = 0x1B4Cu; break;
        case 0x1962u:
            vm->cpu.ip = 0x1962u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1965u; break;
        case 0x1965u:
            vm->cpu.ip = 0x1965u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(vm->cpu.di));
            pc = 0x1968u; break;
        case 0x1968u:
            vm->cpu.ip = 0x1968u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint16_t)(vm->cpu.es));
            pc = 0x196Bu; break;
        case 0x196Bu:
            vm->cpu.ip = 0x196Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x196Eu; break;
        case 0x196Eu:
            vm->cpu.ip = 0x196Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1970u; break;
        case 0x1970u:
            vm->cpu.ip = 0x1970u;
            pc = pr_cc_e(&vm->cpu) ? 0x1975u : 0x1972u; break;
        case 0x1972u:
            vm->cpu.ip = 0x1972u;
            pc = 0x19F2u; break;
        case 0x1975u:
            vm->cpu.ip = 0x1975u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x1978u; break;
        case 0x1978u:
            vm->cpu.ip = 0x1978u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x197Cu; break;
        case 0x197Cu:
            vm->cpu.ip = 0x197Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x197Eu; break;
        case 0x197Eu:
            vm->cpu.ip = 0x197Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1981u; break;
        case 0x1981u:
            vm->cpu.ip = 0x1981u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1983u; break;
        case 0x1983u:
            vm->cpu.ip = 0x1983u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1986u; break;
        case 0x1986u:
            vm->cpu.ip = 0x1986u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1989u; break;
        case 0x1989u:
            vm->cpu.ip = 0x1989u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x198Bu; break;
        case 0x198Bu:
            vm->cpu.ip = 0x198Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x198Du; break;
        case 0x198Du:
            vm->cpu.ip = 0x198Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1990u; break;
        case 0x1990u:
            vm->cpu.ip = 0x1990u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1993u; break;
        case 0x1993u:
            vm->cpu.ip = 0x1993u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x1996u; break;
        case 0x1996u:
            vm->cpu.ip = 0x1996u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1999u; break;
        case 0x1999u:
            vm->cpu.ip = 0x1999u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x199Au; break;
        case 0x199Au:
            vm->cpu.ip = 0x199Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x199Du; break;
        case 0x199Du:
            vm->cpu.ip = 0x199Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x19A0u; break;
        case 0x19A0u:
            vm->cpu.ip = 0x19A0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x19A2u; break;
        case 0x19A2u:
            vm->cpu.ip = 0x19A2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x19A5u; break;
        case 0x19A5u:
            vm->cpu.ip = 0x19A5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x19A8u; break;
        case 0x19A8u:
            vm->cpu.ip = 0x19A8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint16_t)(vm->cpu.ax));
            pc = 0x19ABu; break;
        case 0x19ABu:
            vm->cpu.ip = 0x19ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x19AEu; break;
        case 0x19AEu:
            vm->cpu.ip = 0x19AEu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x19B1u; break;
        case 0x19B1u:
            vm->cpu.ip = 0x19B1u;
            pc = pr_cc_g(&vm->cpu) ? 0x19EFu : 0x19B3u; break;
        case 0x19B3u:
            vm->cpu.ip = 0x19B3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x19B6u; break;
        case 0x19B6u:
            vm->cpu.ip = 0x19B6u;
            pc = 0x19BBu; break;
        case 0x19B8u:
            vm->cpu.ip = 0x19B8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x19BBu; break;
        case 0x19BBu:
            vm->cpu.ip = 0x19BBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x19BEu; break;
        case 0x19BEu:
            vm->cpu.ip = 0x19BEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x19C1u; break;
        case 0x19C1u:
            vm->cpu.ip = 0x19C1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x19C3u; break;
        case 0x19C3u:
            vm->cpu.ip = 0x19C3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x19C7u; break;
        case 0x19C7u:
            vm->cpu.ip = 0x19C7u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x19C8u; break;
        case 0x19C8u:
            vm->cpu.ip = 0x19C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19C9u; break;
        case 0x19C9u:
            vm->cpu.ip = 0x19C9u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x19CCu; break;
        case 0x19CCu:
            vm->cpu.ip = 0x19CCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x19CEu; break;
        case 0x19CEu:
            vm->cpu.ip = 0x19CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4EC0u)));
            pc = 0x19D2u; break;
        case 0x19D2u:
            vm->cpu.ip = 0x19D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D3u; break;
        case 0x19D3u:
            vm->cpu.ip = 0x19D3u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x19D7u; break;
        case 0x19D7u:
            vm->cpu.ip = 0x19D7u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x19D8u; break;
        case 0x19D8u:
            vm->cpu.ip = 0x19D8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19D9u; break;
        case 0x19D9u:
            vm->cpu.ip = 0x19D9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x19DCu; break;
        case 0x19DCu:
            vm->cpu.ip = 0x19DCu;
            st = pr_vm_call_far(vm, 0x19E1u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19E1u:
            vm->cpu.ip = 0x19E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x19E4u; break;
        case 0x19E4u:
            vm->cpu.ip = 0x19E4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x19E7u; break;
        case 0x19E7u:
            vm->cpu.ip = 0x19E7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x19EAu; break;
        case 0x19EAu:
            vm->cpu.ip = 0x19EAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x19EDu; break;
        case 0x19EDu:
            vm->cpu.ip = 0x19EDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x19B8u : 0x19EFu; break;
        case 0x19EFu:
            vm->cpu.ip = 0x19EFu;
            pc = 0x1B4Cu; break;
        case 0x19F2u:
            vm->cpu.ip = 0x19F2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x19F4u; break;
        case 0x19F4u:
            vm->cpu.ip = 0x19F4u;
            pc = pr_cc_e(&vm->cpu) ? 0x19F9u : 0x19F6u; break;
        case 0x19F6u:
            vm->cpu.ip = 0x19F6u;
            pc = 0x1AC7u; break;
        case 0x19F9u:
            vm->cpu.ip = 0x19F9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x19FBu; break;
        case 0x19FBu:
            vm->cpu.ip = 0x19FBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x19FEu; break;
        case 0x19FEu:
            vm->cpu.ip = 0x19FEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1A01u; break;
        case 0x1A01u:
            vm->cpu.ip = 0x1A01u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x1A03u; break;
        case 0x1A03u:
            vm->cpu.ip = 0x1A03u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1A05u; break;
        case 0x1A05u:
            vm->cpu.ip = 0x1A05u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A08u; break;
        case 0x1A08u:
            vm->cpu.ip = 0x1A08u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1A0Bu; break;
        case 0x1A0Bu:
            vm->cpu.ip = 0x1A0Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x1A0Eu; break;
        case 0x1A0Eu:
            vm->cpu.ip = 0x1A0Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1A11u; break;
        case 0x1A11u:
            vm->cpu.ip = 0x1A11u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1A12u; break;
        case 0x1A12u:
            vm->cpu.ip = 0x1A12u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A15u; break;
        case 0x1A15u:
            vm->cpu.ip = 0x1A15u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1A18u; break;
        case 0x1A18u:
            vm->cpu.ip = 0x1A18u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1A1Bu; break;
        case 0x1A1Bu:
            vm->cpu.ip = 0x1A1Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1A1Eu; break;
        case 0x1A1Eu:
            vm->cpu.ip = 0x1A1Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x1A21u; break;
        case 0x1A21u:
            vm->cpu.ip = 0x1A21u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x1A25u; break;
        case 0x1A25u:
            vm->cpu.ip = 0x1A25u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1A26u; break;
        case 0x1A26u:
            vm->cpu.ip = 0x1A26u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A29u; break;
        case 0x1A29u:
            vm->cpu.ip = 0x1A29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1A2Bu; break;
        case 0x1A2Bu:
            vm->cpu.ip = 0x1A2Bu;
            vm->cpu.dx = (uint16_t)(0x03C4u);
            pc = 0x1A2Eu; break;
        case 0x1A2Eu:
            vm->cpu.ip = 0x1A2Eu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1A2Fu; break;
        case 0x1A2Fu:
            vm->cpu.ip = 0x1A2Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1A32u; break;
        case 0x1A32u:
            vm->cpu.ip = 0x1A32u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A35u; break;
        case 0x1A35u:
            vm->cpu.ip = 0x1A35u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1A38u; break;
        case 0x1A38u:
            vm->cpu.ip = 0x1A38u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x1A3Bu; break;
        case 0x1A3Bu:
            vm->cpu.ip = 0x1A3Bu;
            pc = pr_cc_le(&vm->cpu) ? 0x1A40u : 0x1A3Du; break;
        case 0x1A3Du:
            vm->cpu.ip = 0x1A3Du;
            pc = 0x1ABEu; break;
        case 0x1A40u:
            vm->cpu.ip = 0x1A40u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1A43u; break;
        case 0x1A43u:
            vm->cpu.ip = 0x1A43u;
            pc = 0x1A48u; break;
        case 0x1A45u:
            vm->cpu.ip = 0x1A45u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1A48u; break;
        case 0x1A48u:
            vm->cpu.ip = 0x1A48u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1A4Bu; break;
        case 0x1A4Bu:
            vm->cpu.ip = 0x1A4Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A4Eu; break;
        case 0x1A4Eu:
            vm->cpu.ip = 0x1A4Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1A51u; break;
        case 0x1A51u:
            vm->cpu.ip = 0x1A51u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x1A54u; break;
        case 0x1A54u:
            vm->cpu.ip = 0x1A54u;
            pc = pr_cc_g(&vm->cpu) ? 0x1AB6u : 0x1A56u; break;
        case 0x1A56u:
            vm->cpu.ip = 0x1A56u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1A59u; break;
        case 0x1A59u:
            vm->cpu.ip = 0x1A59u;
            pc = 0x1A5Eu; break;
        case 0x1A5Bu:
            vm->cpu.ip = 0x1A5Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1A5Eu; break;
        case 0x1A5Eu:
            vm->cpu.ip = 0x1A5Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x00u));
            pc = 0x1A62u; break;
        case 0x1A62u:
            vm->cpu.ip = 0x1A62u;
            pc = 0x1A67u; break;
        case 0x1A64u:
            vm->cpu.ip = 0x1A64u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1A67u; break;
        case 0x1A67u:
            vm->cpu.ip = 0x1A67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1A6Au; break;
        case 0x1A6Au:
            vm->cpu.ip = 0x1A6Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1A6Cu; break;
        case 0x1A6Cu:
            vm->cpu.ip = 0x1A6Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A6Eu; break;
        case 0x1A6Eu:
            vm->cpu.ip = 0x1A6Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25F6u))));
            pc = 0x1A72u; break;
        case 0x1A72u:
            vm->cpu.ip = 0x1A72u;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x1A75u; break;
        case 0x1A75u:
            vm->cpu.ip = 0x1A75u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1A76u; break;
        case 0x1A76u:
            vm->cpu.ip = 0x1A76u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1A79u; break;
        case 0x1A79u:
            vm->cpu.ip = 0x1A79u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1A7Cu; break;
        case 0x1A7Cu:
            vm->cpu.ip = 0x1A7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1A7Eu; break;
        case 0x1A7Eu:
            vm->cpu.ip = 0x1A7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x1A82u; break;
        case 0x1A82u:
            vm->cpu.ip = 0x1A82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A83u; break;
        case 0x1A83u:
            vm->cpu.ip = 0x1A83u;
            vm->cpu.ax = (uint16_t)(0xA000u);
            pc = 0x1A86u; break;
        case 0x1A86u:
            vm->cpu.ip = 0x1A86u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A87u; break;
        case 0x1A87u:
            vm->cpu.ip = 0x1A87u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1A8Au; break;
        case 0x1A8Au:
            vm->cpu.ip = 0x1A8Au;
            pr_vm_cwd(vm);
            pc = 0x1A8Bu; break;
        case 0x1A8Bu:
            vm->cpu.ip = 0x1A8Bu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1A8Du; break;
        case 0x1A8Du:
            vm->cpu.ip = 0x1A8Du;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x1A8Fu; break;
        case 0x1A8Fu:
            vm->cpu.ip = 0x1A8Fu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1A92u; break;
        case 0x1A92u:
            vm->cpu.ip = 0x1A92u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1A94u; break;
        case 0x1A94u:
            vm->cpu.ip = 0x1A94u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5050u)));
            pc = 0x1A98u; break;
        case 0x1A98u:
            vm->cpu.ip = 0x1A98u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1A9Au; break;
        case 0x1A9Au:
            vm->cpu.ip = 0x1A9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1A9Cu; break;
        case 0x1A9Cu:
            vm->cpu.ip = 0x1A9Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x1A9Eu; break;
        case 0x1A9Eu:
            vm->cpu.ip = 0x1A9Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1AA0u; break;
        case 0x1AA0u:
            vm->cpu.ip = 0x1AA0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1AA1u; break;
        case 0x1AA1u:
            vm->cpu.ip = 0x1AA1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ax = (uint16_t)(_v); }
            pc = 0x1AA2u; break;
        case 0x1AA2u:
            vm->cpu.ip = 0x1AA2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1AA5u; break;
        case 0x1AA5u:
            vm->cpu.ip = 0x1AA5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1AA8u; break;
        case 0x1AA8u:
            vm->cpu.ip = 0x1AA8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x1AACu; break;
        case 0x1AACu:
            vm->cpu.ip = 0x1AACu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A64u : 0x1AAEu; break;
        case 0x1AAEu:
            vm->cpu.ip = 0x1AAEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1AB1u; break;
        case 0x1AB1u:
            vm->cpu.ip = 0x1AB1u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x1AB4u; break;
        case 0x1AB4u:
            vm->cpu.ip = 0x1AB4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A5Bu : 0x1AB6u; break;
        case 0x1AB6u:
            vm->cpu.ip = 0x1AB6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1AB9u; break;
        case 0x1AB9u:
            vm->cpu.ip = 0x1AB9u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x1ABCu; break;
        case 0x1ABCu:
            vm->cpu.ip = 0x1ABCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A45u : 0x1ABEu; break;
        case 0x1ABEu:
            vm->cpu.ip = 0x1ABEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1AC0u; break;
        case 0x1AC0u:
            vm->cpu.ip = 0x1AC0u;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x1AC3u; break;
        case 0x1AC3u:
            vm->cpu.ip = 0x1AC3u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x1AC4u; break;
        case 0x1AC4u:
            vm->cpu.ip = 0x1AC4u;
            pc = 0x1B4Cu; break;
        case 0x1AC7u:
            vm->cpu.ip = 0x1AC7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1AC9u; break;
        case 0x1AC9u:
            vm->cpu.ip = 0x1AC9u;
            pc = pr_cc_e(&vm->cpu) ? 0x1ACEu : 0x1ACBu; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            pc = 0x1B4Cu; break;
        case 0x1ACEu:
            vm->cpu.ip = 0x1ACEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x1AD1u; break;
        case 0x1AD1u:
            vm->cpu.ip = 0x1AD1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1AD5u; break;
        case 0x1AD5u:
            vm->cpu.ip = 0x1AD5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1AD7u; break;
        case 0x1AD7u:
            vm->cpu.ip = 0x1AD7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1AD9u; break;
        case 0x1AD9u:
            vm->cpu.ip = 0x1AD9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1ADCu; break;
        case 0x1ADCu:
            vm->cpu.ip = 0x1ADCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1ADEu; break;
        case 0x1ADEu:
            vm->cpu.ip = 0x1ADEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AE1u; break;
        case 0x1AE1u:
            vm->cpu.ip = 0x1AE1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1AE4u; break;
        case 0x1AE4u:
            vm->cpu.ip = 0x1AE4u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x1AE6u; break;
        case 0x1AE6u:
            vm->cpu.ip = 0x1AE6u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1AE8u; break;
        case 0x1AE8u:
            vm->cpu.ip = 0x1AE8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AEBu; break;
        case 0x1AEBu:
            vm->cpu.ip = 0x1AEBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1AEEu; break;
        case 0x1AEEu:
            vm->cpu.ip = 0x1AEEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x1AF1u; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1AF4u; break;
        case 0x1AF4u:
            vm->cpu.ip = 0x1AF4u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1AF5u; break;
        case 0x1AF5u:
            vm->cpu.ip = 0x1AF5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AF8u; break;
        case 0x1AF8u:
            vm->cpu.ip = 0x1AF8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1AFBu; break;
        case 0x1AFBu:
            vm->cpu.ip = 0x1AFBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1AFDu; break;
        case 0x1AFDu:
            vm->cpu.ip = 0x1AFDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1AFFu; break;
        case 0x1AFFu:
            vm->cpu.ip = 0x1AFFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1B02u; break;
        case 0x1B02u:
            vm->cpu.ip = 0x1B02u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1B05u; break;
        case 0x1B05u:
            vm->cpu.ip = 0x1B05u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B08u; break;
        case 0x1B08u:
            vm->cpu.ip = 0x1B08u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B0Bu; break;
        case 0x1B0Bu:
            vm->cpu.ip = 0x1B0Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x1B0Eu; break;
        case 0x1B0Eu:
            vm->cpu.ip = 0x1B0Eu;
            pc = pr_cc_g(&vm->cpu) ? 0x1B4Cu : 0x1B10u; break;
        case 0x1B10u:
            vm->cpu.ip = 0x1B10u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1B13u; break;
        case 0x1B13u:
            vm->cpu.ip = 0x1B13u;
            pc = 0x1B18u; break;
        case 0x1B15u:
            vm->cpu.ip = 0x1B15u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1B18u; break;
        case 0x1B18u:
            vm->cpu.ip = 0x1B18u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1B1Bu; break;
        case 0x1B1Bu:
            vm->cpu.ip = 0x1B1Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1B1Eu; break;
        case 0x1B1Eu:
            vm->cpu.ip = 0x1B1Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B20u; break;
        case 0x1B20u:
            vm->cpu.ip = 0x1B20u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x1B24u; break;
        case 0x1B24u:
            vm->cpu.ip = 0x1B24u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1B25u; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B26u; break;
        case 0x1B26u:
            vm->cpu.ip = 0x1B26u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B29u; break;
        case 0x1B29u:
            vm->cpu.ip = 0x1B29u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1B2Bu; break;
        case 0x1B2Bu:
            vm->cpu.ip = 0x1B2Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x51E0u)));
            pc = 0x1B2Fu; break;
        case 0x1B2Fu:
            vm->cpu.ip = 0x1B2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B30u; break;
        case 0x1B30u:
            vm->cpu.ip = 0x1B30u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1B33u; break;
        case 0x1B33u:
            vm->cpu.ip = 0x1B33u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1B34u; break;
        case 0x1B34u:
            vm->cpu.ip = 0x1B34u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1B35u; break;
        case 0x1B35u:
            vm->cpu.ip = 0x1B35u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B36u; break;
        case 0x1B36u:
            vm->cpu.ip = 0x1B36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1B39u; break;
        case 0x1B39u:
            vm->cpu.ip = 0x1B39u;
            st = pr_vm_call_far(vm, 0x1B3Eu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B3Eu:
            vm->cpu.ip = 0x1B3Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1B41u; break;
        case 0x1B41u:
            vm->cpu.ip = 0x1B41u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1B44u; break;
        case 0x1B44u:
            vm->cpu.ip = 0x1B44u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B47u; break;
        case 0x1B47u:
            vm->cpu.ip = 0x1B47u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x1B4Au; break;
        case 0x1B4Au:
            vm->cpu.ip = 0x1B4Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B15u : 0x1B4Cu; break;
        case 0x1B4Cu:
            vm->cpu.ip = 0x1B4Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1B4Eu; break;
        case 0x1B4Eu:
            vm->cpu.ip = 0x1B4Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1B4Fu; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0464_1951(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0464_1951(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
