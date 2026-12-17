#include "poolrad/batch16a_vm.h"

/* OVL_0031_0B3C: canonical_seg=0x0031 entry=0x0B3C reachable_end=0x0F4F (1043 code B, 1043 bound B) */
pr_vm_status pr_vm_body_ovl_0031_0b3c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B3Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0B3Du; break;
        case 0x0B3Du:
            vm->cpu.ip = 0x0B3Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0B3Fu; break;
        case 0x0B3Fu:
            vm->cpu.ip = 0x0B3Fu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x0B42u; break;
        case 0x0B42u:
            vm->cpu.ip = 0x0B42u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Cu), (uint8_t)(0x08u));
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Du), (uint8_t)(0x00u));
            pc = 0x0B4Cu; break;
        case 0x0B4Cu:
            vm->cpu.ip = 0x0B4Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Eu), (uint8_t)(0x00u));
            pc = 0x0B51u; break;
        case 0x0B51u:
            vm->cpu.ip = 0x0B51u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(0x00u));
            pc = 0x0B55u; break;
        case 0x0B55u:
            vm->cpu.ip = 0x0B55u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x01u));
            pc = 0x0B59u; break;
        case 0x0B59u:
            vm->cpu.ip = 0x0B59u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0B5Du; break;
        case 0x0B5Du:
            vm->cpu.ip = 0x0B5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0B5Fu; break;
        case 0x0B5Fu:
            vm->cpu.ip = 0x0B5Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B60u; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B63u; break;
        case 0x0B63u:
            vm->cpu.ip = 0x0B63u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B66u; break;
        case 0x0B66u:
            vm->cpu.ip = 0x0B66u;
            st = pr_vm_call_far(vm, 0x0B6Bu, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B6Bu:
            vm->cpu.ip = 0x0B6Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B78u; break;
        case 0x0B78u:
            vm->cpu.ip = 0x0B78u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B7Eu : 0x0B7Au; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x0B7Eu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B82u; break;
        case 0x0B82u:
            vm->cpu.ip = 0x0B82u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B87u : 0x0B84u; break;
        case 0x0B84u:
            vm->cpu.ip = 0x0B84u;
            pc = 0x0F3Au; break;
        case 0x0B87u:
            vm->cpu.ip = 0x0B87u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B8Bu; break;
        case 0x0B8Bu:
            vm->cpu.ip = 0x0B8Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B90u : 0x0B8Du; break;
        case 0x0B8Du:
            vm->cpu.ip = 0x0B8Du;
            pc = 0x0F3Au; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B93u; break;
        case 0x0B93u:
            vm->cpu.ip = 0x0B93u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0B98u; break;
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B9Du; break;
        case 0x0B9Du:
            vm->cpu.ip = 0x0B9Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0BD8u : 0x0B9Fu; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BA2u; break;
        case 0x0BA2u:
            vm->cpu.ip = 0x0BA2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0BA7u; break;
        case 0x0BA7u:
            vm->cpu.ip = 0x0BA7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BACu; break;
        case 0x0BACu:
            vm->cpu.ip = 0x0BACu;
            pc = pr_cc_be(&vm->cpu) ? 0x0BD8u : 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BB1u; break;
        case 0x0BB1u:
            vm->cpu.ip = 0x0BB1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BBBu; break;
        case 0x0BBBu:
            vm->cpu.ip = 0x0BBBu;
            pc = pr_cc_le(&vm->cpu) ? 0x0BD8u : 0x0BBDu; break;
        case 0x0BBDu:
            vm->cpu.ip = 0x0BBDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0BC5u; break;
        case 0x0BC5u:
            vm->cpu.ip = 0x0BC5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0BD8u : 0x0BCCu; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0BCFu; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BD2u; break;
        case 0x0BD2u:
            vm->cpu.ip = 0x0BD2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BD3u; break;
        case 0x0BD3u:
            vm->cpu.ip = 0x0BD3u;
            st = pr_vm_call_near(vm, 0x0BD6u, 0x07F2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pc = 0x0B9Fu; break;
        case 0x0BD8u:
            vm->cpu.ip = 0x0BD8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0BE0u; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BE5u; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BF6u : 0x0BE7u; break;
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0BEFu; break;
        case 0x0BEFu:
            vm->cpu.ip = 0x0BEFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0BF4u; break;
        case 0x0BF4u:
            vm->cpu.ip = 0x0BF4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BFCu : 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x0BFAu; break;
        case 0x0BFAu:
            vm->cpu.ip = 0x0BFAu;
            pc = 0x0C00u; break;
        case 0x0BFCu:
            vm->cpu.ip = 0x0BFCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0C00u; break;
        case 0x0C00u:
            vm->cpu.ip = 0x0C00u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C04u; break;
        case 0x0C04u:
            vm->cpu.ip = 0x0C04u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C09u : 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            pc = 0x0F37u; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C0Du; break;
        case 0x0C0Du:
            vm->cpu.ip = 0x0C0Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C12u : 0x0C0Fu; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            pc = 0x0F37u; break;
        case 0x0C12u:
            vm->cpu.ip = 0x0C12u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C15u; break;
        case 0x0C15u:
            vm->cpu.ip = 0x0C15u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0C19u; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            pc = pr_cc_be(&vm->cpu) ? 0x0C33u : 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0C1Fu; break;
        case 0x0C1Fu:
            vm->cpu.ip = 0x0C1Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C22u; break;
        case 0x0C22u:
            vm->cpu.ip = 0x0C22u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C25u; break;
        case 0x0C25u:
            vm->cpu.ip = 0x0C25u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            st = pr_vm_call_near(vm, 0x0C29u, 0x0F4Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0C2Bu; break;
        case 0x0C2Bu:
            vm->cpu.ip = 0x0C2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C2Du; break;
        case 0x0C2Du:
            vm->cpu.ip = 0x0C2Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C30u : 0x0C2Fu; break;
        case 0x0C2Fu:
            vm->cpu.ip = 0x0C2Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0C30u; break;
        case 0x0C30u:
            vm->cpu.ip = 0x0C30u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C33u; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0C37u; break;
        case 0x0C37u:
            vm->cpu.ip = 0x0C37u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0C3Bu; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x0C43u; break;
        case 0x0C43u:
            vm->cpu.ip = 0x0C43u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x0C48u; break;
        case 0x0C48u:
            vm->cpu.ip = 0x0C48u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C68u : 0x0C4Au; break;
        case 0x0C4Au:
            vm->cpu.ip = 0x0C4Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C4Du; break;
        case 0x0C4Du:
            vm->cpu.ip = 0x0C4Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x0C52u; break;
        case 0x0C52u:
            vm->cpu.ip = 0x0C52u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0C56u; break;
        case 0x0C56u:
            vm->cpu.ip = 0x0C56u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C58u; break;
        case 0x0C58u:
            vm->cpu.ip = 0x0C58u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C5Au; break;
        case 0x0C5Au:
            vm->cpu.ip = 0x0C5Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0C5Cu; break;
        case 0x0C5Cu:
            vm->cpu.ip = 0x0C5Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0C5Eu; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x558Eu))));
            pc = 0x0C62u; break;
        case 0x0C62u:
            vm->cpu.ip = 0x0C62u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C64u; break;
        case 0x0C64u:
            vm->cpu.ip = 0x0C64u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0C65u; break;
        case 0x0C65u:
            vm->cpu.ip = 0x0C65u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C68u; break;
        case 0x0C68u:
            vm->cpu.ip = 0x0C68u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C6Cu; break;
        case 0x0C6Cu:
            vm->cpu.ip = 0x0C6Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0C74u : 0x0C6Eu; break;
        case 0x0C6Eu:
            vm->cpu.ip = 0x0C6Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0C72u; break;
        case 0x0C72u:
            vm->cpu.ip = 0x0C72u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C78u : 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0C78u; break;
        case 0x0C78u:
            vm->cpu.ip = 0x0C78u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C7Bu; break;
        case 0x0C7Bu:
            vm->cpu.ip = 0x0C7Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0C80u; break;
        case 0x0C80u:
            vm->cpu.ip = 0x0C80u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x0C84u; break;
        case 0x0C84u:
            vm->cpu.ip = 0x0C84u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x0C88u; break;
        case 0x0C88u:
            vm->cpu.ip = 0x0C88u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x0C8Bu; break;
        case 0x0C8Bu:
            vm->cpu.ip = 0x0C8Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.dx));
            pc = 0x0C8Eu; break;
        case 0x0C8Eu:
            vm->cpu.ip = 0x0C8Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0C91u; break;
        case 0x0C91u:
            vm->cpu.ip = 0x0C91u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C97u; break;
        case 0x0C97u:
            vm->cpu.ip = 0x0C97u;
            pc = pr_cc_e(&vm->cpu) ? 0x0CA4u : 0x0C99u; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0C9Cu; break;
        case 0x0C9Cu:
            vm->cpu.ip = 0x0C9Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CACu : 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0CA6u; break;
        case 0x0CA6u:
            vm->cpu.ip = 0x0CA6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x0CA9u; break;
        case 0x0CA9u:
            vm->cpu.ip = 0x0CA9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CACu; break;
        case 0x0CACu:
            vm->cpu.ip = 0x0CACu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0CB2u; break;
        case 0x0CB2u:
            vm->cpu.ip = 0x0CB2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CB7u : 0x0CB4u; break;
        case 0x0CB4u:
            vm->cpu.ip = 0x0CB4u;
            pc = 0x0D3Cu; break;
        case 0x0CB7u:
            vm->cpu.ip = 0x0CB7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CBAu; break;
        case 0x0CBAu:
            vm->cpu.ip = 0x0CBAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CBDu; break;
        case 0x0CBDu:
            vm->cpu.ip = 0x0CBDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0CC0u; break;
        case 0x0CC0u:
            vm->cpu.ip = 0x0CC0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            st = pr_vm_call_far(vm, 0x0CC8u, 0x0068u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CC8u:
            vm->cpu.ip = 0x0CC8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0CCAu; break;
        case 0x0CCAu:
            vm->cpu.ip = 0x0CCAu;
            pc = pr_cc_e(&vm->cpu) ? 0x0D3Cu : 0x0CCCu; break;
        case 0x0CCCu:
            vm->cpu.ip = 0x0CCCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0CD2u; break;
        case 0x0CD2u:
            vm->cpu.ip = 0x0CD2u;
            st = pr_vm_call_far(vm, 0x0CD7u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CDAu; break;
        case 0x0CDAu:
            vm->cpu.ip = 0x0CDAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0CE0u; break;
        case 0x0CE0u:
            vm->cpu.ip = 0x0CE0u;
            st = pr_vm_call_far(vm, 0x0CE5u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CE8u; break;
        case 0x0CE8u:
            vm->cpu.ip = 0x0CE8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CEDu; break;
        case 0x0CEDu:
            vm->cpu.ip = 0x0CEDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CF0u; break;
        case 0x0CF0u:
            vm->cpu.ip = 0x0CF0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CF3u; break;
        case 0x0CF3u:
            vm->cpu.ip = 0x0CF3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CF6u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            st = pr_vm_call_far(vm, 0x0CFBu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CFCu; break;
        case 0x0CFCu:
            vm->cpu.ip = 0x0CFCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CFFu; break;
        case 0x0CFFu:
            vm->cpu.ip = 0x0CFFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            st = pr_vm_call_far(vm, 0x0D07u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x0D0Bu; break;
        case 0x0D0Bu:
            vm->cpu.ip = 0x0D0Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D0Cu; break;
        case 0x0D0Cu:
            vm->cpu.ip = 0x0D0Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D0Du; break;
        case 0x0D0Du:
            vm->cpu.ip = 0x0D0Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x0D10u; break;
        case 0x0D10u:
            vm->cpu.ip = 0x0D10u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D12u; break;
        case 0x0D12u:
            vm->cpu.ip = 0x0D12u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x0D15u; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D16u; break;
        case 0x0D16u:
            vm->cpu.ip = 0x0D16u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D17u; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x0D1Bu; break;
        case 0x0D1Bu:
            vm->cpu.ip = 0x0D1Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0D1Fu; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            st = pr_vm_call_far(vm, 0x0D24u, 0x03DBu, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D24u:
            vm->cpu.ip = 0x0D24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D26u; break;
        case 0x0D26u:
            vm->cpu.ip = 0x0D26u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D3Cu : 0x0D28u; break;
        case 0x0D28u:
            vm->cpu.ip = 0x0D28u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D2Fu; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0D32u; break;
        case 0x0D32u:
            vm->cpu.ip = 0x0D32u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0D34u; break;
        case 0x0D34u:
            vm->cpu.ip = 0x0D34u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0D36u; break;
        case 0x0D36u:
            vm->cpu.ip = 0x0D36u;
            pc = pr_cc_a(&vm->cpu) ? 0x0D3Cu : 0x0D38u; break;
        case 0x0D38u:
            vm->cpu.ip = 0x0D38u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0D3Cu; break;
        case 0x0D3Cu:
            vm->cpu.ip = 0x0D3Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D45u : 0x0D42u; break;
        case 0x0D42u:
            vm->cpu.ip = 0x0D42u;
            pc = 0x0E2Fu; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D4Bu; break;
        case 0x0D4Bu:
            vm->cpu.ip = 0x0D4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0D4Eu; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D4Fu; break;
        case 0x0D4Fu:
            vm->cpu.ip = 0x0D4Fu;
            st = pr_vm_call_far(vm, 0x0D54u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D54u:
            vm->cpu.ip = 0x0D54u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D5Bu; break;
        case 0x0D5Bu:
            vm->cpu.ip = 0x0D5Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D91u : 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D60u; break;
        case 0x0D60u:
            vm->cpu.ip = 0x0D60u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D63u; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0D65u; break;
        case 0x0D65u:
            vm->cpu.ip = 0x0D65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D66u; break;
        case 0x0D66u:
            vm->cpu.ip = 0x0D66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D68u; break;
        case 0x0D68u:
            vm->cpu.ip = 0x0D68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D69u; break;
        case 0x0D69u:
            vm->cpu.ip = 0x0D69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D6Cu; break;
        case 0x0D6Cu:
            vm->cpu.ip = 0x0D6Cu;
            st = pr_vm_call_far(vm, 0x0D71u, 0x0068u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D81u : 0x0D75u; break;
        case 0x0D75u:
            vm->cpu.ip = 0x0D75u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D78u; break;
        case 0x0D78u:
            vm->cpu.ip = 0x0D78u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D7Cu; break;
        case 0x0D7Cu:
            vm->cpu.ip = 0x0D7Cu;
            st = pr_vm_call_near(vm, 0x0D7Fu, 0x07F2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D7Fu:
            vm->cpu.ip = 0x0D7Fu;
            pc = 0x0D8Eu; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D84u; break;
        case 0x0D84u:
            vm->cpu.ip = 0x0D84u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D88u; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            st = pr_vm_call_near(vm, 0x0D8Bu, 0x0F4Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D8Bu:
            vm->cpu.ip = 0x0D8Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D8Eu; break;
        case 0x0D8Eu:
            vm->cpu.ip = 0x0D8Eu;
            pc = 0x0E2Fu; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D94u; break;
        case 0x0D94u:
            vm->cpu.ip = 0x0D94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x0D97u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D98u; break;
        case 0x0D98u:
            vm->cpu.ip = 0x0D98u;
            st = pr_vm_call_far(vm, 0x0D9Du, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D9Du:
            vm->cpu.ip = 0x0D9Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DA0u; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x0DA3u; break;
        case 0x0DA3u:
            vm->cpu.ip = 0x0DA3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0DA7u; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x0DABu; break;
        case 0x0DABu:
            vm->cpu.ip = 0x0DABu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0DAFu; break;
        case 0x0DAFu:
            vm->cpu.ip = 0x0DAFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DB3u; break;
        case 0x0DB3u:
            vm->cpu.ip = 0x0DB3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x0DBBu; break;
        case 0x0DBBu:
            vm->cpu.ip = 0x0DBBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x0DBEu; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.dx));
            pc = 0x0DC1u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DC7u; break;
        case 0x0DC7u:
            vm->cpu.ip = 0x0DC7u;
            st = pr_vm_call_far(vm, 0x0DCCu, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0E01u : 0x0DD0u; break;
        case 0x0DD0u:
            vm->cpu.ip = 0x0DD0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0DD3u; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DD6u; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            st = pr_vm_call_far(vm, 0x0DDBu, 0x00BAu, 0x2E46u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E01u : 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DE5u; break;
        case 0x0DE5u:
            vm->cpu.ip = 0x0DE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DE7u; break;
        case 0x0DE7u:
            vm->cpu.ip = 0x0DE7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DE8u; break;
        case 0x0DE8u:
            vm->cpu.ip = 0x0DE8u;
            st = pr_vm_call_far(vm, 0x0DEDu, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DEFu; break;
        case 0x0DEFu:
            vm->cpu.ip = 0x0DEFu;
            pc = pr_cc_be(&vm->cpu) ? 0x0E01u : 0x0DF1u; break;
        case 0x0DF1u:
            vm->cpu.ip = 0x0DF1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0DF4u; break;
        case 0x0DF4u:
            vm->cpu.ip = 0x0DF4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DF7u; break;
        case 0x0DF7u:
            vm->cpu.ip = 0x0DF7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            st = pr_vm_call_near(vm, 0x0DFBu, 0x13CAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0DFFu; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            pc = 0x0E2Fu; break;
        case 0x0E01u:
            vm->cpu.ip = 0x0E01u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E04u; break;
        case 0x0E04u:
            vm->cpu.ip = 0x0E04u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E07u; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0E0Au; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0E0Du; break;
        case 0x0E0Du:
            vm->cpu.ip = 0x0E0Du;
            st = pr_vm_call_far(vm, 0x0E12u, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0E14u; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E2Bu : 0x0E16u; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E19u; break;
        case 0x0E19u:
            vm->cpu.ip = 0x0E19u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0E1Fu; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            st = pr_vm_call_far(vm, 0x0E27u, 0x0068u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0E29u; break;
        case 0x0E29u:
            vm->cpu.ip = 0x0E29u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E2Fu : 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0E2Fu; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E33u; break;
        case 0x0E33u:
            vm->cpu.ip = 0x0E33u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E67u : 0x0E35u; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E38u; break;
        case 0x0E38u:
            vm->cpu.ip = 0x0E38u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E3Bu; break;
        case 0x0E3Bu:
            vm->cpu.ip = 0x0E3Bu;
            st = pr_vm_call_far(vm, 0x0E40u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E40u:
            vm->cpu.ip = 0x0E40u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E44u; break;
        case 0x0E44u:
            vm->cpu.ip = 0x0E44u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E47u; break;
        case 0x0E47u:
            vm->cpu.ip = 0x0E47u;
            st = pr_vm_call_far(vm, 0x0E4Cu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Du; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0E4Fu; break;
        case 0x0E4Fu:
            vm->cpu.ip = 0x0E4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E50u; break;
        case 0x0E50u:
            vm->cpu.ip = 0x0E50u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E53u; break;
        case 0x0E53u:
            vm->cpu.ip = 0x0E53u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E56u; break;
        case 0x0E56u:
            vm->cpu.ip = 0x0E56u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0E59u; break;
        case 0x0E59u:
            vm->cpu.ip = 0x0E59u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0E5Cu; break;
        case 0x0E5Cu:
            vm->cpu.ip = 0x0E5Cu;
            st = pr_vm_call_far(vm, 0x0E61u, 0x0068u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E61u:
            vm->cpu.ip = 0x0E61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E62u; break;
        case 0x0E62u:
            vm->cpu.ip = 0x0E62u;
            st = pr_vm_call_far(vm, 0x0E67u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E67u:
            vm->cpu.ip = 0x0E67u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E6Bu; break;
        case 0x0E6Bu:
            vm->cpu.ip = 0x0E6Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E70u : 0x0E6Du; break;
        case 0x0E6Du:
            vm->cpu.ip = 0x0E6Du;
            pc = 0x0F37u; break;
        case 0x0E70u:
            vm->cpu.ip = 0x0E70u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E76u; break;
        case 0x0E76u:
            vm->cpu.ip = 0x0E76u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0E79u; break;
        case 0x0E79u:
            vm->cpu.ip = 0x0E79u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0E7Cu; break;
        case 0x0E7Cu:
            vm->cpu.ip = 0x0E7Cu;
            st = pr_vm_call_far(vm, 0x0E81u, 0x0068u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E81u:
            vm->cpu.ip = 0x0E81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0E83u; break;
        case 0x0E83u:
            vm->cpu.ip = 0x0E83u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E96u : 0x0E85u; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E8Bu; break;
        case 0x0E8Bu:
            vm->cpu.ip = 0x0E8Bu;
            st = pr_vm_call_far(vm, 0x0E90u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E90u:
            vm->cpu.ip = 0x0E90u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E93u; break;
        case 0x0E93u:
            vm->cpu.ip = 0x0E93u;
            pc = 0x0F37u; break;
        case 0x0E96u:
            vm->cpu.ip = 0x0E96u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E99u; break;
        case 0x0E99u:
            vm->cpu.ip = 0x0E99u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0E9Fu; break;
        case 0x0E9Fu:
            vm->cpu.ip = 0x0E9Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            st = pr_vm_call_far(vm, 0x0EA7u, 0x0068u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EA7u:
            vm->cpu.ip = 0x0EA7u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0EA9u; break;
        case 0x0EA9u:
            vm->cpu.ip = 0x0EA9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0EACu; break;
        case 0x0EACu:
            vm->cpu.ip = 0x0EACu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x0EAFu; break;
        case 0x0EAFu:
            vm->cpu.ip = 0x0EAFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0EB2u; break;
        case 0x0EB2u:
            vm->cpu.ip = 0x0EB2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EB5u; break;
        case 0x0EB5u:
            vm->cpu.ip = 0x0EB5u;
            st = pr_vm_call_far(vm, 0x0EBAu, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EBAu:
            vm->cpu.ip = 0x0EBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0EBCu; break;
        case 0x0EBCu:
            vm->cpu.ip = 0x0EBCu;
            pc = pr_cc_e(&vm->cpu) ? 0x0EFDu : 0x0EBEu; break;
        case 0x0EBEu:
            vm->cpu.ip = 0x0EBEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0EC1u; break;
        case 0x0EC1u:
            vm->cpu.ip = 0x0EC1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EC4u; break;
        case 0x0EC4u:
            vm->cpu.ip = 0x0EC4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EC8u; break;
        case 0x0EC8u:
            vm->cpu.ip = 0x0EC8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EC9u; break;
        case 0x0EC9u:
            vm->cpu.ip = 0x0EC9u;
            st = pr_vm_call_far(vm, 0x0ECEu, 0x00BAu, 0x2E8Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ECEu:
            vm->cpu.ip = 0x0ECEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0ED1u; break;
        case 0x0ED1u:
            vm->cpu.ip = 0x0ED1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0ED7u; break;
        case 0x0ED7u:
            vm->cpu.ip = 0x0ED7u;
            st = pr_vm_call_far(vm, 0x0EDCu, 0x00BAu, 0x2E46u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EDCu:
            vm->cpu.ip = 0x0EDCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0EDEu; break;
        case 0x0EDEu:
            vm->cpu.ip = 0x0EDEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0EFDu : 0x0EE0u; break;
        case 0x0EE0u:
            vm->cpu.ip = 0x0EE0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0EE3u; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EE6u; break;
        case 0x0EE6u:
            vm->cpu.ip = 0x0EE6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0EE9u; break;
        case 0x0EE9u:
            vm->cpu.ip = 0x0EE9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0EECu; break;
        case 0x0EECu:
            vm->cpu.ip = 0x0EECu;
            st = pr_vm_call_far(vm, 0x0EF1u, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0EF3u; break;
        case 0x0EF3u:
            vm->cpu.ip = 0x0EF3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EFDu : 0x0EF5u; break;
        case 0x0EF5u:
            vm->cpu.ip = 0x0EF5u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0EF7u; break;
        case 0x0EF7u:
            vm->cpu.ip = 0x0EF7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0EFAu; break;
        case 0x0EFAu:
            vm->cpu.ip = 0x0EFAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x0EFDu; break;
        case 0x0EFDu:
            vm->cpu.ip = 0x0EFDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0F00u; break;
        case 0x0F00u:
            vm->cpu.ip = 0x0F00u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F03u; break;
        case 0x0F03u:
            vm->cpu.ip = 0x0F03u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0F06u; break;
        case 0x0F06u:
            vm->cpu.ip = 0x0F06u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x0F0Fu; break;
        case 0x0F0Fu:
            vm->cpu.ip = 0x0F0Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x0F12u; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0F15u; break;
        case 0x0F15u:
            vm->cpu.ip = 0x0F15u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F16u; break;
        case 0x0F16u:
            vm->cpu.ip = 0x0F16u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F17u; break;
        case 0x0F17u:
            vm->cpu.ip = 0x0F17u;
            st = pr_vm_call_far(vm, 0x0F1Cu, 0x0068u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F1Cu:
            vm->cpu.ip = 0x0F1Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F20u; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F28u : 0x0F22u; break;
        case 0x0F22u:
            vm->cpu.ip = 0x0F22u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x0F26u; break;
        case 0x0F26u:
            vm->cpu.ip = 0x0F26u;
            pc = 0x0F37u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0F2Bu; break;
        case 0x0F2Bu:
            vm->cpu.ip = 0x0F2Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F31u; break;
        case 0x0F31u:
            vm->cpu.ip = 0x0F31u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F37u : 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0F37u; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            pc = 0x0B7Eu; break;
        case 0x0F3Au:
            vm->cpu.ip = 0x0F3Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F3Eu; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F43u : 0x0F42u; break;
        case 0x0F42u:
            vm->cpu.ip = 0x0F42u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0F49u; break;
        case 0x0F49u:
            vm->cpu.ip = 0x0F49u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0F4Bu; break;
        case 0x0F4Bu:
            vm->cpu.ip = 0x0F4Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0F4Cu; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_0b3c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_0b3c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
