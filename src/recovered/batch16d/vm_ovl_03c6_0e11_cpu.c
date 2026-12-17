#include "poolrad/batch16d_vm.h"

/* OVL_03C6_0E11: canonical_seg=0x03C6 entry=0x0E11 reachable_end=0x10A7 (662 code B, 662 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_0e11(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0E11u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0E11u:
            vm->cpu.ip = 0x0E11u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0E14u; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x0E17u; break;
        case 0x0E17u:
            vm->cpu.ip = 0x0E17u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0E19u; break;
        case 0x0E19u:
            vm->cpu.ip = 0x0E19u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            st = pr_vm_call_far(vm, 0x0E1Fu, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0E24u; break;
        case 0x0E24u:
            vm->cpu.ip = 0x0E24u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E37u : 0x0E26u; break;
        case 0x0E26u:
            vm->cpu.ip = 0x0E26u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x261Eu)));
            pc = 0x0E2Au; break;
        case 0x0E2Au:
            vm->cpu.ip = 0x0E2Au;
            st = pr_vm_call_far(vm, 0x0E2Fu, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            st = pr_vm_call_far(vm, 0x0E34u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E34u:
            vm->cpu.ip = 0x0E34u;
            pc = 0x1098u; break;
        case 0x0E37u:
            vm->cpu.ip = 0x0E37u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0E3Bu; break;
        case 0x0E3Bu:
            vm->cpu.ip = 0x0E3Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x0E3Fu; break;
        case 0x0E3Fu:
            vm->cpu.ip = 0x0E3Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0E63u : 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x70C7u))));
            pc = 0x0E44u; break;
        case 0x0E44u:
            vm->cpu.ip = 0x0E44u;
            pr_vm_cbw(vm);
            pc = 0x0E45u; break;
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x0E48u; break;
        case 0x0E48u:
            vm->cpu.ip = 0x0E48u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0E4Au; break;
        case 0x0E4Au:
            vm->cpu.ip = 0x0E4Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0E4Cu; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D6u)));
            pc = 0x0E50u; break;
        case 0x0E50u:
            vm->cpu.ip = 0x0E50u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D8u)));
            pc = 0x0E54u; break;
        case 0x0E54u:
            vm->cpu.ip = 0x0E54u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E57u; break;
        case 0x0E57u:
            vm->cpu.ip = 0x0E57u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E5Eu : 0x0E59u; break;
        case 0x0E59u:
            vm->cpu.ip = 0x0E59u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E5Cu; break;
        case 0x0E5Cu:
            vm->cpu.ip = 0x0E5Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0E63u : 0x0E5Eu; break;
        case 0x0E5Eu:
            vm->cpu.ip = 0x0E5Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0E61u; break;
        case 0x0E61u:
            vm->cpu.ip = 0x0E61u;
            pc = 0x0E3Bu; break;
        case 0x0E63u:
            vm->cpu.ip = 0x0E63u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x0E67u; break;
        case 0x0E67u:
            vm->cpu.ip = 0x0E67u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0E6Cu : 0x0E69u; break;
        case 0x0E69u:
            vm->cpu.ip = 0x0E69u;
            pc = 0x10A1u; break;
        case 0x0E6Cu:
            vm->cpu.ip = 0x0E6Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E6Fu; break;
        case 0x0E6Fu:
            vm->cpu.ip = 0x0E6Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E72u; break;
        case 0x0E72u:
            vm->cpu.ip = 0x0E72u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            st = pr_vm_call_near(vm, 0x0E76u, 0x0C5Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E76u:
            vm->cpu.ip = 0x0E76u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E79u; break;
        case 0x0E79u:
            vm->cpu.ip = 0x0E79u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E7Cu; break;
        case 0x0E7Cu:
            vm->cpu.ip = 0x0E7Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E7Fu; break;
        case 0x0E7Fu:
            vm->cpu.ip = 0x0E7Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            st = pr_vm_call_near(vm, 0x0E83u, 0x0BE7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E83u:
            vm->cpu.ip = 0x0E83u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E86u; break;
        case 0x0E86u:
            vm->cpu.ip = 0x0E86u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E89u; break;
        case 0x0E89u:
            vm->cpu.ip = 0x0E89u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E8Cu; break;
        case 0x0E8Cu:
            vm->cpu.ip = 0x0E8Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E8Du; break;
        case 0x0E8Du:
            vm->cpu.ip = 0x0E8Du;
            st = pr_vm_call_near(vm, 0x0E90u, 0x0C0Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E90u:
            vm->cpu.ip = 0x0E90u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E93u; break;
        case 0x0E93u:
            vm->cpu.ip = 0x0E93u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0E96u; break;
        case 0x0E96u:
            vm->cpu.ip = 0x0E96u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E99u; break;
        case 0x0E99u:
            vm->cpu.ip = 0x0E99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E9Bu; break;
        case 0x0E9Bu:
            vm->cpu.ip = 0x0E9Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E9Du; break;
        case 0x0E9Du:
            vm->cpu.ip = 0x0E9Du;
            st = pr_vm_call_near(vm, 0x0EA0u, 0x071Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EA0u:
            vm->cpu.ip = 0x0EA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EB6u : 0x0EA4u; break;
        case 0x0EA4u:
            vm->cpu.ip = 0x0EA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0EA7u; break;
        case 0x0EA7u:
            vm->cpu.ip = 0x0EA7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0EABu; break;
        case 0x0EABu:
            vm->cpu.ip = 0x0EABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EACu; break;
        case 0x0EACu:
            vm->cpu.ip = 0x0EACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0EAEu; break;
        case 0x0EAEu:
            vm->cpu.ip = 0x0EAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EAFu; break;
        case 0x0EAFu:
            vm->cpu.ip = 0x0EAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0EB1u; break;
        case 0x0EB1u:
            vm->cpu.ip = 0x0EB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EB2u; break;
        case 0x0EB2u:
            vm->cpu.ip = 0x0EB2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EB3u; break;
        case 0x0EB3u:
            vm->cpu.ip = 0x0EB3u;
            st = pr_vm_call_near(vm, 0x0EB6u, 0x0996u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EB6u:
            vm->cpu.ip = 0x0EB6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0EB8u; break;
        case 0x0EB8u:
            vm->cpu.ip = 0x0EB8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EB9u; break;
        case 0x0EB9u:
            vm->cpu.ip = 0x0EB9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0EBBu; break;
        case 0x0EBBu:
            vm->cpu.ip = 0x0EBBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EBCu; break;
        case 0x0EBCu:
            vm->cpu.ip = 0x0EBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0EBFu; break;
        case 0x0EBFu:
            vm->cpu.ip = 0x0EBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EC0u; break;
        case 0x0EC0u:
            vm->cpu.ip = 0x0EC0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EC1u; break;
        case 0x0EC1u:
            vm->cpu.ip = 0x0EC1u;
            st = pr_vm_call_near(vm, 0x0EC4u, 0x052Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EC4u:
            vm->cpu.ip = 0x0EC4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0EC8u; break;
        case 0x0EC8u:
            vm->cpu.ip = 0x0EC8u;
            pc = 0x0ECDu; break;
        case 0x0ECAu:
            vm->cpu.ip = 0x0ECAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0ECDu; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0ED0u; break;
        case 0x0ED0u:
            vm->cpu.ip = 0x0ED0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0ED2u; break;
        case 0x0ED2u:
            vm->cpu.ip = 0x0ED2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0ED6u; break;
        case 0x0ED6u:
            vm->cpu.ip = 0x0ED6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0ED8u; break;
        case 0x0ED8u:
            vm->cpu.ip = 0x0ED8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au))));
            pc = 0x0EDCu; break;
        case 0x0EDCu:
            vm->cpu.ip = 0x0EDCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EDDu; break;
        case 0x0EDDu:
            vm->cpu.ip = 0x0EDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0EE0u; break;
        case 0x0EE0u:
            vm->cpu.ip = 0x0EE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EE1u; break;
        case 0x0EE1u:
            vm->cpu.ip = 0x0EE1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x0EE4u; break;
        case 0x0EE4u:
            vm->cpu.ip = 0x0EE4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EE5u; break;
        case 0x0EE5u:
            vm->cpu.ip = 0x0EE5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EE6u; break;
        case 0x0EE6u:
            vm->cpu.ip = 0x0EE6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0EE9u; break;
        case 0x0EE9u:
            vm->cpu.ip = 0x0EE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EEAu; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EEBu; break;
        case 0x0EEBu:
            vm->cpu.ip = 0x0EEBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EECu; break;
        case 0x0EECu:
            vm->cpu.ip = 0x0EECu;
            st = pr_vm_call_near(vm, 0x0EEFu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EEFu:
            vm->cpu.ip = 0x0EEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0EF1u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F44u : 0x0EF3u; break;
        case 0x0EF3u:
            vm->cpu.ip = 0x0EF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0EF6u; break;
        case 0x0EF6u:
            vm->cpu.ip = 0x0EF6u;
            pr_vm_cbw(vm);
            pc = 0x0EF7u; break;
        case 0x0EF7u:
            vm->cpu.ip = 0x0EF7u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0EF9u; break;
        case 0x0EF9u:
            vm->cpu.ip = 0x0EF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0EFCu; break;
        case 0x0EFCu:
            vm->cpu.ip = 0x0EFCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0EFEu; break;
        case 0x0EFEu:
            vm->cpu.ip = 0x0EFEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F00u; break;
        case 0x0F00u:
            vm->cpu.ip = 0x0F00u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x604Au))));
            pc = 0x0F04u; break;
        case 0x0F04u:
            vm->cpu.ip = 0x0F04u;
            pr_vm_cbw(vm);
            pc = 0x0F05u; break;
        case 0x0F05u:
            vm->cpu.ip = 0x0F05u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0F07u; break;
        case 0x0F07u:
            vm->cpu.ip = 0x0F07u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x0F0Du; break;
        case 0x0F0Du:
            vm->cpu.ip = 0x0F0Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F0Eu; break;
        case 0x0F0Eu:
            vm->cpu.ip = 0x0F0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0F11u; break;
        case 0x0F11u:
            vm->cpu.ip = 0x0F11u;
            pr_vm_cbw(vm);
            pc = 0x0F12u; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F14u; break;
        case 0x0F14u:
            vm->cpu.ip = 0x0F14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0F17u; break;
        case 0x0F17u:
            vm->cpu.ip = 0x0F17u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F19u; break;
        case 0x0F19u:
            vm->cpu.ip = 0x0F19u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F1Bu; break;
        case 0x0F1Bu:
            vm->cpu.ip = 0x0F1Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6092u))));
            pc = 0x0F1Fu; break;
        case 0x0F1Fu:
            vm->cpu.ip = 0x0F1Fu;
            pr_vm_cbw(vm);
            pc = 0x0F20u; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0F22u; break;
        case 0x0F22u:
            vm->cpu.ip = 0x0F22u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x0F24u; break;
        case 0x0F24u:
            vm->cpu.ip = 0x0F24u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0F26u; break;
        case 0x0F26u:
            vm->cpu.ip = 0x0F26u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F29u; break;
        case 0x0F29u:
            vm->cpu.ip = 0x0F29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F2Bu; break;
        case 0x0F2Bu:
            vm->cpu.ip = 0x0F2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F2Cu; break;
        case 0x0F2Cu:
            vm->cpu.ip = 0x0F2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0F2Eu; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F2Fu; break;
        case 0x0F2Fu:
            vm->cpu.ip = 0x0F2Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5F1Cu)));
            pc = 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5F1Au)));
            pc = 0x0F37u; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0F3Bu; break;
        case 0x0F3Bu:
            vm->cpu.ip = 0x0F3Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x0F3Fu; break;
        case 0x0F3Fu:
            vm->cpu.ip = 0x0F3Fu;
            st = pr_vm_call_far(vm, 0x0F44u, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F44u:
            vm->cpu.ip = 0x0F44u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0F48u; break;
        case 0x0F48u:
            vm->cpu.ip = 0x0F48u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0ECAu : 0x0F4Au; break;
        case 0x0F4Au:
            vm->cpu.ip = 0x0F4Au;
            st = pr_vm_call_far(vm, 0x0F4Fu, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F52u; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0F57u; break;
        case 0x0F57u:
            vm->cpu.ip = 0x0F57u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F5Cu; break;
        case 0x0F5Cu:
            vm->cpu.ip = 0x0F5Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F61u : 0x0F5Eu; break;
        case 0x0F5Eu:
            vm->cpu.ip = 0x0F5Eu;
            pc = 0x100Au; break;
        case 0x0F61u:
            vm->cpu.ip = 0x0F61u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6715u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0F65u; break;
        case 0x0F65u:
            vm->cpu.ip = 0x0F65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0F68u; break;
        case 0x0F68u:
            vm->cpu.ip = 0x0F68u;
            pr_vm_cbw(vm);
            pc = 0x0F69u; break;
        case 0x0F69u:
            vm->cpu.ip = 0x0F69u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0F6Eu; break;
        case 0x0F6Eu:
            vm->cpu.ip = 0x0F6Eu;
            pr_vm_cbw(vm);
            pc = 0x0F6Fu; break;
        case 0x0F6Fu:
            vm->cpu.ip = 0x0F6Fu;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x0F72u; break;
        case 0x0F72u:
            vm->cpu.ip = 0x0F72u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0F74u; break;
        case 0x0F74u:
            vm->cpu.ip = 0x0F74u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0F78u; break;
        case 0x0F78u:
            vm->cpu.ip = 0x0F78u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0F7Au; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0F7Cu; break;
        case 0x0F7Cu:
            vm->cpu.ip = 0x0F7Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x0F80u; break;
        case 0x0F80u:
            vm->cpu.ip = 0x0F80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x0F83u; break;
        case 0x0F83u:
            vm->cpu.ip = 0x0F83u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F85u; break;
        case 0x0F85u:
            vm->cpu.ip = 0x0F85u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x0F88u; break;
        case 0x0F88u:
            vm->cpu.ip = 0x0F88u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0F8Au; break;
        case 0x0F8Au:
            vm->cpu.ip = 0x0F8Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F8Cu; break;
        case 0x0F8Cu:
            vm->cpu.ip = 0x0F8Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DCu), (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x0F90u; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0F93u; break;
        case 0x0F93u:
            vm->cpu.ip = 0x0F93u;
            pr_vm_cbw(vm);
            pc = 0x0F94u; break;
        case 0x0F94u:
            vm->cpu.ip = 0x0F94u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F96u; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0F99u; break;
        case 0x0F99u:
            vm->cpu.ip = 0x0F99u;
            pr_vm_cbw(vm);
            pc = 0x0F9Au; break;
        case 0x0F9Au:
            vm->cpu.ip = 0x0F9Au;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x0F9Du; break;
        case 0x0F9Du:
            vm->cpu.ip = 0x0F9Du;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0F9Fu; break;
        case 0x0F9Fu:
            vm->cpu.ip = 0x0F9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0FA3u; break;
        case 0x0FA3u:
            vm->cpu.ip = 0x0FA3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0FA5u; break;
        case 0x0FA5u:
            vm->cpu.ip = 0x0FA5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0FA7u; break;
        case 0x0FA7u:
            vm->cpu.ip = 0x0FA7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0007u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Eu); }
            pc = 0x0FACu; break;
        case 0x0FACu:
            vm->cpu.ip = 0x0FACu;
            pc = pr_cc_e(&vm->cpu) ? 0x0FCAu : 0x0FAEu; break;
        case 0x0FAEu:
            vm->cpu.ip = 0x0FAEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0FB1u; break;
        case 0x0FB1u:
            vm->cpu.ip = 0x0FB1u;
            pr_vm_cbw(vm);
            pc = 0x0FB2u; break;
        case 0x0FB2u:
            vm->cpu.ip = 0x0FB2u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0FB4u; break;
        case 0x0FB4u:
            vm->cpu.ip = 0x0FB4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pr_vm_cbw(vm);
            pc = 0x0FB8u; break;
        case 0x0FB8u:
            vm->cpu.ip = 0x0FB8u;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x0FBBu; break;
        case 0x0FBBu:
            vm->cpu.ip = 0x0FBBu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0FBDu; break;
        case 0x0FBDu:
            vm->cpu.ip = 0x0FBDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0FC1u; break;
        case 0x0FC1u:
            vm->cpu.ip = 0x0FC1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0FC5u; break;
        case 0x0FC5u:
            vm->cpu.ip = 0x0FC5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint8_t)(0x1Fu));
            pc = 0x0FCAu; break;
        case 0x0FCAu:
            vm->cpu.ip = 0x0FCAu;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FCDu; break;
        case 0x0FCDu:
            vm->cpu.ip = 0x0FCDu;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0FD0u; break;
        case 0x0FD0u:
            vm->cpu.ip = 0x0FD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x0FD3u; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x0FD8u; break;
        case 0x0FD8u:
            vm->cpu.ip = 0x0FD8u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0FDAu; break;
        case 0x0FDAu:
            vm->cpu.ip = 0x0FDAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FDCu; break;
        case 0x0FDCu:
            vm->cpu.ip = 0x0FDCu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D6u), (uint16_t)(vm->cpu.cx));
            pc = 0x0FE0u; break;
        case 0x0FE0u:
            vm->cpu.ip = 0x0FE0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D8u), (uint16_t)(vm->cpu.bx));
            pc = 0x0FE4u; break;
        case 0x0FE4u:
            vm->cpu.ip = 0x0FE4u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0FE7u; break;
        case 0x0FE7u:
            vm->cpu.ip = 0x0FE7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x0FEAu; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FECu; break;
        case 0x0FECu:
            vm->cpu.ip = 0x0FECu;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x0FEFu; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0FF1u; break;
        case 0x0FF1u:
            vm->cpu.ip = 0x0FF1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FF3u; break;
        case 0x0FF3u:
            vm->cpu.ip = 0x0FF3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DAu), (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0FFAu; break;
        case 0x0FFAu:
            vm->cpu.ip = 0x0FFAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x0FFDu; break;
        case 0x0FFDu:
            vm->cpu.ip = 0x0FFDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FFFu; break;
        case 0x0FFFu:
            vm->cpu.ip = 0x0FFFu;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1002u; break;
        case 0x1002u:
            vm->cpu.ip = 0x1002u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1004u; break;
        case 0x1004u:
            vm->cpu.ip = 0x1004u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1006u; break;
        case 0x1006u:
            vm->cpu.ip = 0x1006u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DBu), (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x100Au; break;
        case 0x100Au:
            vm->cpu.ip = 0x100Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x261Eu)));
            pc = 0x100Eu; break;
        case 0x100Eu:
            vm->cpu.ip = 0x100Eu;
            st = pr_vm_call_far(vm, 0x1013u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            st = pr_vm_call_far(vm, 0x1018u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1018u:
            vm->cpu.ip = 0x1018u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x101Au; break;
        case 0x101Au:
            vm->cpu.ip = 0x101Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x101Bu; break;
        case 0x101Bu:
            vm->cpu.ip = 0x101Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x101Du; break;
        case 0x101Du:
            vm->cpu.ip = 0x101Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x101Eu; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1021u; break;
        case 0x1021u:
            vm->cpu.ip = 0x1021u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            st = pr_vm_call_near(vm, 0x1026u, 0x052Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1026u:
            vm->cpu.ip = 0x1026u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x102Cu; break;
        case 0x102Cu:
            vm->cpu.ip = 0x102Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x102Du; break;
        case 0x102Du:
            vm->cpu.ip = 0x102Du;
            st = pr_vm_call_near(vm, 0x1030u, 0x0C5Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1030u:
            vm->cpu.ip = 0x1030u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1032u; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1034u; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1038u; break;
        case 0x1038u:
            vm->cpu.ip = 0x1038u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au), (uint8_t)(0x00u));
            pc = 0x103Du; break;
        case 0x103Du:
            vm->cpu.ip = 0x103Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            st = pr_vm_call_near(vm, 0x1041u, 0x03A0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1045u; break;
        case 0x1045u:
            vm->cpu.ip = 0x1045u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x1049u; break;
        case 0x1049u:
            vm->cpu.ip = 0x1049u;
            pr_vm_cbw(vm);
            pc = 0x104Au; break;
        case 0x104Au:
            vm->cpu.ip = 0x104Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x104Du; break;
        case 0x104Du:
            vm->cpu.ip = 0x104Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x104Eu; break;
        case 0x104Eu:
            vm->cpu.ip = 0x104Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1052u; break;
        case 0x1052u:
            vm->cpu.ip = 0x1052u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x1056u; break;
        case 0x1056u:
            vm->cpu.ip = 0x1056u;
            pr_vm_cbw(vm);
            pc = 0x1057u; break;
        case 0x1057u:
            vm->cpu.ip = 0x1057u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x105Au; break;
        case 0x105Au:
            vm->cpu.ip = 0x105Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x105Bu; break;
        case 0x105Bu:
            vm->cpu.ip = 0x105Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x105Du; break;
        case 0x105Du:
            vm->cpu.ip = 0x105Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x105Eu; break;
        case 0x105Eu:
            vm->cpu.ip = 0x105Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1060u; break;
        case 0x1060u:
            vm->cpu.ip = 0x1060u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1061u; break;
        case 0x1061u:
            vm->cpu.ip = 0x1061u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1062u; break;
        case 0x1062u:
            vm->cpu.ip = 0x1062u;
            st = pr_vm_call_near(vm, 0x1065u, 0x0996u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1065u:
            vm->cpu.ip = 0x1065u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x106Du; break;
        case 0x106Du:
            vm->cpu.ip = 0x106Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x00u));
            pc = 0x1072u; break;
        case 0x1072u:
            vm->cpu.ip = 0x1072u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1075u; break;
        case 0x1075u:
            vm->cpu.ip = 0x1075u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x107Au; break;
        case 0x107Au:
            vm->cpu.ip = 0x107Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1082u; break;
        case 0x1082u:
            vm->cpu.ip = 0x1082u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1087u; break;
        case 0x1087u:
            vm->cpu.ip = 0x1087u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x108Bu; break;
        case 0x108Bu:
            vm->cpu.ip = 0x108Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x108Eu; break;
        case 0x108Eu:
            vm->cpu.ip = 0x108Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1093u; break;
        case 0x1093u:
            vm->cpu.ip = 0x1093u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint8_t)(0x00u));
            pc = 0x1098u; break;
        case 0x1098u:
            vm->cpu.ip = 0x1098u;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x109Bu; break;
        case 0x109Bu:
            vm->cpu.ip = 0x109Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x109Cu; break;
        case 0x109Cu:
            vm->cpu.ip = 0x109Cu;
            st = pr_vm_call_far(vm, 0x10A1u, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10A1u:
            vm->cpu.ip = 0x10A1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10A3u; break;
        case 0x10A3u:
            vm->cpu.ip = 0x10A3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10A4u; break;
        case 0x10A4u:
            vm->cpu.ip = 0x10A4u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_0e11(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_0e11(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
