#include "poolrad/batch16b_vm.h"

/* OVL_005E_08B2: canonical_seg=0x005E entry=0x08B2 reachable_end=0x0C4F (925 code B, 952 bound B) */
pr_vm_status pr_vm_body_ovl_005e_08b2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x08B2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0026u));
            pc = 0x08B8u; break;
        case 0x08B8u:
            vm->cpu.ip = 0x08B8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08BCu; break;
        case 0x08BCu:
            vm->cpu.ip = 0x08BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            vm->cpu.ax = (uint16_t)(0x000Cu);
            pc = 0x08C0u; break;
        case 0x08C0u:
            vm->cpu.ip = 0x08C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08C1u; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08C3u; break;
        case 0x08C3u:
            vm->cpu.ip = 0x08C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08C4u; break;
        case 0x08C4u:
            vm->cpu.ip = 0x08C4u;
            st = pr_vm_call_far(vm, 0x08C9u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C9u:
            vm->cpu.ip = 0x08C9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x08CCu; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08CFu; break;
        case 0x08CFu:
            vm->cpu.ip = 0x08CFu;
            st = pr_vm_call_far(vm, 0x08D4u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08D4u:
            vm->cpu.ip = 0x08D4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E0u; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            st = pr_vm_call_far(vm, 0x08E5u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08E8u; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x08F1u : 0x08EEu; break;
        case 0x08EEu:
            vm->cpu.ip = 0x08EEu;
            pc = 0x0C49u; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x08F4u; break;
        case 0x08F4u:
            vm->cpu.ip = 0x08F4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08F9u; break;
        case 0x08F9u:
            vm->cpu.ip = 0x08F9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x08FCu; break;
        case 0x08FCu:
            vm->cpu.ip = 0x08FCu;
            pc = pr_cc_a(&vm->cpu) ? 0x0923u : 0x08FEu; break;
        case 0x08FEu:
            vm->cpu.ip = 0x08FEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0901u; break;
        case 0x0901u:
            vm->cpu.ip = 0x0901u;
            pc = 0x0906u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x0909u; break;
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x090Du; break;
        case 0x090Du:
            vm->cpu.ip = 0x090Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x0911u; break;
        case 0x0911u:
            vm->cpu.ip = 0x0911u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x0914u; break;
        case 0x0914u:
            vm->cpu.ip = 0x0914u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0918u; break;
        case 0x0918u:
            vm->cpu.ip = 0x0918u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x091Bu; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x091Eu; break;
        case 0x091Eu:
            vm->cpu.ip = 0x091Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0921u; break;
        case 0x0921u:
            vm->cpu.ip = 0x0921u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0903u : 0x0923u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0926u; break;
        case 0x0926u:
            vm->cpu.ip = 0x0926u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0928u; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x092Eu; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0935u; break;
        case 0x0935u:
            vm->cpu.ip = 0x0935u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5F27u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_dl(&vm->cpu)))); }
            pc = 0x093Du; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0944u; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x094Bu; break;
        case 0x094Bu:
            vm->cpu.ip = 0x094Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x094Fu; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0951u; break;
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0953u; break;
        case 0x0953u:
            vm->cpu.ip = 0x0953u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5F28u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_dl(&vm->cpu)))); }
            pc = 0x0957u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x095Du; break;
        case 0x095Du:
            vm->cpu.ip = 0x095Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0960u; break;
        case 0x0960u:
            vm->cpu.ip = 0x0960u;
            st = pr_vm_call_far(vm, 0x0965u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0965u:
            vm->cpu.ip = 0x0965u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x096Bu; break;
        case 0x096Bu:
            vm->cpu.ip = 0x096Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0973u; break;
        case 0x0973u:
            vm->cpu.ip = 0x0973u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0978u; break;
        case 0x0978u:
            vm->cpu.ip = 0x0978u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x097Cu; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x097Eu; break;
        case 0x097Eu:
            vm->cpu.ip = 0x097Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5F27u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_dl(&vm->cpu)))); }
            pc = 0x0982u; break;
        case 0x0982u:
            vm->cpu.ip = 0x0982u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0987u; break;
        case 0x0987u:
            vm->cpu.ip = 0x0987u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0989u; break;
        case 0x0989u:
            vm->cpu.ip = 0x0989u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x098Du; break;
        case 0x098Du:
            vm->cpu.ip = 0x098Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0990u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0992u; break;
        case 0x0992u:
            vm->cpu.ip = 0x0992u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0994u; break;
        case 0x0994u:
            vm->cpu.ip = 0x0994u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0996u; break;
        case 0x0996u:
            vm->cpu.ip = 0x0996u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0998u; break;
        case 0x0998u:
            vm->cpu.ip = 0x0998u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5F28u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_dl(&vm->cpu)))); }
            pc = 0x099Cu; break;
        case 0x099Cu:
            vm->cpu.ip = 0x099Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x099Fu; break;
        case 0x099Fu:
            vm->cpu.ip = 0x099Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09A2u; break;
        case 0x09A2u:
            vm->cpu.ip = 0x09A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09A4u; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            pc = pr_cc_a(&vm->cpu) ? 0x0A08u : 0x09A9u; break;
        case 0x09A9u:
            vm->cpu.ip = 0x09A9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09ACu; break;
        case 0x09ACu:
            vm->cpu.ip = 0x09ACu;
            pc = 0x09B1u; break;
        case 0x09AEu:
            vm->cpu.ip = 0x09AEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x00u));
            pc = 0x09B5u; break;
        case 0x09B5u:
            vm->cpu.ip = 0x09B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x09B8u; break;
        case 0x09B8u:
            vm->cpu.ip = 0x09B8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09BBu; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09BDu; break;
        case 0x09BDu:
            vm->cpu.ip = 0x09BDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu)));
            pc = 0x09C0u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            pc = pr_cc_a(&vm->cpu) ? 0x09EFu : 0x09C2u; break;
        case 0x09C2u:
            vm->cpu.ip = 0x09C2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            pc = 0x09CAu; break;
        case 0x09C7u:
            vm->cpu.ip = 0x09C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x09CAu; break;
        case 0x09CAu:
            vm->cpu.ip = 0x09CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x09CDu; break;
        case 0x09CDu:
            vm->cpu.ip = 0x09CDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09CFu; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09D1u; break;
        case 0x09D1u:
            vm->cpu.ip = 0x09D1u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u))));
            pc = 0x09D4u; break;
        case 0x09D4u:
            vm->cpu.ip = 0x09D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09D9u; break;
        case 0x09D9u:
            vm->cpu.ip = 0x09D9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09DBu; break;
        case 0x09DBu:
            vm->cpu.ip = 0x09DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x09DFu; break;
        case 0x09DFu:
            vm->cpu.ip = 0x09DFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09E7u : 0x09E3u; break;
        case 0x09E3u:
            vm->cpu.ip = 0x09E3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x01u));
            pc = 0x09E7u; break;
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x09EAu; break;
        case 0x09EAu:
            vm->cpu.ip = 0x09EAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu)));
            pc = 0x09EDu; break;
        case 0x09EDu:
            vm->cpu.ip = 0x09EDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x09C7u : 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09F3u; break;
        case 0x09F3u:
            vm->cpu.ip = 0x09F3u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A00u : 0x09F5u; break;
        case 0x09F5u:
            vm->cpu.ip = 0x09F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x09F8u; break;
        case 0x09F8u:
            vm->cpu.ip = 0x09F8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09FAu; break;
        case 0x09FAu:
            vm->cpu.ip = 0x09FAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09FCu; break;
        case 0x09FCu:
            vm->cpu.ip = 0x09FCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x0A00u; break;
        case 0x0A00u:
            vm->cpu.ip = 0x0A00u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x0A03u; break;
        case 0x0A03u:
            vm->cpu.ip = 0x0A03u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0A06u; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09AEu : 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x0A0Bu; break;
        case 0x0A0Bu:
            vm->cpu.ip = 0x0A0Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A0Eu; break;
        case 0x0A0Eu:
            vm->cpu.ip = 0x0A0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A10u; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0A13u; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            pc = pr_cc_be(&vm->cpu) ? 0x0A18u : 0x0A15u; break;
        case 0x0A15u:
            vm->cpu.ip = 0x0A15u;
            pc = 0x0C49u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A1Bu; break;
        case 0x0A1Bu:
            vm->cpu.ip = 0x0A1Bu;
            pc = 0x0A20u; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A25u; break;
        case 0x0A25u:
            vm->cpu.ip = 0x0A25u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A27u; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A2Bu; break;
        case 0x0A2Bu:
            vm->cpu.ip = 0x0A2Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x0A30u : 0x0A2Du; break;
        case 0x0A2Du:
            vm->cpu.ip = 0x0A2Du;
            pc = 0x0C3Eu; break;
        case 0x0A30u:
            vm->cpu.ip = 0x0A30u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A33u; break;
        case 0x0A33u:
            vm->cpu.ip = 0x0A33u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A39u; break;
        case 0x0A39u:
            vm->cpu.ip = 0x0A39u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A3Eu : 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            pc = 0x0C3Eu; break;
        case 0x0A3Eu:
            vm->cpu.ip = 0x0A3Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(0x00u));
            pc = 0x0A42u; break;
        case 0x0A42u:
            vm->cpu.ip = 0x0A42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A49u; break;
        case 0x0A49u:
            vm->cpu.ip = 0x0A49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u))));
            pc = 0x0A4Cu; break;
        case 0x0A4Cu:
            vm->cpu.ip = 0x0A4Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A4Eu; break;
        case 0x0A4Eu:
            vm->cpu.ip = 0x0A4Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A50u; break;
        case 0x0A50u:
            vm->cpu.ip = 0x0A50u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A52u; break;
        case 0x0A52u:
            vm->cpu.ip = 0x0A52u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A54u; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0A58u; break;
        case 0x0A58u:
            vm->cpu.ip = 0x0A58u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x0A5Cu; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A5Fu; break;
        case 0x0A5Fu:
            vm->cpu.ip = 0x0A5Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint16_t)(vm->cpu.dx));
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0A65u; break;
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0A68u; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            st = pr_vm_call_far(vm, 0x0A6Du, 0x00BAu, 0x0B73u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0A6Fu; break;
        case 0x0A6Fu:
            vm->cpu.ip = 0x0A6Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A74u : 0x0A71u; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            pc = 0x0C3Eu; break;
        case 0x0A74u:
            vm->cpu.ip = 0x0A74u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0A77u; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0A7Au; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A80u; break;
        case 0x0A80u:
            vm->cpu.ip = 0x0A80u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A81u; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            st = pr_vm_call_near(vm, 0x0A84u, 0x1085u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A84u:
            vm->cpu.ip = 0x0A84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A8Bu : 0x0A88u; break;
        case 0x0A88u:
            vm->cpu.ip = 0x0A88u;
            pc = 0x0C3Eu; break;
        case 0x0A8Bu:
            vm->cpu.ip = 0x0A8Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0A8Eu; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Bu));
            pc = 0x0A93u; break;
        case 0x0A93u:
            vm->cpu.ip = 0x0A93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0A97u; break;
        case 0x0A97u:
            vm->cpu.ip = 0x0A97u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A98u; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A99u; break;
        case 0x0A99u:
            vm->cpu.ip = 0x0A99u;
            st = pr_vm_call_far(vm, 0x0A9Eu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Eu:
            vm->cpu.ip = 0x0A9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0AA0u; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AA5u : 0x0AA2u; break;
        case 0x0AA2u:
            vm->cpu.ip = 0x0AA2u;
            pc = 0x0C3Eu; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0AA8u; break;
        case 0x0AA8u:
            vm->cpu.ip = 0x0AA8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0AABu; break;
        case 0x0AABu:
            vm->cpu.ip = 0x0AABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Au));
            pc = 0x0AADu; break;
        case 0x0AADu:
            vm->cpu.ip = 0x0AADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AAEu; break;
        case 0x0AAEu:
            vm->cpu.ip = 0x0AAEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AB2u; break;
        case 0x0AB2u:
            vm->cpu.ip = 0x0AB2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AB3u; break;
        case 0x0AB3u:
            vm->cpu.ip = 0x0AB3u;
            st = pr_vm_call_far(vm, 0x0AB8u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0ABAu; break;
        case 0x0ABAu:
            vm->cpu.ip = 0x0ABAu;
            pc = pr_cc_e(&vm->cpu) ? 0x0ABFu : 0x0ABCu; break;
        case 0x0ABCu:
            vm->cpu.ip = 0x0ABCu;
            pc = 0x0C3Eu; break;
        case 0x0ABFu:
            vm->cpu.ip = 0x0ABFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0AC2u; break;
        case 0x0AC2u:
            vm->cpu.ip = 0x0AC2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0AC7u; break;
        case 0x0AC7u:
            vm->cpu.ip = 0x0AC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x0ACBu; break;
        case 0x0ACBu:
            vm->cpu.ip = 0x0ACBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Au));
            pc = 0x0AD0u; break;
        case 0x0AD0u:
            vm->cpu.ip = 0x0AD0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0AD6u; break;
        case 0x0AD6u:
            vm->cpu.ip = 0x0AD6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0ADBu; break;
        case 0x0ADBu:
            vm->cpu.ip = 0x0ADBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x0ADFu; break;
        case 0x0ADFu:
            vm->cpu.ip = 0x0ADFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0AE1u; break;
        case 0x0AE1u:
            vm->cpu.ip = 0x0AE1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0006u));
            pc = 0x0AE4u; break;
        case 0x0AE4u:
            vm->cpu.ip = 0x0AE4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu)));
            pc = 0x0AE7u; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            pc = pr_cc_be(&vm->cpu) ? 0x0AECu : 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            pc = 0x0C3Eu; break;
        case 0x0AECu:
            vm->cpu.ip = 0x0AECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AEFu; break;
        case 0x0AEFu:
            vm->cpu.ip = 0x0AEFu;
            pc = 0x0AF4u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0AF4u; break;
        case 0x0AF4u:
            vm->cpu.ip = 0x0AF4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AFDu : 0x0AFAu; break;
        case 0x0AFAu:
            vm->cpu.ip = 0x0AFAu;
            pc = 0x0C33u; break;
        case 0x0AFDu:
            vm->cpu.ip = 0x0AFDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0B00u; break;
        case 0x0B00u:
            vm->cpu.ip = 0x0B00u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0B05u; break;
        case 0x0B05u:
            vm->cpu.ip = 0x0B05u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B0Au; break;
        case 0x0B0Au:
            vm->cpu.ip = 0x0B0Au;
            pc = pr_cc_g(&vm->cpu) ? 0x0B64u : 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0B0Fu; break;
        case 0x0B0Fu:
            vm->cpu.ip = 0x0B0Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B19u; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B64u : 0x0B1Bu; break;
        case 0x0B1Bu:
            vm->cpu.ip = 0x0B1Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0B1Eu; break;
        case 0x0B1Eu:
            vm->cpu.ip = 0x0B1Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0B21u; break;
        case 0x0B21u:
            vm->cpu.ip = 0x0B21u;
            st = pr_vm_call_far(vm, 0x0B26u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B26u:
            vm->cpu.ip = 0x0B26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0B2Au; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            st = pr_vm_call_far(vm, 0x0B32u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B32u:
            vm->cpu.ip = 0x0B32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B33u; break;
        case 0x0B33u:
            vm->cpu.ip = 0x0B33u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B36u; break;
        case 0x0B36u:
            vm->cpu.ip = 0x0B36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            st = pr_vm_call_far(vm, 0x0B3Eu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B3Fu; break;
        case 0x0B3Fu:
            vm->cpu.ip = 0x0B3Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B42u; break;
        case 0x0B42u:
            vm->cpu.ip = 0x0B42u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B45u; break;
        case 0x0B45u:
            vm->cpu.ip = 0x0B45u;
            st = pr_vm_call_far(vm, 0x0B4Au, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B4Au:
            vm->cpu.ip = 0x0B4Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B4Bu; break;
        case 0x0B4Bu:
            vm->cpu.ip = 0x0B4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x0B4Eu; break;
        case 0x0B4Eu:
            vm->cpu.ip = 0x0B4Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B50u; break;
        case 0x0B50u:
            vm->cpu.ip = 0x0B50u;
            pr_vm_cwd(vm);
            pc = 0x0B51u; break;
        case 0x0B51u:
            vm->cpu.ip = 0x0B51u;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0B56u; break;
        case 0x0B56u:
            vm->cpu.ip = 0x0B56u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0B57u; break;
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            st = pr_vm_call_far(vm, 0x0B5Du, 0x03DBu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B5Du:
            vm->cpu.ip = 0x0B5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B5Fu; break;
        case 0x0B5Fu:
            vm->cpu.ip = 0x0B5Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B64u : 0x0B61u; break;
        case 0x0B61u:
            vm->cpu.ip = 0x0B61u;
            pc = 0x0C33u; break;
        case 0x0B64u:
            vm->cpu.ip = 0x0B64u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x01u));
            pc = 0x0B68u; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0B6Bu; break;
        case 0x0B6Bu:
            vm->cpu.ip = 0x0B6Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00A1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B71u; break;
        case 0x0B71u:
            vm->cpu.ip = 0x0B71u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B77u : 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x02u));
            pc = 0x0B77u; break;
        case 0x0B77u:
            vm->cpu.ip = 0x0B77u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(0x01u));
            pc = 0x0B7Bu; break;
        case 0x0B7Bu:
            vm->cpu.ip = 0x0B7Bu;
            pc = 0x0B80u; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0B80u; break;
        case 0x0B80u:
            vm->cpu.ip = 0x0B80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0B83u; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B85u; break;
        case 0x0B85u:
            vm->cpu.ip = 0x0B85u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B90u; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            pc = pr_cc_be(&vm->cpu) ? 0x0B98u : 0x0B92u; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0B95u; break;
        case 0x0B95u:
            vm->cpu.ip = 0x0B95u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B98u; break;
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0B9Cu; break;
        case 0x0B9Cu:
            vm->cpu.ip = 0x0B9Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B7Du : 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x0BA1u; break;
        case 0x0BA1u:
            vm->cpu.ip = 0x0BA1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0BA6u; break;
        case 0x0BA6u:
            vm->cpu.ip = 0x0BA6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0BA8u; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BC0u : 0x0BB0u; break;
        case 0x0BB0u:
            vm->cpu.ip = 0x0BB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x0BB3u; break;
        case 0x0BB3u:
            vm->cpu.ip = 0x0BB3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BB5u; break;
        case 0x0BB5u:
            vm->cpu.ip = 0x0BB5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0BB8u; break;
        case 0x0BB8u:
            vm->cpu.ip = 0x0BB8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0BBAu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0112u), (uint8_t)(0x01u));
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x0BC3u; break;
        case 0x0BC3u:
            vm->cpu.ip = 0x0BC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0BC6u; break;
        case 0x0BC6u:
            vm->cpu.ip = 0x0BC6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0BCBu; break;
        case 0x0BCBu:
            vm->cpu.ip = 0x0BCBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BCFu; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0BD2u; break;
        case 0x0BD2u:
            vm->cpu.ip = 0x0BD2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0BD7u; break;
        case 0x0BD7u:
            vm->cpu.ip = 0x0BD7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x0BDFu; break;
        case 0x0BDFu:
            vm->cpu.ip = 0x0BDFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0BE2u; break;
        case 0x0BE2u:
            vm->cpu.ip = 0x0BE2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint16_t)(vm->cpu.dx));
            pc = 0x0BE5u; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0BE8u; break;
        case 0x0BE8u:
            vm->cpu.ip = 0x0BE8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0BEBu; break;
        case 0x0BEBu:
            vm->cpu.ip = 0x0BEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0BEEu; break;
        case 0x0BEEu:
            vm->cpu.ip = 0x0BEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0BF1u; break;
        case 0x0BF1u:
            vm->cpu.ip = 0x0BF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0BF3u; break;
        case 0x0BF3u:
            vm->cpu.ip = 0x0BF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BF4u; break;
        case 0x0BF4u:
            vm->cpu.ip = 0x0BF4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0BF8u; break;
        case 0x0BF8u:
            vm->cpu.ip = 0x0BF8u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BFAu; break;
        case 0x0BFAu:
            vm->cpu.ip = 0x0BFAu;
            vm->cpu.di = (uint16_t)(0x6E31u);
            pc = 0x0BFDu; break;
        case 0x0BFDu:
            vm->cpu.ip = 0x0BFDu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0BFEu; break;
        case 0x0BFEu:
            vm->cpu.ip = 0x0BFEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C00u; break;
        case 0x0C00u:
            vm->cpu.ip = 0x0C00u;
            st = pr_vm_call_near(vm, 0x0C03u, 0x1884u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C03u:
            vm->cpu.ip = 0x0C03u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(0x01u));
            pc = 0x0C07u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x0C0Au; break;
        case 0x0C0Au:
            vm->cpu.ip = 0x0C0Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu)));
            pc = 0x0C0Du; break;
        case 0x0C0Du:
            vm->cpu.ip = 0x0C0Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0C10u; break;
        case 0x0C10u:
            vm->cpu.ip = 0x0C10u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0C15u; break;
        case 0x0C15u:
            vm->cpu.ip = 0x0C15u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0C19u; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C20u; break;
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C33u : 0x0C28u; break;
        case 0x0C28u:
            vm->cpu.ip = 0x0C28u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C2Bu; break;
        case 0x0C2Bu:
            vm->cpu.ip = 0x0C2Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C2Eu; break;
        case 0x0C2Eu:
            vm->cpu.ip = 0x0C2Eu;
            st = pr_vm_call_far(vm, 0x0C33u, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x0C36u; break;
        case 0x0C36u:
            vm->cpu.ip = 0x0C36u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu)));
            pc = 0x0C39u; break;
        case 0x0C39u:
            vm->cpu.ip = 0x0C39u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C3Eu : 0x0C3Bu; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            pc = 0x0AF1u; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x0C41u; break;
        case 0x0C41u:
            vm->cpu.ip = 0x0C41u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0C44u; break;
        case 0x0C44u:
            vm->cpu.ip = 0x0C44u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C49u : 0x0C46u; break;
        case 0x0C46u:
            vm->cpu.ip = 0x0C46u;
            pc = 0x0A1Du; break;
        case 0x0C49u:
            vm->cpu.ip = 0x0C49u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0C4Bu; break;
        case 0x0C4Bu:
            vm->cpu.ip = 0x0C4Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0C4Cu; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_08b2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_08b2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
