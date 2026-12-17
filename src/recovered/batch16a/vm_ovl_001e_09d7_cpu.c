#include "poolrad/batch16a_vm.h"

/* OVL_001E_09D7: canonical_seg=0x001E entry=0x09D7 reachable_end=0x0C3F (616 code B, 818 bound B) */
pr_vm_status pr_vm_body_ovl_001e_09d7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x09D7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x09DAu; break;
        case 0x09DAu:
            vm->cpu.ip = 0x09DAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0138u));
            pc = 0x09DEu; break;
        case 0x09DEu:
            vm->cpu.ip = 0x09DEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x09E2u; break;
        case 0x09E2u:
            vm->cpu.ip = 0x09E2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x09E7u; break;
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x09EAu; break;
        case 0x09EAu:
            vm->cpu.ip = 0x09EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x09F5u; break;
        case 0x09F5u:
            vm->cpu.ip = 0x09F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09F6u; break;
        case 0x09F6u:
            vm->cpu.ip = 0x09F6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x09F9u; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09FAu; break;
        case 0x09FAu:
            vm->cpu.ip = 0x09FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            st = pr_vm_call_far(vm, 0x0A00u, 0x03C5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A00u:
            vm->cpu.ip = 0x0A00u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0A03u; break;
        case 0x0A03u:
            vm->cpu.ip = 0x0A03u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0A06u; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x01u));
            pc = 0x0A10u; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0A13u; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0A16u; break;
        case 0x0A16u:
            vm->cpu.ip = 0x0A16u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A56u : 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0A1Bu; break;
        case 0x0A1Bu:
            vm->cpu.ip = 0x0A1Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0A22u; break;
        case 0x0A22u:
            vm->cpu.ip = 0x0A22u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A24u; break;
        case 0x0A24u:
            vm->cpu.ip = 0x0A24u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x00F1u));
            pc = 0x0A28u; break;
        case 0x0A28u:
            vm->cpu.ip = 0x0A28u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0A29u; break;
        case 0x0A29u:
            vm->cpu.ip = 0x0A29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A2Au; break;
        case 0x0A2Au:
            vm->cpu.ip = 0x0A2Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0A2Du; break;
        case 0x0A2Du:
            vm->cpu.ip = 0x0A2Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0A2Eu; break;
        case 0x0A2Eu:
            vm->cpu.ip = 0x0A2Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A2Fu; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A33u; break;
        case 0x0A33u:
            vm->cpu.ip = 0x0A33u;
            st = pr_vm_call_far(vm, 0x0A38u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A38u:
            vm->cpu.ip = 0x0A38u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x00u));
            pc = 0x0A40u; break;
        case 0x0A40u:
            vm->cpu.ip = 0x0A40u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0A43u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0A4Eu; break;
        case 0x0A4Eu:
            vm->cpu.ip = 0x0A4Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0A51u; break;
        case 0x0A51u:
            vm->cpu.ip = 0x0A51u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A54u; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            pc = 0x0A10u; break;
        case 0x0A56u:
            vm->cpu.ip = 0x0A56u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A59u; break;
        case 0x0A59u:
            vm->cpu.ip = 0x0A59u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0A5Cu; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0A5Fu; break;
        case 0x0A5Fu:
            vm->cpu.ip = 0x0A5Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0A64u; break;
        case 0x0A64u:
            vm->cpu.ip = 0x0A64u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A65u; break;
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x0A67u; break;
        case 0x0A67u:
            vm->cpu.ip = 0x0A67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A68u; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x0A6Au; break;
        case 0x0A6Au:
            vm->cpu.ip = 0x0A6Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x0A6Du; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            st = pr_vm_call_far(vm, 0x0A73u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A73u:
            vm->cpu.ip = 0x0A73u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x01u));
            pc = 0x0A77u; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A79u; break;
        case 0x0A79u:
            vm->cpu.ip = 0x0A79u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A7Au; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A7Cu; break;
        case 0x0A7Cu:
            vm->cpu.ip = 0x0A7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0A7Fu; break;
        case 0x0A7Fu:
            vm->cpu.ip = 0x0A7Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A80u; break;
        case 0x0A80u:
            vm->cpu.ip = 0x0A80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0A82u; break;
        case 0x0A82u:
            vm->cpu.ip = 0x0A82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A83u; break;
        case 0x0A83u:
            vm->cpu.ip = 0x0A83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0A85u; break;
        case 0x0A85u:
            vm->cpu.ip = 0x0A85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0A88u; break;
        case 0x0A88u:
            vm->cpu.ip = 0x0A88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A89u; break;
        case 0x0A89u:
            vm->cpu.ip = 0x0A89u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x0A8Cu; break;
        case 0x0A8Cu:
            vm->cpu.ip = 0x0A8Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A8Du; break;
        case 0x0A8Du:
            vm->cpu.ip = 0x0A8Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A8Eu; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            vm->cpu.di = (uint16_t)(0x09B5u);
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A93u; break;
        case 0x0A93u:
            vm->cpu.ip = 0x0A93u;
            st = pr_vm_call_far(vm, 0x0A98u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            st = pr_vm_call_far(vm, 0x0A9Du, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Du:
            vm->cpu.ip = 0x0A9Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A9Fu; break;
        case 0x0A9Fu:
            vm->cpu.ip = 0x0A9Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA0u; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0AA2u; break;
        case 0x0AA2u:
            vm->cpu.ip = 0x0AA2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0AA5u; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA6u; break;
        case 0x0AA6u:
            vm->cpu.ip = 0x0AA6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0AA8u; break;
        case 0x0AA8u:
            vm->cpu.ip = 0x0AA8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA9u; break;
        case 0x0AA9u:
            vm->cpu.ip = 0x0AA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0AABu; break;
        case 0x0AABu:
            vm->cpu.ip = 0x0AABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AACu; break;
        case 0x0AACu:
            vm->cpu.ip = 0x0AACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0AAEu; break;
        case 0x0AAEu:
            vm->cpu.ip = 0x0AAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AAFu; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x0AB2u; break;
        case 0x0AB2u:
            vm->cpu.ip = 0x0AB2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AB3u; break;
        case 0x0AB3u:
            vm->cpu.ip = 0x0AB3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AB4u; break;
        case 0x0AB4u:
            vm->cpu.ip = 0x0AB4u;
            vm->cpu.di = (uint16_t)(0x09B5u);
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AB9u; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            st = pr_vm_call_far(vm, 0x0ABEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ABEu:
            vm->cpu.ip = 0x0ABEu;
            st = pr_vm_call_far(vm, 0x0AC3u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AC3u:
            vm->cpu.ip = 0x0AC3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC9u));
            pc = 0x0AC7u; break;
        case 0x0AC7u:
            vm->cpu.ip = 0x0AC7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AC8u; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AC9u; break;
        case 0x0AC9u:
            vm->cpu.ip = 0x0AC9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0ACEu; break;
        case 0x0ACEu:
            vm->cpu.ip = 0x0ACEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0ACFu; break;
        case 0x0ACFu:
            vm->cpu.ip = 0x0ACFu;
            st = pr_vm_call_far(vm, 0x0AD4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AD4u:
            vm->cpu.ip = 0x0AD4u;
            vm->cpu.di = (uint16_t)(0x09B6u);
            pc = 0x0AD7u; break;
        case 0x0AD7u:
            vm->cpu.ip = 0x0AD7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AD8u; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AD9u; break;
        case 0x0AD9u:
            vm->cpu.ip = 0x0AD9u;
            st = pr_vm_call_far(vm, 0x0ADEu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCAu));
            pc = 0x0AE1u; break;
        case 0x0AE1u:
            vm->cpu.ip = 0x0AE1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AE2u; break;
        case 0x0AE2u:
            vm->cpu.ip = 0x0AE2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AE3u; break;
        case 0x0AE3u:
            vm->cpu.ip = 0x0AE3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0AE6u; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AE7u; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            st = pr_vm_call_far(vm, 0x0AECu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AECu:
            vm->cpu.ip = 0x0AECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AEFu; break;
        case 0x0AEFu:
            vm->cpu.ip = 0x0AEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AF2u; break;
        case 0x0AF2u:
            vm->cpu.ip = 0x0AF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0AF4u; break;
        case 0x0AF4u:
            vm->cpu.ip = 0x0AF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AF5u; break;
        case 0x0AF5u:
            vm->cpu.ip = 0x0AF5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCAu));
            pc = 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AF9u; break;
        case 0x0AF9u:
            vm->cpu.ip = 0x0AF9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AFAu; break;
        case 0x0AFAu:
            vm->cpu.ip = 0x0AFAu;
            st = pr_vm_call_far(vm, 0x0AFFu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AFFu:
            vm->cpu.ip = 0x0AFFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B02u; break;
        case 0x0B02u:
            vm->cpu.ip = 0x0B02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0B04u; break;
        case 0x0B04u:
            vm->cpu.ip = 0x0B04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B05u; break;
        case 0x0B05u:
            vm->cpu.ip = 0x0B05u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0B07u; break;
        case 0x0B07u:
            vm->cpu.ip = 0x0B07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B08u; break;
        case 0x0B08u:
            vm->cpu.ip = 0x0B08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0B0Au; break;
        case 0x0B0Au:
            vm->cpu.ip = 0x0B0Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B0Bu; break;
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B0Du; break;
        case 0x0B0Du:
            vm->cpu.ip = 0x0B0Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0B10u; break;
        case 0x0B10u:
            vm->cpu.ip = 0x0B10u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B11u; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B15u; break;
        case 0x0B15u:
            vm->cpu.ip = 0x0B15u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B16u; break;
        case 0x0B16u:
            vm->cpu.ip = 0x0B16u;
            vm->cpu.di = (uint16_t)(0x09B5u);
            pc = 0x0B19u; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B1Au; break;
        case 0x0B1Au:
            vm->cpu.ip = 0x0B1Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B1Bu; break;
        case 0x0B1Bu:
            vm->cpu.ip = 0x0B1Bu;
            st = pr_vm_call_far(vm, 0x0B20u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B20u:
            vm->cpu.ip = 0x0B20u;
            st = pr_vm_call_far(vm, 0x0B25u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B25u:
            vm->cpu.ip = 0x0B25u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x0B28u; break;
        case 0x0B28u:
            vm->cpu.ip = 0x0B28u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B29u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B2Au; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            vm->cpu.di = (uint16_t)(0x09B5u);
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B2Eu; break;
        case 0x0B2Eu:
            vm->cpu.ip = 0x0B2Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B2Fu; break;
        case 0x0B2Fu:
            vm->cpu.ip = 0x0B2Fu;
            st = pr_vm_call_far(vm, 0x0B34u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B34u:
            vm->cpu.ip = 0x0B34u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBEu));
            pc = 0x0B37u; break;
        case 0x0B37u:
            vm->cpu.ip = 0x0B37u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            vm->cpu.di = (uint16_t)(0x09CDu);
            pc = 0x0B3Cu; break;
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B3Du; break;
        case 0x0B3Du:
            vm->cpu.ip = 0x0B3Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B3Eu; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            st = pr_vm_call_far(vm, 0x0B43u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B43u:
            vm->cpu.ip = 0x0B43u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0B45u; break;
        case 0x0B45u:
            vm->cpu.ip = 0x0B45u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B46u; break;
        case 0x0B46u:
            vm->cpu.ip = 0x0B46u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0B48u; break;
        case 0x0B48u:
            vm->cpu.ip = 0x0B48u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B49u; break;
        case 0x0B49u:
            vm->cpu.ip = 0x0B49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0B4Bu; break;
        case 0x0B4Bu:
            vm->cpu.ip = 0x0B4Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B4Cu; break;
        case 0x0B4Cu:
            vm->cpu.ip = 0x0B4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0B4Eu; break;
        case 0x0B4Eu:
            vm->cpu.ip = 0x0B4Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B4Fu; break;
        case 0x0B4Fu:
            vm->cpu.ip = 0x0B4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0B51u; break;
        case 0x0B51u:
            vm->cpu.ip = 0x0B51u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B52u; break;
        case 0x0B52u:
            vm->cpu.ip = 0x0B52u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B55u; break;
        case 0x0B55u:
            vm->cpu.ip = 0x0B55u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0B57u; break;
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0B5Bu; break;
        case 0x0B5Bu:
            vm->cpu.ip = 0x0B5Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0B5Eu; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B60u; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B61u; break;
        case 0x0B61u:
            vm->cpu.ip = 0x0B61u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0B64u; break;
        case 0x0B64u:
            vm->cpu.ip = 0x0B64u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B65u; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B66u; break;
        case 0x0B66u:
            vm->cpu.ip = 0x0B66u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0B69u; break;
        case 0x0B69u:
            vm->cpu.ip = 0x0B69u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B6Au; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B6Bu; break;
        case 0x0B6Bu:
            vm->cpu.ip = 0x0B6Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B6Fu; break;
        case 0x0B6Fu:
            vm->cpu.ip = 0x0B6Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B70u; break;
        case 0x0B70u:
            vm->cpu.ip = 0x0B70u;
            st = pr_vm_call_far(vm, 0x0B75u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B75u:
            vm->cpu.ip = 0x0B75u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B78u; break;
        case 0x0B78u:
            vm->cpu.ip = 0x0B78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u))));
            pc = 0x0B7Bu; break;
        case 0x0B7Bu:
            vm->cpu.ip = 0x0B7Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0B83u : 0x0B7Fu; break;
        case 0x0B7Fu:
            vm->cpu.ip = 0x0B7Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x0B81u; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BFDu : 0x0B83u; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0B86u; break;
        case 0x0B86u:
            vm->cpu.ip = 0x0B86u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0000u);
            pc = 0x0B89u; break;
        case 0x0B89u:
            vm->cpu.ip = 0x0B89u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B91u : 0x0B8Bu; break;
        case 0x0B8Bu:
            vm->cpu.ip = 0x0B8Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            st = pr_vm_call_near(vm, 0x0B8Fu, 0x0249u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B8Fu:
            vm->cpu.ip = 0x0B8Fu;
            pc = 0x0BFBu; break;
        case 0x0B91u:
            vm->cpu.ip = 0x0B91u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0001u);
            pc = 0x0B94u; break;
        case 0x0B94u:
            vm->cpu.ip = 0x0B94u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B9Cu : 0x0B96u; break;
        case 0x0B96u:
            vm->cpu.ip = 0x0B96u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B97u; break;
        case 0x0B97u:
            vm->cpu.ip = 0x0B97u;
            st = pr_vm_call_near(vm, 0x0B9Au, 0x02EDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B9Au:
            vm->cpu.ip = 0x0B9Au;
            pc = 0x0BFBu; break;
        case 0x0B9Cu:
            vm->cpu.ip = 0x0B9Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0002u);
            pc = 0x0B9Fu; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BAAu : 0x0BA1u; break;
        case 0x0BA1u:
            vm->cpu.ip = 0x0BA1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BA5u; break;
        case 0x0BA5u:
            vm->cpu.ip = 0x0BA5u;
            st = pr_vm_call_near(vm, 0x0BA8u, 0x0401u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            pc = 0x0BFBu; break;
        case 0x0BAAu:
            vm->cpu.ip = 0x0BAAu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0003u);
            pc = 0x0BADu; break;
        case 0x0BADu:
            vm->cpu.ip = 0x0BADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BB8u : 0x0BAFu; break;
        case 0x0BAFu:
            vm->cpu.ip = 0x0BAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0BB1u; break;
        case 0x0BB1u:
            vm->cpu.ip = 0x0BB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BB2u; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BB3u; break;
        case 0x0BB3u:
            vm->cpu.ip = 0x0BB3u;
            st = pr_vm_call_near(vm, 0x0BB6u, 0x0401u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pc = 0x0BFBu; break;
        case 0x0BB8u:
            vm->cpu.ip = 0x0BB8u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0004u);
            pc = 0x0BBBu; break;
        case 0x0BBBu:
            vm->cpu.ip = 0x0BBBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BC6u : 0x0BBDu; break;
        case 0x0BBDu:
            vm->cpu.ip = 0x0BBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0BBFu; break;
        case 0x0BBFu:
            vm->cpu.ip = 0x0BBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BC1u; break;
        case 0x0BC1u:
            vm->cpu.ip = 0x0BC1u;
            st = pr_vm_call_near(vm, 0x0BC4u, 0x0401u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BC4u:
            vm->cpu.ip = 0x0BC4u;
            pc = 0x0BFBu; break;
        case 0x0BC6u:
            vm->cpu.ip = 0x0BC6u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0005u);
            pc = 0x0BC9u; break;
        case 0x0BC9u:
            vm->cpu.ip = 0x0BC9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BD1u : 0x0BCBu; break;
        case 0x0BCBu:
            vm->cpu.ip = 0x0BCBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BCCu; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            st = pr_vm_call_near(vm, 0x0BCFu, 0x0751u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            pc = 0x0BFBu; break;
        case 0x0BD1u:
            vm->cpu.ip = 0x0BD1u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0006u);
            pc = 0x0BD4u; break;
        case 0x0BD4u:
            vm->cpu.ip = 0x0BD4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BDCu : 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BD7u; break;
        case 0x0BD7u:
            vm->cpu.ip = 0x0BD7u;
            st = pr_vm_call_near(vm, 0x0BDAu, 0x0510u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BDAu:
            vm->cpu.ip = 0x0BDAu;
            pc = 0x0BFBu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0007u);
            pc = 0x0BDFu; break;
        case 0x0BDFu:
            vm->cpu.ip = 0x0BDFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BE7u : 0x0BE1u; break;
        case 0x0BE1u:
            vm->cpu.ip = 0x0BE1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BE2u; break;
        case 0x0BE2u:
            vm->cpu.ip = 0x0BE2u;
            st = pr_vm_call_near(vm, 0x0BE5u, 0x083Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            pc = 0x0BFBu; break;
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0008u);
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BF2u : 0x0BECu; break;
        case 0x0BECu:
            vm->cpu.ip = 0x0BECu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BEDu; break;
        case 0x0BEDu:
            vm->cpu.ip = 0x0BEDu;
            st = pr_vm_call_near(vm, 0x0BF0u, 0x0928u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            pc = 0x0BFBu; break;
        case 0x0BF2u:
            vm->cpu.ip = 0x0BF2u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0009u);
            pc = 0x0BF5u; break;
        case 0x0BF5u:
            vm->cpu.ip = 0x0BF5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BFBu : 0x0BF7u; break;
        case 0x0BF7u:
            vm->cpu.ip = 0x0BF7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x01u));
            pc = 0x0BFBu; break;
        case 0x0BFBu:
            vm->cpu.ip = 0x0BFBu;
            pc = 0x0C05u; break;
        case 0x0BFDu:
            vm->cpu.ip = 0x0BFDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C05u : 0x0C01u; break;
        case 0x0C01u:
            vm->cpu.ip = 0x0C01u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x01u));
            pc = 0x0C05u; break;
        case 0x0C05u:
            vm->cpu.ip = 0x0C05u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C09u; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C0Eu : 0x0C0Bu; break;
        case 0x0C0Bu:
            vm->cpu.ip = 0x0C0Bu;
            pc = 0x0AC3u; break;
        case 0x0C0Eu:
            vm->cpu.ip = 0x0C0Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0C11u; break;
        case 0x0C11u:
            vm->cpu.ip = 0x0C11u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C12u; break;
        case 0x0C12u:
            vm->cpu.ip = 0x0C12u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C13u; break;
        case 0x0C13u:
            vm->cpu.ip = 0x0C13u;
            st = pr_vm_call_far(vm, 0x0C18u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C18u:
            vm->cpu.ip = 0x0C18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C1Au; break;
        case 0x0C1Au:
            vm->cpu.ip = 0x0C1Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C1Eu; break;
        case 0x0C1Eu:
            vm->cpu.ip = 0x0C1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x0C20u; break;
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C21u; break;
        case 0x0C21u:
            vm->cpu.ip = 0x0C21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x0C23u; break;
        case 0x0C23u:
            vm->cpu.ip = 0x0C23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            st = pr_vm_call_far(vm, 0x0C29u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            st = pr_vm_call_far(vm, 0x0C2Eu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C2Eu:
            vm->cpu.ip = 0x0C2Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0C32u; break;
        case 0x0C32u:
            vm->cpu.ip = 0x0C32u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0C36u; break;
        case 0x0C36u:
            vm->cpu.ip = 0x0C36u;
            st = pr_vm_call_far(vm, 0x0C3Bu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0C3Du; break;
        case 0x0C3Du:
            vm->cpu.ip = 0x0C3Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_09d7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_09d7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
