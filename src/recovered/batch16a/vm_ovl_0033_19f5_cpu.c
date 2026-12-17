#include "poolrad/batch16a_vm.h"

/* OVL_0033_19F5: canonical_seg=0x0033 entry=0x19F5 reachable_end=0x1E1E (1065 code B, 1084 bound B) */
pr_vm_status pr_vm_body_ovl_0033_19f5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x19F5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x19F5u:
            vm->cpu.ip = 0x19F5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x19F6u; break;
        case 0x19F6u:
            vm->cpu.ip = 0x19F6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x19F8u; break;
        case 0x19F8u:
            vm->cpu.ip = 0x19F8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x19FBu; break;
        case 0x19FBu:
            vm->cpu.ip = 0x19FBu;
            st = pr_vm_call_far(vm, 0x1A00u, 0x00BAu, 0x23DBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A00u:
            vm->cpu.ip = 0x1A00u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x1A04u; break;
        case 0x1A04u:
            vm->cpu.ip = 0x1A04u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x00u));
            pc = 0x1A08u; break;
        case 0x1A08u:
            vm->cpu.ip = 0x1A08u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x01u));
            pc = 0x1A0Cu; break;
        case 0x1A0Cu:
            vm->cpu.ip = 0x1A0Cu;
            pc = 0x1A11u; break;
        case 0x1A0Eu:
            vm->cpu.ip = 0x1A0Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1A11u; break;
        case 0x1A11u:
            vm->cpu.ip = 0x1A11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1A14u; break;
        case 0x1A14u:
            vm->cpu.ip = 0x1A14u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1A16u; break;
        case 0x1A16u:
            vm->cpu.ip = 0x1A16u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A18u; break;
        case 0x1A18u:
            vm->cpu.ip = 0x1A18u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1A1Au; break;
        case 0x1A1Au:
            vm->cpu.ip = 0x1A1Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au), (uint8_t)(0x00u));
            pc = 0x1A21u; break;
        case 0x1A21u:
            vm->cpu.ip = 0x1A21u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x1A25u; break;
        case 0x1A25u:
            vm->cpu.ip = 0x1A25u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A0Eu : 0x1A27u; break;
        case 0x1A27u:
            vm->cpu.ip = 0x1A27u;
            st = pr_vm_call_far(vm, 0x1A2Cu, 0x03E0u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A2Cu:
            vm->cpu.ip = 0x1A2Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4650u), (uint8_t)(0x00u));
            pc = 0x1A31u; break;
        case 0x1A31u:
            vm->cpu.ip = 0x1A31u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4652u), (uint8_t)(0x00u));
            pc = 0x1A36u; break;
        case 0x1A36u:
            vm->cpu.ip = 0x1A36u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x1A39u; break;
        case 0x1A39u:
            vm->cpu.ip = 0x1A39u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1A3Bu; break;
        case 0x1A3Bu:
            vm->cpu.ip = 0x1A3Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1A3Du; break;
        case 0x1A3Du:
            vm->cpu.ip = 0x1A3Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4656u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1A40u; break;
        case 0x1A40u:
            vm->cpu.ip = 0x1A40u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1A44u; break;
        case 0x1A44u:
            vm->cpu.ip = 0x1A44u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u)));
            pc = 0x1A49u; break;
        case 0x1A49u:
            vm->cpu.ip = 0x1A49u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1A4Bu; break;
        case 0x1A4Bu:
            vm->cpu.ip = 0x1A4Bu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1A4Du; break;
        case 0x1A4Du:
            vm->cpu.ip = 0x1A4Du;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x1A4Fu; break;
        case 0x1A4Fu:
            vm->cpu.ip = 0x1A4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x1A52u; break;
        case 0x1A52u:
            vm->cpu.ip = 0x1A52u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1A54u; break;
        case 0x1A54u:
            vm->cpu.ip = 0x1A54u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A56u; break;
        case 0x1A56u:
            vm->cpu.ip = 0x1A56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x1A5Au; break;
        case 0x1A5Au:
            vm->cpu.ip = 0x1A5Au;
            pr_vm_cbw(vm);
            pc = 0x1A5Bu; break;
        case 0x1A5Bu:
            vm->cpu.ip = 0x1A5Bu;
            pr_vm_cwd(vm);
            pc = 0x1A5Cu; break;
        case 0x1A5Cu:
            vm->cpu.ip = 0x1A5Cu;
            st = pr_vm_call_far(vm, 0x1A61u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A61u:
            vm->cpu.ip = 0x1A61u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1A63u; break;
        case 0x1A63u:
            vm->cpu.ip = 0x1A63u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x1A65u; break;
        case 0x1A65u:
            vm->cpu.ip = 0x1A65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4650u))));
            pc = 0x1A68u; break;
        case 0x1A68u:
            vm->cpu.ip = 0x1A68u;
            pr_vm_cbw(vm);
            pc = 0x1A69u; break;
        case 0x1A69u:
            vm->cpu.ip = 0x1A69u;
            pr_vm_cwd(vm);
            pc = 0x1A6Au; break;
        case 0x1A6Au:
            vm->cpu.ip = 0x1A6Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1A6Cu; break;
        case 0x1A6Cu:
            vm->cpu.ip = 0x1A6Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x1A6Eu; break;
        case 0x1A6Eu:
            vm->cpu.ip = 0x1A6Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4651u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1A71u; break;
        case 0x1A71u:
            vm->cpu.ip = 0x1A71u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1A75u; break;
        case 0x1A75u:
            vm->cpu.ip = 0x1A75u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u)));
            pc = 0x1A7Au; break;
        case 0x1A7Au:
            vm->cpu.ip = 0x1A7Au;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1A7Cu; break;
        case 0x1A7Cu:
            vm->cpu.ip = 0x1A7Cu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1A7Eu; break;
        case 0x1A7Eu:
            vm->cpu.ip = 0x1A7Eu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x1A80u; break;
        case 0x1A80u:
            vm->cpu.ip = 0x1A80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x1A83u; break;
        case 0x1A83u:
            vm->cpu.ip = 0x1A83u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1A85u; break;
        case 0x1A85u:
            vm->cpu.ip = 0x1A85u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A87u; break;
        case 0x1A87u:
            vm->cpu.ip = 0x1A87u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x1A8Bu; break;
        case 0x1A8Bu:
            vm->cpu.ip = 0x1A8Bu;
            pr_vm_cbw(vm);
            pc = 0x1A8Cu; break;
        case 0x1A8Cu:
            vm->cpu.ip = 0x1A8Cu;
            pr_vm_cwd(vm);
            pc = 0x1A8Du; break;
        case 0x1A8Du:
            vm->cpu.ip = 0x1A8Du;
            st = pr_vm_call_far(vm, 0x1A92u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A92u:
            vm->cpu.ip = 0x1A92u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1A94u; break;
        case 0x1A94u:
            vm->cpu.ip = 0x1A94u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x1A96u; break;
        case 0x1A96u:
            vm->cpu.ip = 0x1A96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4652u))));
            pc = 0x1A99u; break;
        case 0x1A99u:
            vm->cpu.ip = 0x1A99u;
            pr_vm_cbw(vm);
            pc = 0x1A9Au; break;
        case 0x1A9Au:
            vm->cpu.ip = 0x1A9Au;
            pr_vm_cwd(vm);
            pc = 0x1A9Bu; break;
        case 0x1A9Bu:
            vm->cpu.ip = 0x1A9Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1A9Du; break;
        case 0x1A9Du:
            vm->cpu.ip = 0x1A9Du;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x1A9Fu; break;
        case 0x1A9Fu:
            vm->cpu.ip = 0x1A9Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4653u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1AA2u; break;
        case 0x1AA2u:
            vm->cpu.ip = 0x1AA2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x1AA5u; break;
        case 0x1AA5u:
            vm->cpu.ip = 0x1AA5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1AA7u; break;
        case 0x1AA7u:
            vm->cpu.ip = 0x1AA7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x1AAAu; break;
        case 0x1AAAu:
            vm->cpu.ip = 0x1AAAu;
            pr_vm_cwd(vm);
            pc = 0x1AABu; break;
        case 0x1AABu:
            vm->cpu.ip = 0x1AABu;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x1AAEu; break;
        case 0x1AAEu:
            vm->cpu.ip = 0x1AAEu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1AB0u; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x1AB1u; break;
        case 0x1AB1u:
            vm->cpu.ip = 0x1AB1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1AB3u; break;
        case 0x1AB3u:
            vm->cpu.ip = 0x1AB3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4657u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1AB6u; break;
        case 0x1AB6u:
            vm->cpu.ip = 0x1AB6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4658u), (uint8_t)(0x00u));
            pc = 0x1ABBu; break;
        case 0x1ABBu:
            vm->cpu.ip = 0x1ABBu;
            pc = 0x1AC1u; break;
        case 0x1ABDu:
            vm->cpu.ip = 0x1ABDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4658u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1AC1u; break;
        case 0x1AC1u:
            vm->cpu.ip = 0x1AC1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4658u))));
            pc = 0x1AC4u; break;
        case 0x1AC4u:
            vm->cpu.ip = 0x1AC4u;
            pr_vm_cbw(vm);
            pc = 0x1AC5u; break;
        case 0x1AC5u:
            vm->cpu.ip = 0x1AC5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1AC7u; break;
        case 0x1AC7u:
            vm->cpu.ip = 0x1AC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6814u))));
            pc = 0x1ACBu; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1ACDu; break;
        case 0x1ACDu:
            vm->cpu.ip = 0x1ACDu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1ACEu; break;
        case 0x1ACEu:
            vm->cpu.ip = 0x1ACEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1AD0u; break;
        case 0x1AD0u:
            vm->cpu.ip = 0x1AD0u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1AD2u; break;
        case 0x1AD2u:
            vm->cpu.ip = 0x1AD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4658u))));
            pc = 0x1AD5u; break;
        case 0x1AD5u:
            vm->cpu.ip = 0x1AD5u;
            pr_vm_cbw(vm);
            pc = 0x1AD6u; break;
        case 0x1AD6u:
            vm->cpu.ip = 0x1AD6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1AD8u; break;
        case 0x1AD8u:
            vm->cpu.ip = 0x1AD8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4654u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1ADCu; break;
        case 0x1ADCu:
            vm->cpu.ip = 0x1ADCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4658u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1AE1u; break;
        case 0x1AE1u:
            vm->cpu.ip = 0x1AE1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1ABDu : 0x1AE3u; break;
        case 0x1AE3u:
            vm->cpu.ip = 0x1AE3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4658u), (uint8_t)(0x00u));
            pc = 0x1AE8u; break;
        case 0x1AE8u:
            vm->cpu.ip = 0x1AE8u;
            pc = 0x1AEEu; break;
        case 0x1AEAu:
            vm->cpu.ip = 0x1AEAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4658u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1AEEu; break;
        case 0x1AEEu:
            vm->cpu.ip = 0x1AEEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(0x00u));
            pc = 0x1AF2u; break;
        case 0x1AF2u:
            vm->cpu.ip = 0x1AF2u;
            pc = 0x1AF7u; break;
        case 0x1AF4u:
            vm->cpu.ip = 0x1AF4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1AF7u; break;
        case 0x1AF7u:
            vm->cpu.ip = 0x1AF7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1AFBu; break;
        case 0x1AFBu:
            vm->cpu.ip = 0x1AFBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B03u : 0x1AFDu; break;
        case 0x1AFDu:
            vm->cpu.ip = 0x1AFDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x04u));
            pc = 0x1B01u; break;
        case 0x1B01u:
            vm->cpu.ip = 0x1B01u;
            pc = 0x1B10u; break;
        case 0x1B03u:
            vm->cpu.ip = 0x1B03u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4658u))));
            pc = 0x1B06u; break;
        case 0x1B06u:
            vm->cpu.ip = 0x1B06u;
            pr_vm_cbw(vm);
            pc = 0x1B07u; break;
        case 0x1B07u:
            vm->cpu.ip = 0x1B07u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B09u; break;
        case 0x1B09u:
            vm->cpu.ip = 0x1B09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4656u))));
            pc = 0x1B0Du; break;
        case 0x1B0Du:
            vm->cpu.ip = 0x1B0Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B10u; break;
        case 0x1B10u:
            vm->cpu.ip = 0x1B10u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x1B14u; break;
        case 0x1B14u:
            vm->cpu.ip = 0x1B14u;
            pc = 0x1B19u; break;
        case 0x1B16u:
            vm->cpu.ip = 0x1B16u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1B19u; break;
        case 0x1B19u:
            vm->cpu.ip = 0x1B19u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x1B1Du; break;
        case 0x1B1Du:
            vm->cpu.ip = 0x1B1Du;
            pc = 0x1B22u; break;
        case 0x1B1Fu:
            vm->cpu.ip = 0x1B1Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1B22u; break;
        case 0x1B22u:
            vm->cpu.ip = 0x1B22u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B25u; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            pr_vm_cbw(vm);
            pc = 0x1B26u; break;
        case 0x1B26u:
            vm->cpu.ip = 0x1B26u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1B28u; break;
        case 0x1B28u:
            vm->cpu.ip = 0x1B28u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1B2Au; break;
        case 0x1B2Au:
            vm->cpu.ip = 0x1B2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1B2Du; break;
        case 0x1B2Du:
            vm->cpu.ip = 0x1B2Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1B2Fu; break;
        case 0x1B2Fu:
            vm->cpu.ip = 0x1B2Fu;
            vm->cpu.dx = (uint16_t)(0x000Cu);
            pc = 0x1B32u; break;
        case 0x1B32u:
            vm->cpu.ip = 0x1B32u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1B34u; break;
        case 0x1B34u:
            vm->cpu.ip = 0x1B34u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B36u; break;
        case 0x1B36u:
            vm->cpu.ip = 0x1B36u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x1B38u; break;
        case 0x1B38u:
            vm->cpu.ip = 0x1B38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0306u))));
            pc = 0x1B3Cu; break;
        case 0x1B3Cu:
            vm->cpu.ip = 0x1B3Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu)));
            pc = 0x1B3Fu; break;
        case 0x1B3Fu:
            vm->cpu.ip = 0x1B3Fu;
            pc = pr_cc_g(&vm->cpu) ? 0x1B60u : 0x1B41u; break;
        case 0x1B41u:
            vm->cpu.ip = 0x1B41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B44u; break;
        case 0x1B44u:
            vm->cpu.ip = 0x1B44u;
            pr_vm_cbw(vm);
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1B47u; break;
        case 0x1B47u:
            vm->cpu.ip = 0x1B47u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1B49u; break;
        case 0x1B49u:
            vm->cpu.ip = 0x1B49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1B4Cu; break;
        case 0x1B4Cu:
            vm->cpu.ip = 0x1B4Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1B4Eu; break;
        case 0x1B4Eu:
            vm->cpu.ip = 0x1B4Eu;
            vm->cpu.dx = (uint16_t)(0x000Cu);
            pc = 0x1B51u; break;
        case 0x1B51u:
            vm->cpu.ip = 0x1B51u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1B53u; break;
        case 0x1B53u:
            vm->cpu.ip = 0x1B53u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B55u; break;
        case 0x1B55u:
            vm->cpu.ip = 0x1B55u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x1B57u; break;
        case 0x1B57u:
            vm->cpu.ip = 0x1B57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0307u))));
            pc = 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu)));
            pc = 0x1B5Eu; break;
        case 0x1B5Eu:
            vm->cpu.ip = 0x1B5Eu;
            pc = pr_cc_ge(&vm->cpu) ? 0x1B95u : 0x1B60u; break;
        case 0x1B60u:
            vm->cpu.ip = 0x1B60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1B63u; break;
        case 0x1B63u:
            vm->cpu.ip = 0x1B63u;
            pr_vm_cbw(vm);
            pc = 0x1B64u; break;
        case 0x1B64u:
            vm->cpu.ip = 0x1B64u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B65u; break;
        case 0x1B65u:
            vm->cpu.ip = 0x1B65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            pr_vm_cbw(vm);
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x1B6Cu; break;
        case 0x1B6Cu:
            vm->cpu.ip = 0x1B6Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1B6Eu; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x1B70u; break;
        case 0x1B70u:
            vm->cpu.ip = 0x1B70u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x1B73u; break;
        case 0x1B73u:
            vm->cpu.ip = 0x1B73u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1B75u; break;
        case 0x1B75u:
            vm->cpu.ip = 0x1B75u;
            vm->cpu.dx = (uint16_t)(0x0042u);
            pc = 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1B7Au; break;
        case 0x1B7Au:
            vm->cpu.ip = 0x1B7Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1B7Cu; break;
        case 0x1B7Cu:
            vm->cpu.ip = 0x1B7Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4658u))));
            pc = 0x1B7Fu; break;
        case 0x1B7Fu:
            vm->cpu.ip = 0x1B7Fu;
            pr_vm_cbw(vm);
            pc = 0x1B80u; break;
        case 0x1B80u:
            vm->cpu.ip = 0x1B80u;
            vm->cpu.dx = (uint16_t)(0x0108u);
            pc = 0x1B83u; break;
        case 0x1B83u:
            vm->cpu.ip = 0x1B83u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1B85u; break;
        case 0x1B85u:
            vm->cpu.ip = 0x1B85u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B87u; break;
        case 0x1B87u:
            vm->cpu.ip = 0x1B87u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x1B89u; break;
        case 0x1B89u:
            vm->cpu.ip = 0x1B89u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.bx));
            pc = 0x1B8Bu; break;
        case 0x1B8Bu:
            vm->cpu.ip = 0x1B8Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ax = (uint16_t)(_v); }
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B8Eu; break;
        case 0x1B8Eu:
            vm->cpu.ip = 0x1B8Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4440u), (uint8_t)(0x00u));
            pc = 0x1B93u; break;
        case 0x1B93u:
            vm->cpu.ip = 0x1B93u;
            pc = 0x1BC8u; break;
        case 0x1B95u:
            vm->cpu.ip = 0x1B95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1B98u; break;
        case 0x1B98u:
            vm->cpu.ip = 0x1B98u;
            pr_vm_cbw(vm);
            pc = 0x1B99u; break;
        case 0x1B99u:
            vm->cpu.ip = 0x1B99u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B9Au; break;
        case 0x1B9Au:
            vm->cpu.ip = 0x1B9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B9Du; break;
        case 0x1B9Du:
            vm->cpu.ip = 0x1B9Du;
            pr_vm_cbw(vm);
            pc = 0x1B9Eu; break;
        case 0x1B9Eu:
            vm->cpu.ip = 0x1B9Eu;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x1BA1u; break;
        case 0x1BA1u:
            vm->cpu.ip = 0x1BA1u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1BA3u; break;
        case 0x1BA3u:
            vm->cpu.ip = 0x1BA3u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x1BA5u; break;
        case 0x1BA5u:
            vm->cpu.ip = 0x1BA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x1BA8u; break;
        case 0x1BA8u:
            vm->cpu.ip = 0x1BA8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1BAAu; break;
        case 0x1BAAu:
            vm->cpu.ip = 0x1BAAu;
            vm->cpu.dx = (uint16_t)(0x0042u);
            pc = 0x1BADu; break;
        case 0x1BADu:
            vm->cpu.ip = 0x1BADu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1BAFu; break;
        case 0x1BAFu:
            vm->cpu.ip = 0x1BAFu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1BB1u; break;
        case 0x1BB1u:
            vm->cpu.ip = 0x1BB1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4658u))));
            pc = 0x1BB4u; break;
        case 0x1BB4u:
            vm->cpu.ip = 0x1BB4u;
            pr_vm_cbw(vm);
            pc = 0x1BB5u; break;
        case 0x1BB5u:
            vm->cpu.ip = 0x1BB5u;
            vm->cpu.dx = (uint16_t)(0x0108u);
            pc = 0x1BB8u; break;
        case 0x1BB8u:
            vm->cpu.ip = 0x1BB8u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1BBAu; break;
        case 0x1BBAu:
            vm->cpu.ip = 0x1BBAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1BBCu; break;
        case 0x1BBCu:
            vm->cpu.ip = 0x1BBCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x1BBEu; break;
        case 0x1BBEu:
            vm->cpu.ip = 0x1BBEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.bx));
            pc = 0x1BC0u; break;
        case 0x1BC0u:
            vm->cpu.ip = 0x1BC0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ax = (uint16_t)(_v); }
            pc = 0x1BC1u; break;
        case 0x1BC1u:
            vm->cpu.ip = 0x1BC1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1BC3u; break;
        case 0x1BC3u:
            vm->cpu.ip = 0x1BC3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4440u), (uint8_t)(0x01u));
            pc = 0x1BC8u; break;
        case 0x1BC8u:
            vm->cpu.ip = 0x1BC8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Au); }
            pc = 0x1BCCu; break;
        case 0x1BCCu:
            vm->cpu.ip = 0x1BCCu;
            pc = pr_cc_e(&vm->cpu) ? 0x1BD1u : 0x1BCEu; break;
        case 0x1BCEu:
            vm->cpu.ip = 0x1BCEu;
            pc = 0x1B1Fu; break;
        case 0x1BD1u:
            vm->cpu.ip = 0x1BD1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1BD5u; break;
        case 0x1BD5u:
            vm->cpu.ip = 0x1BD5u;
            pc = pr_cc_e(&vm->cpu) ? 0x1BDAu : 0x1BD7u; break;
        case 0x1BD7u:
            vm->cpu.ip = 0x1BD7u;
            pc = 0x1B16u; break;
        case 0x1BDAu:
            vm->cpu.ip = 0x1BDAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x1BDEu; break;
        case 0x1BDEu:
            vm->cpu.ip = 0x1BDEu;
            pc = pr_cc_e(&vm->cpu) ? 0x1BE3u : 0x1BE0u; break;
        case 0x1BE0u:
            vm->cpu.ip = 0x1BE0u;
            pc = 0x1AF4u; break;
        case 0x1BE3u:
            vm->cpu.ip = 0x1BE3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4658u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1BE8u; break;
        case 0x1BE8u:
            vm->cpu.ip = 0x1BE8u;
            pc = pr_cc_e(&vm->cpu) ? 0x1BEDu : 0x1BEAu; break;
        case 0x1BEAu:
            vm->cpu.ip = 0x1BEAu;
            pc = 0x1AEAu; break;
        case 0x1BEDu:
            vm->cpu.ip = 0x1BEDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x01u));
            pc = 0x1BF1u; break;
        case 0x1BF1u:
            vm->cpu.ip = 0x1BF1u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5F2Au), (uint8_t)(0x01u));
            pc = 0x1BF6u; break;
        case 0x1BF6u:
            vm->cpu.ip = 0x1BF6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1BF9u; break;
        case 0x1BF9u:
            vm->cpu.ip = 0x1BF9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1BFDu; break;
        case 0x1BFDu:
            vm->cpu.ip = 0x1BFDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C00u; break;
        case 0x1C00u:
            vm->cpu.ip = 0x1C00u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x1C03u; break;
        case 0x1C03u:
            vm->cpu.ip = 0x1C03u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1C06u; break;
        case 0x1C06u:
            vm->cpu.ip = 0x1C06u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1C0Au; break;
        case 0x1C0Au:
            vm->cpu.ip = 0x1C0Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x1C0Du; break;
        case 0x1C0Du:
            vm->cpu.ip = 0x1C0Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.dx));
            pc = 0x1C10u; break;
        case 0x1C10u:
            vm->cpu.ip = 0x1C10u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x1C16u; break;
        case 0x1C16u:
            vm->cpu.ip = 0x1C16u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C1Bu : 0x1C18u; break;
        case 0x1C18u:
            vm->cpu.ip = 0x1C18u;
            pc = 0x1E0Bu; break;
        case 0x1C1Bu:
            vm->cpu.ip = 0x1C1Bu;
            st = pr_vm_call_far(vm, 0x1C20u, 0x0899u, 0x0122u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C20u:
            vm->cpu.ip = 0x1C20u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1C23u; break;
        case 0x1C23u:
            vm->cpu.ip = 0x1C23u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C26u; break;
        case 0x1C26u:
            vm->cpu.ip = 0x1C26u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1C29u; break;
        case 0x1C29u:
            vm->cpu.ip = 0x1C29u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C2Bu; break;
        case 0x1C2Bu:
            vm->cpu.ip = 0x1C2Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C2Du; break;
        case 0x1C2Du:
            vm->cpu.ip = 0x1C2Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C2Fu; break;
        case 0x1C2Fu:
            vm->cpu.ip = 0x1C2Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C31u; break;
        case 0x1C31u:
            vm->cpu.ip = 0x1C31u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u), (uint16_t)(vm->cpu.cx));
            pc = 0x1C35u; break;
        case 0x1C35u:
            vm->cpu.ip = 0x1C35u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu), (uint16_t)(vm->cpu.bx));
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1C3Cu; break;
        case 0x1C3Cu:
            vm->cpu.ip = 0x1C3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x1C41u; break;
        case 0x1C41u:
            vm->cpu.ip = 0x1C41u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4658u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C44u; break;
        case 0x1C44u:
            vm->cpu.ip = 0x1C44u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1C47u; break;
        case 0x1C47u:
            vm->cpu.ip = 0x1C47u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1C4Au; break;
        case 0x1C4Au:
            vm->cpu.ip = 0x1C4Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C4Cu; break;
        case 0x1C4Cu:
            vm->cpu.ip = 0x1C4Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C4Eu; break;
        case 0x1C4Eu:
            vm->cpu.ip = 0x1C4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C50u; break;
        case 0x1C50u:
            vm->cpu.ip = 0x1C50u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C52u; break;
        case 0x1C52u:
            vm->cpu.ip = 0x1C52u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F29u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1C56u; break;
        case 0x1C56u:
            vm->cpu.ip = 0x1C56u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1C59u; break;
        case 0x1C59u:
            vm->cpu.ip = 0x1C59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Cu))));
            pc = 0x1C5Du; break;
        case 0x1C5Du:
            vm->cpu.ip = 0x1C5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x07u)));
            pc = 0x1C5Fu; break;
        case 0x1C5Fu:
            vm->cpu.ip = 0x1C5Fu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C61u; break;
        case 0x1C61u:
            vm->cpu.ip = 0x1C61u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1C64u; break;
        case 0x1C64u:
            vm->cpu.ip = 0x1C64u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C66u; break;
        case 0x1C66u:
            vm->cpu.ip = 0x1C66u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C68u; break;
        case 0x1C68u:
            vm->cpu.ip = 0x1C68u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C6Au; break;
        case 0x1C6Au:
            vm->cpu.ip = 0x1C6Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C6Cu; break;
        case 0x1C6Cu:
            vm->cpu.ip = 0x1C6Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1C70u; break;
        case 0x1C70u:
            vm->cpu.ip = 0x1C70u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1C73u; break;
        case 0x1C73u:
            vm->cpu.ip = 0x1C73u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C74u; break;
        case 0x1C74u:
            vm->cpu.ip = 0x1C74u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1C75u; break;
        case 0x1C75u:
            vm->cpu.ip = 0x1C75u;
            st = pr_vm_call_near(vm, 0x1C78u, 0x1577u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C78u:
            vm->cpu.ip = 0x1C78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1C7Au; break;
        case 0x1C7Au:
            vm->cpu.ip = 0x1C7Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C7Fu : 0x1C7Cu; break;
        case 0x1C7Cu:
            vm->cpu.ip = 0x1C7Cu;
            pc = 0x1D85u; break;
        case 0x1C7Fu:
            vm->cpu.ip = 0x1C7Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1C82u; break;
        case 0x1C82u:
            vm->cpu.ip = 0x1C82u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C85u; break;
        case 0x1C85u:
            vm->cpu.ip = 0x1C85u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C88u; break;
        case 0x1C88u:
            vm->cpu.ip = 0x1C88u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x1C8Bu; break;
        case 0x1C8Bu:
            vm->cpu.ip = 0x1C8Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1C8Eu; break;
        case 0x1C8Eu:
            vm->cpu.ip = 0x1C8Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1C94u; break;
        case 0x1C94u:
            vm->cpu.ip = 0x1C94u;
            pc = pr_cc_e(&vm->cpu) ? 0x1C99u : 0x1C96u; break;
        case 0x1C96u:
            vm->cpu.ip = 0x1C96u;
            pc = 0x1D74u; break;
        case 0x1C99u:
            vm->cpu.ip = 0x1C99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1C9Cu; break;
        case 0x1C9Cu:
            vm->cpu.ip = 0x1C9Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C9Eu; break;
        case 0x1C9Eu:
            vm->cpu.ip = 0x1C9Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1CA0u; break;
        case 0x1CA0u:
            vm->cpu.ip = 0x1CA0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CA2u; break;
        case 0x1CA2u:
            vm->cpu.ip = 0x1CA2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CA4u; break;
        case 0x1CA4u:
            vm->cpu.ip = 0x1CA4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au), (uint8_t)(0x00u));
            pc = 0x1CA9u; break;
        case 0x1CA9u:
            vm->cpu.ip = 0x1CA9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1CAEu; break;
        case 0x1CAEu:
            vm->cpu.ip = 0x1CAEu;
            pc = pr_cc_e(&vm->cpu) ? 0x1CB3u : 0x1CB0u; break;
        case 0x1CB0u:
            vm->cpu.ip = 0x1CB0u;
            pc = 0x1D74u; break;
        case 0x1CB3u:
            vm->cpu.ip = 0x1CB3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1CB6u; break;
        case 0x1CB6u:
            vm->cpu.ip = 0x1CB6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1CBBu; break;
        case 0x1CBBu:
            vm->cpu.ip = 0x1CBBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1CC0u; break;
        case 0x1CC0u:
            vm->cpu.ip = 0x1CC0u;
            pc = pr_cc_e(&vm->cpu) ? 0x1CC5u : 0x1CC2u; break;
        case 0x1CC2u:
            vm->cpu.ip = 0x1CC2u;
            pc = 0x1D74u; break;
        case 0x1CC5u:
            vm->cpu.ip = 0x1CC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1CC8u; break;
        case 0x1CC8u:
            vm->cpu.ip = 0x1CC8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1CCAu; break;
        case 0x1CCAu:
            vm->cpu.ip = 0x1CCAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1CCCu; break;
        case 0x1CCCu:
            vm->cpu.ip = 0x1CCCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CCEu; break;
        case 0x1CCEu:
            vm->cpu.ip = 0x1CCEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CD0u; break;
        case 0x1CD0u:
            vm->cpu.ip = 0x1CD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u))));
            pc = 0x1CD4u; break;
        case 0x1CD4u:
            vm->cpu.ip = 0x1CD4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1CD7u; break;
        case 0x1CD7u:
            vm->cpu.ip = 0x1CD7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1CDAu; break;
        case 0x1CDAu:
            vm->cpu.ip = 0x1CDAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1CDCu; break;
        case 0x1CDCu:
            vm->cpu.ip = 0x1CDCu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1CDEu; break;
        case 0x1CDEu:
            vm->cpu.ip = 0x1CDEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CE0u; break;
        case 0x1CE0u:
            vm->cpu.ip = 0x1CE0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1CE2u; break;
        case 0x1CE2u:
            vm->cpu.ip = 0x1CE2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F28u))));
            pc = 0x1CE6u; break;
        case 0x1CE6u:
            vm->cpu.ip = 0x1CE6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1CE9u; break;
        case 0x1CE9u:
            vm->cpu.ip = 0x1CE9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6715u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1CEDu; break;
        case 0x1CEDu:
            vm->cpu.ip = 0x1CEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1CF0u; break;
        case 0x1CF0u:
            vm->cpu.ip = 0x1CF0u;
            pr_vm_cbw(vm);
            pc = 0x1CF1u; break;
        case 0x1CF1u:
            vm->cpu.ip = 0x1CF1u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1CF3u; break;
        case 0x1CF3u:
            vm->cpu.ip = 0x1CF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1CF6u; break;
        case 0x1CF6u:
            vm->cpu.ip = 0x1CF6u;
            pr_vm_cbw(vm);
            pc = 0x1CF7u; break;
        case 0x1CF7u:
            vm->cpu.ip = 0x1CF7u;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x1CFAu; break;
        case 0x1CFAu:
            vm->cpu.ip = 0x1CFAu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1CFCu; break;
        case 0x1CFCu:
            vm->cpu.ip = 0x1CFCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1D00u; break;
        case 0x1D00u:
            vm->cpu.ip = 0x1D00u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1D02u; break;
        case 0x1D02u:
            vm->cpu.ip = 0x1D02u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x1D04u; break;
        case 0x1D04u:
            vm->cpu.ip = 0x1D04u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x1D08u; break;
        case 0x1D08u:
            vm->cpu.ip = 0x1D08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x1D0Bu; break;
        case 0x1D0Bu:
            vm->cpu.ip = 0x1D0Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D0Du; break;
        case 0x1D0Du:
            vm->cpu.ip = 0x1D0Du;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1D10u; break;
        case 0x1D10u:
            vm->cpu.ip = 0x1D10u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1D12u; break;
        case 0x1D12u:
            vm->cpu.ip = 0x1D12u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D14u; break;
        case 0x1D14u:
            vm->cpu.ip = 0x1D14u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DCu), (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x1D18u; break;
        case 0x1D18u:
            vm->cpu.ip = 0x1D18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1D1Bu; break;
        case 0x1D1Bu:
            vm->cpu.ip = 0x1D1Bu;
            pr_vm_cbw(vm);
            pc = 0x1D1Cu; break;
        case 0x1D1Cu:
            vm->cpu.ip = 0x1D1Cu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D1Eu; break;
        case 0x1D1Eu:
            vm->cpu.ip = 0x1D1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1D21u; break;
        case 0x1D21u:
            vm->cpu.ip = 0x1D21u;
            pr_vm_cbw(vm);
            pc = 0x1D22u; break;
        case 0x1D22u:
            vm->cpu.ip = 0x1D22u;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x1D25u; break;
        case 0x1D25u:
            vm->cpu.ip = 0x1D25u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1D27u; break;
        case 0x1D27u:
            vm->cpu.ip = 0x1D27u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1D2Bu; break;
        case 0x1D2Bu:
            vm->cpu.ip = 0x1D2Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1D2Du; break;
        case 0x1D2Du:
            vm->cpu.ip = 0x1D2Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x1D2Fu; break;
        case 0x1D2Fu:
            vm->cpu.ip = 0x1D2Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint8_t)(0x1Fu));
            pc = 0x1D34u; break;
        case 0x1D34u:
            vm->cpu.ip = 0x1D34u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1D37u; break;
        case 0x1D37u:
            vm->cpu.ip = 0x1D37u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1D3Au; break;
        case 0x1D3Au:
            vm->cpu.ip = 0x1D3Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x1D3Du; break;
        case 0x1D3Du:
            vm->cpu.ip = 0x1D3Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D3Fu; break;
        case 0x1D3Fu:
            vm->cpu.ip = 0x1D3Fu;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1D42u; break;
        case 0x1D42u:
            vm->cpu.ip = 0x1D42u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1D44u; break;
        case 0x1D44u:
            vm->cpu.ip = 0x1D44u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D46u; break;
        case 0x1D46u:
            vm->cpu.ip = 0x1D46u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D6u), (uint16_t)(vm->cpu.cx));
            pc = 0x1D4Au; break;
        case 0x1D4Au:
            vm->cpu.ip = 0x1D4Au;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D8u), (uint16_t)(vm->cpu.bx));
            pc = 0x1D4Eu; break;
        case 0x1D4Eu:
            vm->cpu.ip = 0x1D4Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1D51u; break;
        case 0x1D51u:
            vm->cpu.ip = 0x1D51u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x1D54u; break;
        case 0x1D54u:
            vm->cpu.ip = 0x1D54u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D56u; break;
        case 0x1D56u:
            vm->cpu.ip = 0x1D56u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1D59u; break;
        case 0x1D59u:
            vm->cpu.ip = 0x1D59u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1D5Bu; break;
        case 0x1D5Bu:
            vm->cpu.ip = 0x1D5Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D5Du; break;
        case 0x1D5Du:
            vm->cpu.ip = 0x1D5Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DAu), (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x1D61u; break;
        case 0x1D61u:
            vm->cpu.ip = 0x1D61u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1D64u; break;
        case 0x1D64u:
            vm->cpu.ip = 0x1D64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x1D67u; break;
        case 0x1D67u:
            vm->cpu.ip = 0x1D67u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D69u; break;
        case 0x1D69u:
            vm->cpu.ip = 0x1D69u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1D6Cu; break;
        case 0x1D6Cu:
            vm->cpu.ip = 0x1D6Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1D6Eu; break;
        case 0x1D6Eu:
            vm->cpu.ip = 0x1D6Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D70u; break;
        case 0x1D70u:
            vm->cpu.ip = 0x1D70u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DBu), (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x1D74u; break;
        case 0x1D74u:
            vm->cpu.ip = 0x1D74u;
            st = pr_vm_call_far(vm, 0x1D79u, 0x03E0u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D79u:
            vm->cpu.ip = 0x1D79u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1D7Cu; break;
        case 0x1D7Cu:
            vm->cpu.ip = 0x1D7Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x5F2Au); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1D80u; break;
        case 0x1D80u:
            vm->cpu.ip = 0x1D80u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1D83u; break;
        case 0x1D83u:
            vm->cpu.ip = 0x1D83u;
            pc = 0x1DF5u; break;
        case 0x1D85u:
            vm->cpu.ip = 0x1D85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1D88u; break;
        case 0x1D88u:
            vm->cpu.ip = 0x1D88u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D8Au; break;
        case 0x1D8Au:
            vm->cpu.ip = 0x1D8Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D8Cu; break;
        case 0x1D8Cu:
            vm->cpu.ip = 0x1D8Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1D8Eu; break;
        case 0x1D8Eu:
            vm->cpu.ip = 0x1D8Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1D90u; break;
        case 0x1D90u:
            vm->cpu.ip = 0x1D90u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au), (uint8_t)(0x00u));
            pc = 0x1D95u; break;
        case 0x1D95u:
            vm->cpu.ip = 0x1D95u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1D98u; break;
        case 0x1D98u:
            vm->cpu.ip = 0x1D98u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1D9Du; break;
        case 0x1D9Du:
            vm->cpu.ip = 0x1D9Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1DA2u; break;
        case 0x1DA2u:
            vm->cpu.ip = 0x1DA2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DE2u : 0x1DA4u; break;
        case 0x1DA4u:
            vm->cpu.ip = 0x1DA4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1DA7u; break;
        case 0x1DA7u:
            vm->cpu.ip = 0x1DA7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1DAAu; break;
        case 0x1DAAu:
            vm->cpu.ip = 0x1DAAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DACu; break;
        case 0x1DACu:
            vm->cpu.ip = 0x1DACu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1DAEu; break;
        case 0x1DAEu:
            vm->cpu.ip = 0x1DAEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1DB0u; break;
        case 0x1DB0u:
            vm->cpu.ip = 0x1DB0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1DB2u; break;
        case 0x1DB2u:
            vm->cpu.ip = 0x1DB2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1DB4u; break;
        case 0x1DB4u:
            vm->cpu.ip = 0x1DB4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u), (uint16_t)(vm->cpu.ax));
            pc = 0x1DB8u; break;
        case 0x1DB8u:
            vm->cpu.ip = 0x1DB8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu), (uint16_t)(vm->cpu.ax));
            pc = 0x1DBCu; break;
        case 0x1DBCu:
            vm->cpu.ip = 0x1DBCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1DBFu; break;
        case 0x1DBFu:
            vm->cpu.ip = 0x1DBFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1DC2u; break;
        case 0x1DC2u:
            vm->cpu.ip = 0x1DC2u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1DC5u; break;
        case 0x1DC5u:
            vm->cpu.ip = 0x1DC5u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1DC9u; break;
        case 0x1DC9u:
            vm->cpu.ip = 0x1DC9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1DCBu; break;
        case 0x1DCBu:
            vm->cpu.ip = 0x1DCBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DCCu; break;
        case 0x1DCCu:
            vm->cpu.ip = 0x1DCCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1DCEu; break;
        case 0x1DCEu:
            vm->cpu.ip = 0x1DCEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DCFu; break;
        case 0x1DCFu:
            vm->cpu.ip = 0x1DCFu;
            st = pr_vm_call_far(vm, 0x1DD4u, 0x0078u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DD4u:
            vm->cpu.ip = 0x1DD4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1DD7u; break;
        case 0x1DD7u:
            vm->cpu.ip = 0x1DD7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1DDAu; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x1DDDu; break;
        case 0x1DDDu:
            vm->cpu.ip = 0x1DDDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.dx));
            pc = 0x1DE0u; break;
        case 0x1DE0u:
            vm->cpu.ip = 0x1DE0u;
            pc = 0x1DF5u; break;
        case 0x1DE2u:
            vm->cpu.ip = 0x1DE2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1DE5u; break;
        case 0x1DE5u:
            vm->cpu.ip = 0x1DE5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1DE8u; break;
        case 0x1DE8u:
            vm->cpu.ip = 0x1DE8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1DEBu; break;
        case 0x1DEBu:
            vm->cpu.ip = 0x1DEBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x1DEEu; break;
        case 0x1DEEu:
            vm->cpu.ip = 0x1DEEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1DF1u; break;
        case 0x1DF1u:
            vm->cpu.ip = 0x1DF1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x5F2Au); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1DF5u; break;
        case 0x1DF5u:
            vm->cpu.ip = 0x1DF5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1DF8u; break;
        case 0x1DF8u:
            vm->cpu.ip = 0x1DF8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1DFDu; break;
        case 0x1DFDu:
            vm->cpu.ip = 0x1DFDu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1E02u; break;
        case 0x1E02u:
            vm->cpu.ip = 0x1E02u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E05u; break;
        case 0x1E05u:
            vm->cpu.ip = 0x1E05u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E08u; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            pc = 0x1C10u; break;
        case 0x1E0Bu:
            vm->cpu.ip = 0x1E0Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1E0Eu; break;
        case 0x1E0Eu:
            vm->cpu.ip = 0x1E0Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1E10u; break;
        case 0x1E10u:
            vm->cpu.ip = 0x1E10u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E15u; break;
        case 0x1E15u:
            vm->cpu.ip = 0x1E15u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E1Au; break;
        case 0x1E1Au:
            vm->cpu.ip = 0x1E1Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1E1Cu; break;
        case 0x1E1Cu:
            vm->cpu.ip = 0x1E1Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1E1Du; break;
        case 0x1E1Du:
            vm->cpu.ip = 0x1E1Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0033_19f5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0033u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0033_19f5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
