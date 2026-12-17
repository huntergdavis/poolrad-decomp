#include "poolrad/batch16b_vm.h"

/* OVL_005E_37E4: canonical_seg=0x005E entry=0x37E4 reachable_end=0x39C9 (485 code B, 494 bound B) */
pr_vm_status pr_vm_body_ovl_005e_37e4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x37E4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x37E4u:
            vm->cpu.ip = 0x37E4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x37E5u; break;
        case 0x37E5u:
            vm->cpu.ip = 0x37E5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x37E7u; break;
        case 0x37E7u:
            vm->cpu.ip = 0x37E7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x37EAu; break;
        case 0x37EAu:
            vm->cpu.ip = 0x37EAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x37EEu; break;
        case 0x37EEu:
            vm->cpu.ip = 0x37EEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x37F2u; break;
        case 0x37F2u:
            vm->cpu.ip = 0x37F2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x37F6u; break;
        case 0x37F6u:
            vm->cpu.ip = 0x37F6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x37F9u; break;
        case 0x37F9u:
            vm->cpu.ip = 0x37F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x37FEu; break;
        case 0x37FEu:
            vm->cpu.ip = 0x37FEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x3802u; break;
        case 0x3802u:
            vm->cpu.ip = 0x3802u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x3806u; break;
        case 0x3806u:
            vm->cpu.ip = 0x3806u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x3809u; break;
        case 0x3809u:
            vm->cpu.ip = 0x3809u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.dx));
            pc = 0x380Cu; break;
        case 0x380Cu:
            vm->cpu.ip = 0x380Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3810u; break;
        case 0x3810u:
            vm->cpu.ip = 0x3810u;
            pc = pr_cc_ne(&vm->cpu) ? 0x384Bu : 0x3812u; break;
        case 0x3812u:
            vm->cpu.ip = 0x3812u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x3815u; break;
        case 0x3815u:
            vm->cpu.ip = 0x3815u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x3818u; break;
        case 0x3818u:
            vm->cpu.ip = 0x3818u;
            pc = pr_cc_e(&vm->cpu) ? 0x385Du : 0x381Au; break;
        case 0x381Au:
            vm->cpu.ip = 0x381Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x381Du; break;
        case 0x381Du:
            vm->cpu.ip = 0x381Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x3822u; break;
        case 0x3822u:
            vm->cpu.ip = 0x3822u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3825u; break;
        case 0x3825u:
            vm->cpu.ip = 0x3825u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu)));
            pc = 0x382Au; break;
        case 0x382Au:
            vm->cpu.ip = 0x382Au;
            pc = pr_cc_e(&vm->cpu) ? 0x384Bu : 0x382Cu; break;
        case 0x382Cu:
            vm->cpu.ip = 0x382Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x382Fu; break;
        case 0x382Fu:
            vm->cpu.ip = 0x382Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3835u; break;
        case 0x3835u:
            vm->cpu.ip = 0x3835u;
            pc = pr_cc_e(&vm->cpu) ? 0x384Bu : 0x3837u; break;
        case 0x3837u:
            vm->cpu.ip = 0x3837u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x383Au; break;
        case 0x383Au:
            vm->cpu.ip = 0x383Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x383Du; break;
        case 0x383Du:
            vm->cpu.ip = 0x383Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x3840u; break;
        case 0x3840u:
            vm->cpu.ip = 0x3840u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x3843u; break;
        case 0x3843u:
            vm->cpu.ip = 0x3843u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3844u; break;
        case 0x3844u:
            vm->cpu.ip = 0x3844u;
            st = pr_vm_call_near(vm, 0x3847u, 0x1085u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3847u:
            vm->cpu.ip = 0x3847u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x3849u; break;
        case 0x3849u:
            vm->cpu.ip = 0x3849u;
            pc = pr_cc_ne(&vm->cpu) ? 0x385Du : 0x384Bu; break;
        case 0x384Bu:
            vm->cpu.ip = 0x384Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x384Eu; break;
        case 0x384Eu:
            vm->cpu.ip = 0x384Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x3853u; break;
        case 0x3853u:
            vm->cpu.ip = 0x3853u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x3855u; break;
        case 0x3855u:
            vm->cpu.ip = 0x3855u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x3859u; break;
        case 0x3859u:
            vm->cpu.ip = 0x3859u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x385Du; break;
        case 0x385Du:
            vm->cpu.ip = 0x385Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3860u; break;
        case 0x3860u:
            vm->cpu.ip = 0x3860u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x3865u; break;
        case 0x3865u:
            vm->cpu.ip = 0x3865u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x3869u; break;
        case 0x3869u:
            vm->cpu.ip = 0x3869u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu))));
            pc = 0x386Du; break;
        case 0x386Du:
            vm->cpu.ip = 0x386Du;
            pc = pr_cc_e(&vm->cpu) ? 0x3873u : 0x386Fu; break;
        case 0x386Fu:
            vm->cpu.ip = 0x386Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x3873u; break;
        case 0x3873u:
            vm->cpu.ip = 0x3873u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3877u; break;
        case 0x3877u:
            vm->cpu.ip = 0x3877u;
            pc = pr_cc_e(&vm->cpu) ? 0x387Cu : 0x3879u; break;
        case 0x3879u:
            vm->cpu.ip = 0x3879u;
            pc = 0x39B1u; break;
        case 0x387Cu:
            vm->cpu.ip = 0x387Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3880u; break;
        case 0x3880u:
            vm->cpu.ip = 0x3880u;
            pc = pr_cc_e(&vm->cpu) ? 0x3885u : 0x3882u; break;
        case 0x3882u:
            vm->cpu.ip = 0x3882u;
            pc = 0x39B1u; break;
        case 0x3885u:
            vm->cpu.ip = 0x3885u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x3888u; break;
        case 0x3888u:
            vm->cpu.ip = 0x3888u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x388Bu; break;
        case 0x388Bu:
            vm->cpu.ip = 0x388Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x388Fu; break;
        case 0x388Fu:
            vm->cpu.ip = 0x388Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x38A0u : 0x3891u; break;
        case 0x3891u:
            vm->cpu.ip = 0x3891u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3895u; break;
        case 0x3895u:
            vm->cpu.ip = 0x3895u;
            pc = pr_cc_ne(&vm->cpu) ? 0x38A0u : 0x3897u; break;
        case 0x3897u:
            vm->cpu.ip = 0x3897u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x389Bu; break;
        case 0x389Bu:
            vm->cpu.ip = 0x389Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x01u));
            pc = 0x38A0u; break;
        case 0x38A0u:
            vm->cpu.ip = 0x38A0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x14u));
            pc = 0x38A4u; break;
        case 0x38A4u:
            vm->cpu.ip = 0x38A4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x38A7u; break;
        case 0x38A7u:
            vm->cpu.ip = 0x38A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x38AAu; break;
        case 0x38AAu:
            vm->cpu.ip = 0x38AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x38ADu; break;
        case 0x38ADu:
            vm->cpu.ip = 0x38ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38AEu; break;
        case 0x38AEu:
            vm->cpu.ip = 0x38AEu;
            st = pr_vm_call_far(vm, 0x38B3u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x38B3u:
            vm->cpu.ip = 0x38B3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x38B6u; break;
        case 0x38B6u:
            vm->cpu.ip = 0x38B6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x38BAu; break;
        case 0x38BAu:
            vm->cpu.ip = 0x38BAu;
            pc = pr_cc_a(&vm->cpu) ? 0x38BFu : 0x38BCu; break;
        case 0x38BCu:
            vm->cpu.ip = 0x38BCu;
            pc = 0x39A4u; break;
        case 0x38BFu:
            vm->cpu.ip = 0x38BFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x38C3u; break;
        case 0x38C3u:
            vm->cpu.ip = 0x38C3u;
            pc = pr_cc_e(&vm->cpu) ? 0x38C8u : 0x38C5u; break;
        case 0x38C5u:
            vm->cpu.ip = 0x38C5u;
            pc = 0x39A4u; break;
        case 0x38C8u:
            vm->cpu.ip = 0x38C8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x38CCu; break;
        case 0x38CCu:
            vm->cpu.ip = 0x38CCu;
            pc = pr_cc_a(&vm->cpu) ? 0x38D1u : 0x38CEu; break;
        case 0x38CEu:
            vm->cpu.ip = 0x38CEu;
            pc = 0x39A4u; break;
        case 0x38D1u:
            vm->cpu.ip = 0x38D1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x38D4u; break;
        case 0x38D4u:
            vm->cpu.ip = 0x38D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x38D6u; break;
        case 0x38D6u:
            vm->cpu.ip = 0x38D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38D7u; break;
        case 0x38D7u:
            vm->cpu.ip = 0x38D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x38DAu; break;
        case 0x38DAu:
            vm->cpu.ip = 0x38DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38DBu; break;
        case 0x38DBu:
            vm->cpu.ip = 0x38DBu;
            st = pr_vm_call_far(vm, 0x38E0u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x38E0u:
            vm->cpu.ip = 0x38E0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x38E3u; break;
        case 0x38E3u:
            vm->cpu.ip = 0x38E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x38E6u; break;
        case 0x38E6u:
            vm->cpu.ip = 0x38E6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x38E8u; break;
        case 0x38E8u:
            vm->cpu.ip = 0x38E8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x38EAu; break;
        case 0x38EAu:
            vm->cpu.ip = 0x38EAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6DE4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x38EFu; break;
        case 0x38EFu:
            vm->cpu.ip = 0x38EFu;
            pc = pr_cc_a(&vm->cpu) ? 0x38F4u : 0x38F1u; break;
        case 0x38F1u:
            vm->cpu.ip = 0x38F1u;
            pc = 0x39A1u; break;
        case 0x38F4u:
            vm->cpu.ip = 0x38F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x38F7u; break;
        case 0x38F7u:
            vm->cpu.ip = 0x38F7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x38F9u; break;
        case 0x38F9u:
            vm->cpu.ip = 0x38F9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x38FBu; break;
        case 0x38FBu:
            vm->cpu.ip = 0x38FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x38FFu; break;
        case 0x38FFu:
            vm->cpu.ip = 0x38FFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3901u; break;
        case 0x3901u:
            vm->cpu.ip = 0x3901u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x3903u; break;
        case 0x3903u:
            vm->cpu.ip = 0x3903u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x3905u; break;
        case 0x3905u:
            vm->cpu.ip = 0x3905u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x3907u; break;
        case 0x3907u:
            vm->cpu.ip = 0x3907u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x390Bu; break;
        case 0x390Bu:
            vm->cpu.ip = 0x390Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x390Fu; break;
        case 0x390Fu:
            vm->cpu.ip = 0x390Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x3912u; break;
        case 0x3912u:
            vm->cpu.ip = 0x3912u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.dx));
            pc = 0x3915u; break;
        case 0x3915u:
            vm->cpu.ip = 0x3915u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3919u; break;
        case 0x3919u:
            vm->cpu.ip = 0x3919u;
            pc = pr_cc_e(&vm->cpu) ? 0x3926u : 0x391Bu; break;
        case 0x391Bu:
            vm->cpu.ip = 0x391Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x391Fu; break;
        case 0x391Fu:
            vm->cpu.ip = 0x391Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3924u; break;
        case 0x3924u:
            vm->cpu.ip = 0x3924u;
            pc = pr_cc_ne(&vm->cpu) ? 0x393Au : 0x3926u; break;
        case 0x3926u:
            vm->cpu.ip = 0x3926u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3929u; break;
        case 0x3929u:
            vm->cpu.ip = 0x3929u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x392Cu; break;
        case 0x392Cu:
            vm->cpu.ip = 0x392Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x392Fu; break;
        case 0x392Fu:
            vm->cpu.ip = 0x392Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x3932u; break;
        case 0x3932u:
            vm->cpu.ip = 0x3932u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3933u; break;
        case 0x3933u:
            vm->cpu.ip = 0x3933u;
            st = pr_vm_call_near(vm, 0x3936u, 0x1085u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3936u:
            vm->cpu.ip = 0x3936u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x3938u; break;
        case 0x3938u:
            vm->cpu.ip = 0x3938u;
            pc = pr_cc_e(&vm->cpu) ? 0x3956u : 0x393Au; break;
        case 0x393Au:
            vm->cpu.ip = 0x393Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x393Eu; break;
        case 0x393Eu:
            vm->cpu.ip = 0x393Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x3941u; break;
        case 0x3941u:
            vm->cpu.ip = 0x3941u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x3944u; break;
        case 0x3944u:
            vm->cpu.ip = 0x3944u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3947u; break;
        case 0x3947u:
            vm->cpu.ip = 0x3947u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x394Cu; break;
        case 0x394Cu:
            vm->cpu.ip = 0x394Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x3950u; break;
        case 0x3950u:
            vm->cpu.ip = 0x3950u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x3954u; break;
        case 0x3954u:
            vm->cpu.ip = 0x3954u;
            pc = 0x39A1u; break;
        case 0x3956u:
            vm->cpu.ip = 0x3956u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x3959u; break;
        case 0x3959u:
            vm->cpu.ip = 0x3959u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x395Bu; break;
        case 0x395Bu:
            vm->cpu.ip = 0x395Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x395Du; break;
        case 0x395Du:
            vm->cpu.ip = 0x395Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u), (uint8_t)(0x00u));
            pc = 0x3962u; break;
        case 0x3962u:
            vm->cpu.ip = 0x3962u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3965u; break;
        case 0x3965u:
            vm->cpu.ip = 0x3965u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3968u; break;
        case 0x3968u:
            vm->cpu.ip = 0x3968u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x396Au; break;
        case 0x396Au:
            vm->cpu.ip = 0x396Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x396Du; break;
        case 0x396Du:
            vm->cpu.ip = 0x396Du;
            pc = pr_cc_a(&vm->cpu) ? 0x3991u : 0x396Fu; break;
        case 0x396Fu:
            vm->cpu.ip = 0x396Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3972u; break;
        case 0x3972u:
            vm->cpu.ip = 0x3972u;
            pc = 0x3977u; break;
        case 0x3974u:
            vm->cpu.ip = 0x3974u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3977u; break;
        case 0x3977u:
            vm->cpu.ip = 0x3977u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x397Au; break;
        case 0x397Au:
            vm->cpu.ip = 0x397Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x397Cu; break;
        case 0x397Cu:
            vm->cpu.ip = 0x397Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x397Eu; break;
        case 0x397Eu:
            vm->cpu.ip = 0x397Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6DE4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3983u; break;
        case 0x3983u:
            vm->cpu.ip = 0x3983u;
            pc = pr_cc_be(&vm->cpu) ? 0x3989u : 0x3985u; break;
        case 0x3985u:
            vm->cpu.ip = 0x3985u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x3989u; break;
        case 0x3989u:
            vm->cpu.ip = 0x3989u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x398Cu; break;
        case 0x398Cu:
            vm->cpu.ip = 0x398Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x398Fu; break;
        case 0x398Fu:
            vm->cpu.ip = 0x398Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3974u : 0x3991u; break;
        case 0x3991u:
            vm->cpu.ip = 0x3991u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3995u; break;
        case 0x3995u:
            vm->cpu.ip = 0x3995u;
            pc = pr_cc_e(&vm->cpu) ? 0x399Du : 0x3997u; break;
        case 0x3997u:
            vm->cpu.ip = 0x3997u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x399Bu; break;
        case 0x399Bu:
            vm->cpu.ip = 0x399Bu;
            pc = 0x39A1u; break;
        case 0x399Du:
            vm->cpu.ip = 0x399Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x39A1u; break;
        case 0x39A1u:
            vm->cpu.ip = 0x39A1u;
            pc = 0x38B6u; break;
        case 0x39A4u:
            vm->cpu.ip = 0x39A4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x39A8u; break;
        case 0x39A8u:
            vm->cpu.ip = 0x39A8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x39AEu : 0x39AAu; break;
        case 0x39AAu:
            vm->cpu.ip = 0x39AAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x39AEu; break;
        case 0x39AEu:
            vm->cpu.ip = 0x39AEu;
            pc = 0x3873u; break;
        case 0x39B1u:
            vm->cpu.ip = 0x39B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x39B5u; break;
        case 0x39B5u:
            vm->cpu.ip = 0x39B5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x39BAu; break;
        case 0x39BAu:
            vm->cpu.ip = 0x39BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x39BDu; break;
        case 0x39BDu:
            vm->cpu.ip = 0x39BDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x39C0u; break;
        case 0x39C0u:
            vm->cpu.ip = 0x39C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x39C3u; break;
        case 0x39C3u:
            vm->cpu.ip = 0x39C3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x39C5u; break;
        case 0x39C5u:
            vm->cpu.ip = 0x39C5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x39C6u; break;
        case 0x39C6u:
            vm->cpu.ip = 0x39C6u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_37e4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_37e4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
