#include "poolrad/batch16d_vm.h"

/* OVL_0086_295B: canonical_seg=0x0086 entry=0x295B reachable_end=0x2BB7 (604 code B, 604 bound B) */
pr_vm_status pr_vm_body_ovl_0086_295b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x295Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x295Bu:
            vm->cpu.ip = 0x295Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x295Cu; break;
        case 0x295Cu:
            vm->cpu.ip = 0x295Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x295Eu; break;
        case 0x295Eu:
            vm->cpu.ip = 0x295Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0040u));
            pc = 0x2961u; break;
        case 0x2961u:
            vm->cpu.ip = 0x2961u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x2963u; break;
        case 0x2963u:
            vm->cpu.ip = 0x2963u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2964u; break;
        case 0x2964u:
            vm->cpu.ip = 0x2964u;
            st = pr_vm_call_far(vm, 0x2969u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2969u:
            vm->cpu.ip = 0x2969u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x296Cu; break;
        case 0x296Cu:
            vm->cpu.ip = 0x296Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x296Du; break;
        case 0x296Du:
            vm->cpu.ip = 0x296Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2970u; break;
        case 0x2970u:
            vm->cpu.ip = 0x2970u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2971u; break;
        case 0x2971u:
            vm->cpu.ip = 0x2971u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC3u));
            pc = 0x2974u; break;
        case 0x2974u:
            vm->cpu.ip = 0x2974u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2975u; break;
        case 0x2975u:
            vm->cpu.ip = 0x2975u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2976u; break;
        case 0x2976u:
            vm->cpu.ip = 0x2976u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC1u));
            pc = 0x2979u; break;
        case 0x2979u:
            vm->cpu.ip = 0x2979u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x297Au; break;
        case 0x297Au:
            vm->cpu.ip = 0x297Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x297Bu; break;
        case 0x297Bu:
            vm->cpu.ip = 0x297Bu;
            st = pr_vm_call_far(vm, 0x2980u, 0x03E0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2980u:
            vm->cpu.ip = 0x2980u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x01u));
            pc = 0x2984u; break;
        case 0x2984u:
            vm->cpu.ip = 0x2984u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2988u; break;
        case 0x2988u:
            vm->cpu.ip = 0x2988u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x298Cu; break;
        case 0x298Cu:
            vm->cpu.ip = 0x298Cu;
            st = pr_vm_call_far(vm, 0x2991u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2991u:
            vm->cpu.ip = 0x2991u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2994u; break;
        case 0x2994u:
            vm->cpu.ip = 0x2994u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2998u; break;
        case 0x2998u:
            vm->cpu.ip = 0x2998u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x299Cu; break;
        case 0x299Cu:
            vm->cpu.ip = 0x299Cu;
            st = pr_vm_call_far(vm, 0x29A1u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29A1u:
            vm->cpu.ip = 0x29A1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x29A4u; break;
        case 0x29A4u:
            vm->cpu.ip = 0x29A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x29A7u; break;
        case 0x29A7u:
            vm->cpu.ip = 0x29A7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x29AAu; break;
        case 0x29AAu:
            vm->cpu.ip = 0x29AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu))));
            pc = 0x29ADu; break;
        case 0x29ADu:
            vm->cpu.ip = 0x29ADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u)));
            pc = 0x29B1u; break;
        case 0x29B1u:
            vm->cpu.ip = 0x29B1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x29BFu : 0x29B3u; break;
        case 0x29B3u:
            vm->cpu.ip = 0x29B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu))));
            pc = 0x29B6u; break;
        case 0x29B6u:
            vm->cpu.ip = 0x29B6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu)));
            pc = 0x29BAu; break;
        case 0x29BAu:
            vm->cpu.ip = 0x29BAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x29BFu : 0x29BCu; break;
        case 0x29BCu:
            vm->cpu.ip = 0x29BCu;
            pc = 0x2BB1u; break;
        case 0x29BFu:
            vm->cpu.ip = 0x29BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x29C2u; break;
        case 0x29C2u:
            vm->cpu.ip = 0x29C2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x29C4u; break;
        case 0x29C4u:
            vm->cpu.ip = 0x29C4u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x29C6u; break;
        case 0x29C6u:
            vm->cpu.ip = 0x29C6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x29C9u; break;
        case 0x29C9u:
            vm->cpu.ip = 0x29C9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x29CEu; break;
        case 0x29CEu:
            vm->cpu.ip = 0x29CEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x29D2u; break;
        case 0x29D2u:
            vm->cpu.ip = 0x29D2u;
            pc = pr_cc_a(&vm->cpu) ? 0x29D7u : 0x29D4u; break;
        case 0x29D4u:
            vm->cpu.ip = 0x29D4u;
            pc = 0x2BACu; break;
        case 0x29D7u:
            vm->cpu.ip = 0x29D7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE6u));
            pc = 0x29DAu; break;
        case 0x29DAu:
            vm->cpu.ip = 0x29DAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x29DBu; break;
        case 0x29DBu:
            vm->cpu.ip = 0x29DBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29DCu; break;
        case 0x29DCu:
            vm->cpu.ip = 0x29DCu;
            vm->cpu.ax = (uint16_t)(0x001Au);
            pc = 0x29DFu; break;
        case 0x29DFu:
            vm->cpu.ip = 0x29DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29E0u; break;
        case 0x29E0u:
            vm->cpu.ip = 0x29E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x29E2u; break;
        case 0x29E2u:
            vm->cpu.ip = 0x29E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29E3u; break;
        case 0x29E3u:
            vm->cpu.ip = 0x29E3u;
            st = pr_vm_call_far(vm, 0x29E8u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29E8u:
            vm->cpu.ip = 0x29E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x29EBu; break;
        case 0x29EBu:
            vm->cpu.ip = 0x29EBu;
            pr_vm_cbw(vm);
            pc = 0x29ECu; break;
        case 0x29ECu:
            vm->cpu.ip = 0x29ECu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint16_t)(vm->cpu.ax));
            pc = 0x29EFu; break;
        case 0x29EFu:
            vm->cpu.ip = 0x29EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x29F2u; break;
        case 0x29F2u:
            vm->cpu.ip = 0x29F2u;
            pr_vm_cbw(vm);
            pc = 0x29F3u; break;
        case 0x29F3u:
            vm->cpu.ip = 0x29F3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x29F6u; break;
        case 0x29F6u:
            vm->cpu.ip = 0x29F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u))));
            pc = 0x29F9u; break;
        case 0x29F9u:
            vm->cpu.ip = 0x29F9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x29FBu; break;
        case 0x29FBu:
            vm->cpu.ip = 0x29FBu;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x29FDu; break;
        case 0x29FDu:
            vm->cpu.ip = 0x29FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u))));
            pc = 0x2A00u; break;
        case 0x2A00u:
            vm->cpu.ip = 0x2A00u;
            pr_vm_cbw(vm);
            pc = 0x2A01u; break;
        case 0x2A01u:
            vm->cpu.ip = 0x2A01u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2A03u; break;
        case 0x2A03u:
            vm->cpu.ip = 0x2A03u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu))));
            pc = 0x2A06u; break;
        case 0x2A06u:
            vm->cpu.ip = 0x2A06u;
            pr_vm_cbw(vm);
            pc = 0x2A07u; break;
        case 0x2A07u:
            vm->cpu.ip = 0x2A07u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2A09u; break;
        case 0x2A09u:
            vm->cpu.ip = 0x2A09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x2A0Cu; break;
        case 0x2A0Cu:
            vm->cpu.ip = 0x2A0Cu;
            pr_vm_cbw(vm);
            pc = 0x2A0Du; break;
        case 0x2A0Du:
            vm->cpu.ip = 0x2A0Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2A0Fu; break;
        case 0x2A0Fu:
            vm->cpu.ip = 0x2A0Fu;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x2A11u; break;
        case 0x2A11u:
            vm->cpu.ip = 0x2A11u;
            pr_vm_mul16(vm, vm->cpu.bx);
            pc = 0x2A13u; break;
        case 0x2A13u:
            vm->cpu.ip = 0x2A13u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2A15u; break;
        case 0x2A15u:
            vm->cpu.ip = 0x2A15u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x2A18u; break;
        case 0x2A18u:
            vm->cpu.ip = 0x2A18u;
            pr_vm_cbw(vm);
            pc = 0x2A19u; break;
        case 0x2A19u:
            vm->cpu.ip = 0x2A19u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2A1Bu; break;
        case 0x2A1Bu:
            vm->cpu.ip = 0x2A1Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A1Eu; break;
        case 0x2A1Eu:
            vm->cpu.ip = 0x2A1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u))));
            pc = 0x2A21u; break;
        case 0x2A21u:
            vm->cpu.ip = 0x2A21u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2A23u; break;
        case 0x2A23u:
            vm->cpu.ip = 0x2A23u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x2A25u; break;
        case 0x2A25u:
            vm->cpu.ip = 0x2A25u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u))));
            pc = 0x2A28u; break;
        case 0x2A28u:
            vm->cpu.ip = 0x2A28u;
            pr_vm_cbw(vm);
            pc = 0x2A29u; break;
        case 0x2A29u:
            vm->cpu.ip = 0x2A29u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2A2Bu; break;
        case 0x2A2Bu:
            vm->cpu.ip = 0x2A2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu))));
            pc = 0x2A2Eu; break;
        case 0x2A2Eu:
            vm->cpu.ip = 0x2A2Eu;
            pr_vm_cbw(vm);
            pc = 0x2A2Fu; break;
        case 0x2A2Fu:
            vm->cpu.ip = 0x2A2Fu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2A31u; break;
        case 0x2A31u:
            vm->cpu.ip = 0x2A31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2A34u; break;
        case 0x2A34u:
            vm->cpu.ip = 0x2A34u;
            pr_vm_cbw(vm);
            pc = 0x2A35u; break;
        case 0x2A35u:
            vm->cpu.ip = 0x2A35u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2A37u; break;
        case 0x2A37u:
            vm->cpu.ip = 0x2A37u;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x2A39u; break;
        case 0x2A39u:
            vm->cpu.ip = 0x2A39u;
            pr_vm_mul16(vm, vm->cpu.bx);
            pc = 0x2A3Bu; break;
        case 0x2A3Bu:
            vm->cpu.ip = 0x2A3Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2A3Du; break;
        case 0x2A3Du:
            vm->cpu.ip = 0x2A3Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2A40u; break;
        case 0x2A40u:
            vm->cpu.ip = 0x2A40u;
            pr_vm_cbw(vm);
            pc = 0x2A41u; break;
        case 0x2A41u:
            vm->cpu.ip = 0x2A41u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2A43u; break;
        case 0x2A43u:
            vm->cpu.ip = 0x2A43u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A46u; break;
        case 0x2A46u:
            vm->cpu.ip = 0x2A46u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE6u));
            pc = 0x2A49u; break;
        case 0x2A49u:
            vm->cpu.ip = 0x2A49u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A4Au; break;
        case 0x2A4Au:
            vm->cpu.ip = 0x2A4Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A4Bu; break;
        case 0x2A4Bu:
            vm->cpu.ip = 0x2A4Bu;
            st = pr_vm_call_far(vm, 0x2A50u, 0x03DBu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A50u:
            vm->cpu.ip = 0x2A50u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2A53u; break;
        case 0x2A53u:
            vm->cpu.ip = 0x2A53u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2A56u; break;
        case 0x2A56u:
            vm->cpu.ip = 0x2A56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2A59u; break;
        case 0x2A59u:
            vm->cpu.ip = 0x2A59u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2A5Cu; break;
        case 0x2A5Cu:
            vm->cpu.ip = 0x2A5Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u)));
            pc = 0x2A5Fu; break;
        case 0x2A5Fu:
            vm->cpu.ip = 0x2A5Fu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x2A62u; break;
        case 0x2A62u:
            vm->cpu.ip = 0x2A62u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A6Cu : 0x2A64u; break;
        case 0x2A64u:
            vm->cpu.ip = 0x2A64u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2A67u; break;
        case 0x2A67u:
            vm->cpu.ip = 0x2A67u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x2A6Au; break;
        case 0x2A6Au:
            vm->cpu.ip = 0x2A6Au;
            pc = pr_cc_e(&vm->cpu) ? 0x2AC4u : 0x2A6Cu; break;
        case 0x2A6Cu:
            vm->cpu.ip = 0x2A6Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE6u));
            pc = 0x2A6Fu; break;
        case 0x2A6Fu:
            vm->cpu.ip = 0x2A6Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A70u; break;
        case 0x2A70u:
            vm->cpu.ip = 0x2A70u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A71u; break;
        case 0x2A71u:
            vm->cpu.ip = 0x2A71u;
            st = pr_vm_call_far(vm, 0x2A76u, 0x03DBu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A76u:
            vm->cpu.ip = 0x2A76u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2A79u; break;
        case 0x2A79u:
            vm->cpu.ip = 0x2A79u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2A7Cu; break;
        case 0x2A7Cu:
            vm->cpu.ip = 0x2A7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A7Du; break;
        case 0x2A7Du:
            vm->cpu.ip = 0x2A7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2A80u; break;
        case 0x2A80u:
            vm->cpu.ip = 0x2A80u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A81u; break;
        case 0x2A81u:
            vm->cpu.ip = 0x2A81u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC2u));
            pc = 0x2A84u; break;
        case 0x2A84u:
            vm->cpu.ip = 0x2A84u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A85u; break;
        case 0x2A85u:
            vm->cpu.ip = 0x2A85u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A86u; break;
        case 0x2A86u:
            vm->cpu.ip = 0x2A86u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC1u));
            pc = 0x2A89u; break;
        case 0x2A89u:
            vm->cpu.ip = 0x2A89u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A8Au; break;
        case 0x2A8Au:
            vm->cpu.ip = 0x2A8Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A8Bu; break;
        case 0x2A8Bu:
            vm->cpu.ip = 0x2A8Bu;
            st = pr_vm_call_far(vm, 0x2A90u, 0x03E0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A90u:
            vm->cpu.ip = 0x2A90u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2A94u; break;
        case 0x2A94u:
            vm->cpu.ip = 0x2A94u;
            pc = pr_cc_e(&vm->cpu) ? 0x2AC4u : 0x2A96u; break;
        case 0x2A96u:
            vm->cpu.ip = 0x2A96u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2A9Au; break;
        case 0x2A9Au:
            vm->cpu.ip = 0x2A9Au;
            pc = pr_cc_be(&vm->cpu) ? 0x2AA4u : 0x2A9Cu; break;
        case 0x2A9Cu:
            vm->cpu.ip = 0x2A9Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC2u))));
            pc = 0x2A9Fu; break;
        case 0x2A9Fu:
            vm->cpu.ip = 0x2A9Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u)));
            pc = 0x2AA2u; break;
        case 0x2AA2u:
            vm->cpu.ip = 0x2AA2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AC4u : 0x2AA4u; break;
        case 0x2AA4u:
            vm->cpu.ip = 0x2AA4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2AA8u; break;
        case 0x2AA8u:
            vm->cpu.ip = 0x2AA8u;
            pc = pr_cc_e(&vm->cpu) ? 0x2AC4u : 0x2AAAu; break;
        case 0x2AAAu:
            vm->cpu.ip = 0x2AAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x2AADu; break;
        case 0x2AADu:
            vm->cpu.ip = 0x2AADu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2AAFu; break;
        case 0x2AAFu:
            vm->cpu.ip = 0x2AAFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2AB1u; break;
        case 0x2AB1u:
            vm->cpu.ip = 0x2AB1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2AB3u; break;
        case 0x2AB3u:
            vm->cpu.ip = 0x2AB3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2AB5u; break;
        case 0x2AB5u:
            vm->cpu.ip = 0x2AB5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x2744u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x2ABAu; break;
        case 0x2ABAu:
            vm->cpu.ip = 0x2ABAu;
            pc = pr_cc_a(&vm->cpu) ? 0x2AC4u : 0x2ABCu; break;
        case 0x2ABCu:
            vm->cpu.ip = 0x2ABCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2ABFu; break;
        case 0x2ABFu:
            vm->cpu.ip = 0x2ABFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u)));
            pc = 0x2AC2u; break;
        case 0x2AC2u:
            vm->cpu.ip = 0x2AC2u;
            pc = pr_cc_b(&vm->cpu) ? 0x2A6Cu : 0x2AC4u; break;
        case 0x2AC4u:
            vm->cpu.ip = 0x2AC4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC2u))));
            pc = 0x2AC7u; break;
        case 0x2AC7u:
            vm->cpu.ip = 0x2AC7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2ACAu; break;
        case 0x2ACAu:
            vm->cpu.ip = 0x2ACAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2ACEu; break;
        case 0x2ACEu:
            vm->cpu.ip = 0x2ACEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2AD4u : 0x2AD0u; break;
        case 0x2AD0u:
            vm->cpu.ip = 0x2AD0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u), (uint8_t)(0x00u));
            pc = 0x2AD4u; break;
        case 0x2AD4u:
            vm->cpu.ip = 0x2AD4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u))));
            pc = 0x2AD7u; break;
        case 0x2AD7u:
            vm->cpu.ip = 0x2AD7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AD8u; break;
        case 0x2AD8u:
            vm->cpu.ip = 0x2AD8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u))));
            pc = 0x2ADBu; break;
        case 0x2ADBu:
            vm->cpu.ip = 0x2ADBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2ADCu; break;
        case 0x2ADCu:
            vm->cpu.ip = 0x2ADCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2ADFu; break;
        case 0x2ADFu:
            vm->cpu.ip = 0x2ADFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AE0u; break;
        case 0x2AE0u:
            vm->cpu.ip = 0x2AE0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2AE3u; break;
        case 0x2AE3u:
            vm->cpu.ip = 0x2AE3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AE4u; break;
        case 0x2AE4u:
            vm->cpu.ip = 0x2AE4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2AE6u; break;
        case 0x2AE6u:
            vm->cpu.ip = 0x2AE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AE7u; break;
        case 0x2AE7u:
            vm->cpu.ip = 0x2AE7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x2AE9u; break;
        case 0x2AE9u:
            vm->cpu.ip = 0x2AE9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AEAu; break;
        case 0x2AEAu:
            vm->cpu.ip = 0x2AEAu;
            st = pr_vm_call_far(vm, 0x2AEFu, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AEFu:
            vm->cpu.ip = 0x2AEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2AF2u; break;
        case 0x2AF2u:
            vm->cpu.ip = 0x2AF2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AF3u; break;
        case 0x2AF3u:
            vm->cpu.ip = 0x2AF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2AF6u; break;
        case 0x2AF6u:
            vm->cpu.ip = 0x2AF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AF7u; break;
        case 0x2AF7u:
            vm->cpu.ip = 0x2AF7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x2AFAu; break;
        case 0x2AFAu:
            vm->cpu.ip = 0x2AFAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AFBu; break;
        case 0x2AFBu:
            vm->cpu.ip = 0x2AFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x2AFEu; break;
        case 0x2AFEu:
            vm->cpu.ip = 0x2AFEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AFFu; break;
        case 0x2AFFu:
            vm->cpu.ip = 0x2AFFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC6u));
            pc = 0x2B02u; break;
        case 0x2B02u:
            vm->cpu.ip = 0x2B02u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B03u; break;
        case 0x2B03u:
            vm->cpu.ip = 0x2B03u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B04u; break;
        case 0x2B04u:
            vm->cpu.ip = 0x2B04u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2B05u; break;
        case 0x2B05u:
            vm->cpu.ip = 0x2B05u;
            st = pr_vm_call_near(vm, 0x2B08u, 0x28BCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B08u:
            vm->cpu.ip = 0x2B08u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2B0Cu; break;
        case 0x2B0Cu:
            vm->cpu.ip = 0x2B0Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x2B86u : 0x2B0Eu; break;
        case 0x2B0Eu:
            vm->cpu.ip = 0x2B0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2B11u; break;
        case 0x2B11u:
            vm->cpu.ip = 0x2B11u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2B14u; break;
        case 0x2B14u:
            vm->cpu.ip = 0x2B14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2B17u; break;
        case 0x2B17u:
            vm->cpu.ip = 0x2B17u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2B1Au; break;
        case 0x2B1Au:
            vm->cpu.ip = 0x2B1Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x2B1Du; break;
        case 0x2B1Du:
            vm->cpu.ip = 0x2B1Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B1Eu; break;
        case 0x2B1Eu:
            vm->cpu.ip = 0x2B1Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B1Fu; break;
        case 0x2B1Fu:
            vm->cpu.ip = 0x2B1Fu;
            vm->cpu.ax = (uint16_t)(0x001Au);
            pc = 0x2B22u; break;
        case 0x2B22u:
            vm->cpu.ip = 0x2B22u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B23u; break;
        case 0x2B23u:
            vm->cpu.ip = 0x2B23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2B25u; break;
        case 0x2B25u:
            vm->cpu.ip = 0x2B25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B26u; break;
        case 0x2B26u:
            vm->cpu.ip = 0x2B26u;
            st = pr_vm_call_far(vm, 0x2B2Bu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B2Bu:
            vm->cpu.ip = 0x2B2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x2B2Eu; break;
        case 0x2B2Eu:
            vm->cpu.ip = 0x2B2Eu;
            pr_vm_cbw(vm);
            pc = 0x2B2Fu; break;
        case 0x2B2Fu:
            vm->cpu.ip = 0x2B2Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint16_t)(vm->cpu.ax));
            pc = 0x2B32u; break;
        case 0x2B32u:
            vm->cpu.ip = 0x2B32u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2B35u; break;
        case 0x2B35u:
            vm->cpu.ip = 0x2B35u;
            pr_vm_cbw(vm);
            pc = 0x2B36u; break;
        case 0x2B36u:
            vm->cpu.ip = 0x2B36u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCEu), (uint16_t)(vm->cpu.ax));
            pc = 0x2B39u; break;
        case 0x2B39u:
            vm->cpu.ip = 0x2B39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu))));
            pc = 0x2B3Cu; break;
        case 0x2B3Cu:
            vm->cpu.ip = 0x2B3Cu;
            pr_vm_cbw(vm);
            pc = 0x2B3Du; break;
        case 0x2B3Du:
            vm->cpu.ip = 0x2B3Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x2B40u; break;
        case 0x2B40u:
            vm->cpu.ip = 0x2B40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu))));
            pc = 0x2B43u; break;
        case 0x2B43u:
            vm->cpu.ip = 0x2B43u;
            pr_vm_cbw(vm);
            pc = 0x2B44u; break;
        case 0x2B44u:
            vm->cpu.ip = 0x2B44u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD2u), (uint16_t)(vm->cpu.ax));
            pc = 0x2B47u; break;
        case 0x2B47u:
            vm->cpu.ip = 0x2B47u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x2B4Au; break;
        case 0x2B4Au:
            vm->cpu.ip = 0x2B4Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B4Bu; break;
        case 0x2B4Bu:
            vm->cpu.ip = 0x2B4Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B4Cu; break;
        case 0x2B4Cu:
            vm->cpu.ip = 0x2B4Cu;
            st = pr_vm_call_far(vm, 0x2B51u, 0x03DBu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B51u:
            vm->cpu.ip = 0x2B51u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x2B54u; break;
        case 0x2B54u:
            vm->cpu.ip = 0x2B54u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B55u; break;
        case 0x2B55u:
            vm->cpu.ip = 0x2B55u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B56u; break;
        case 0x2B56u:
            vm->cpu.ip = 0x2B56u;
            st = pr_vm_call_far(vm, 0x2B5Bu, 0x03DBu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B5Bu:
            vm->cpu.ip = 0x2B5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2B5Du; break;
        case 0x2B5Du:
            vm->cpu.ip = 0x2B5Du;
            pc = pr_cc_e(&vm->cpu) ? 0x2B61u : 0x2B5Fu; break;
        case 0x2B5Fu:
            vm->cpu.ip = 0x2B5Fu;
            pc = 0x2B51u; break;
        case 0x2B61u:
            vm->cpu.ip = 0x2B61u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2B65u; break;
        case 0x2B65u:
            vm->cpu.ip = 0x2B65u;
            pc = pr_cc_e(&vm->cpu) ? 0x2B71u : 0x2B67u; break;
        case 0x2B67u:
            vm->cpu.ip = 0x2B67u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x2B6Bu; break;
        case 0x2B6Bu:
            vm->cpu.ip = 0x2B6Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x2B71u : 0x2B6Du; break;
        case 0x2B6Du:
            vm->cpu.ip = 0x2B6Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x08u))); }
            pc = 0x2B71u; break;
        case 0x2B71u:
            vm->cpu.ip = 0x2B71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u))));
            pc = 0x2B74u; break;
        case 0x2B74u:
            vm->cpu.ip = 0x2B74u;
            pr_vm_cbw(vm);
            pc = 0x2B75u; break;
        case 0x2B75u:
            vm->cpu.ip = 0x2B75u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2B77u; break;
        case 0x2B77u:
            vm->cpu.ip = 0x2B77u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2B79u; break;
        case 0x2B79u:
            vm->cpu.ip = 0x2B79u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2B7Bu; break;
        case 0x2B7Bu:
            vm->cpu.ip = 0x2B7Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2B7Eu; break;
        case 0x2B7Eu:
            vm->cpu.ip = 0x2B7Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u), (uint8_t)(0x00u));
            pc = 0x2B82u; break;
        case 0x2B82u:
            vm->cpu.ip = 0x2B82u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u), (uint8_t)(0x00u));
            pc = 0x2B86u; break;
        case 0x2B86u:
            vm->cpu.ip = 0x2B86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2B89u; break;
        case 0x2B89u:
            vm->cpu.ip = 0x2B89u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u)));
            pc = 0x2B8Cu; break;
        case 0x2B8Cu:
            vm->cpu.ip = 0x2B8Cu;
            pc = pr_cc_ae(&vm->cpu) ? 0x2B96u : 0x2B8Eu; break;
        case 0x2B8Eu:
            vm->cpu.ip = 0x2B8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2B91u; break;
        case 0x2B91u:
            vm->cpu.ip = 0x2B91u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC0u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2B94u; break;
        case 0x2B94u:
            vm->cpu.ip = 0x2B94u;
            pc = 0x2B9Au; break;
        case 0x2B96u:
            vm->cpu.ip = 0x2B96u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u), (uint8_t)(0x00u));
            pc = 0x2B9Au; break;
        case 0x2B9Au:
            vm->cpu.ip = 0x2B9Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2B9Eu; break;
        case 0x2B9Eu:
            vm->cpu.ip = 0x2B9Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2BA9u : 0x2BA0u; break;
        case 0x2BA0u:
            vm->cpu.ip = 0x2BA0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2BA4u; break;
        case 0x2BA4u:
            vm->cpu.ip = 0x2BA4u;
            pc = pr_cc_e(&vm->cpu) ? 0x2BA9u : 0x2BA6u; break;
        case 0x2BA6u:
            vm->cpu.ip = 0x2BA6u;
            pc = 0x2A50u; break;
        case 0x2BA9u:
            vm->cpu.ip = 0x2BA9u;
            pc = 0x29CEu; break;
        case 0x2BACu:
            vm->cpu.ip = 0x2BACu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x00u));
            pc = 0x2BB1u; break;
        case 0x2BB1u:
            vm->cpu.ip = 0x2BB1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2BB3u; break;
        case 0x2BB3u:
            vm->cpu.ip = 0x2BB3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2BB4u; break;
        case 0x2BB4u:
            vm->cpu.ip = 0x2BB4u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_295b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_295b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
