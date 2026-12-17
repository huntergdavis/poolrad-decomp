#include "poolrad/batch16b_vm.h"

/* OVL_005E_2DFA: canonical_seg=0x005E entry=0x2DFA reachable_end=0x32E6 (1260 code B, 1260 bound B) */
pr_vm_status pr_vm_body_ovl_005e_2dfa(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2DFAu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2DFAu:
            vm->cpu.ip = 0x2DFAu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2DFBu; break;
        case 0x2DFBu:
            vm->cpu.ip = 0x2DFBu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2DFDu; break;
        case 0x2DFDu:
            vm->cpu.ip = 0x2DFDu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x023Au));
            pc = 0x2E01u; break;
        case 0x2E01u:
            vm->cpu.ip = 0x2E01u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2E04u; break;
        case 0x2E04u:
            vm->cpu.ip = 0x2E04u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2E05u; break;
        case 0x2E05u:
            vm->cpu.ip = 0x2E05u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E06u; break;
        case 0x2E06u:
            vm->cpu.ip = 0x2E06u;
            vm->cpu.ax = (uint16_t)(0x0007u);
            pc = 0x2E09u; break;
        case 0x2E09u:
            vm->cpu.ip = 0x2E09u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E0Au; break;
        case 0x2E0Au:
            vm->cpu.ip = 0x2E0Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2E0Cu; break;
        case 0x2E0Cu:
            vm->cpu.ip = 0x2E0Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E0Du; break;
        case 0x2E0Du:
            vm->cpu.ip = 0x2E0Du;
            st = pr_vm_call_far(vm, 0x2E12u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E12u:
            vm->cpu.ip = 0x2E12u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2E15u; break;
        case 0x2E15u:
            vm->cpu.ip = 0x2E15u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2E18u; break;
        case 0x2E18u:
            vm->cpu.ip = 0x2E18u;
            st = pr_vm_call_far(vm, 0x2E1Du, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E1Du:
            vm->cpu.ip = 0x2E1Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2E20u; break;
        case 0x2E20u:
            vm->cpu.ip = 0x2E20u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2E23u; break;
        case 0x2E23u:
            vm->cpu.ip = 0x2E23u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2E26u; break;
        case 0x2E26u:
            vm->cpu.ip = 0x2E26u;
            st = pr_vm_call_far(vm, 0x2E2Bu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E2Bu:
            vm->cpu.ip = 0x2E2Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2E2Eu; break;
        case 0x2E2Eu:
            vm->cpu.ip = 0x2E2Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(0x20u));
            pc = 0x2E32u; break;
        case 0x2E32u:
            vm->cpu.ip = 0x2E32u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x08u));
            pc = 0x2E36u; break;
        case 0x2E36u:
            vm->cpu.ip = 0x2E36u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2E39u; break;
        case 0x2E39u:
            vm->cpu.ip = 0x2E39u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x2E3Du; break;
        case 0x2E3Du:
            vm->cpu.ip = 0x2E3Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x2E41u; break;
        case 0x2E41u:
            vm->cpu.ip = 0x2E41u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x01u));
            pc = 0x2E46u; break;
        case 0x2E46u:
            vm->cpu.ip = 0x2E46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x2E4Au; break;
        case 0x2E4Au:
            vm->cpu.ip = 0x2E4Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(0x01u));
            pc = 0x2E4Fu; break;
        case 0x2E4Fu:
            vm->cpu.ip = 0x2E4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x2E52u; break;
        case 0x2E52u:
            vm->cpu.ip = 0x2E52u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E53u; break;
        case 0x2E53u:
            vm->cpu.ip = 0x2E53u;
            vm->cpu.di = (uint16_t)(0x2DA7u);
            pc = 0x2E56u; break;
        case 0x2E56u:
            vm->cpu.ip = 0x2E56u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2E57u; break;
        case 0x2E57u:
            vm->cpu.ip = 0x2E57u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2E58u; break;
        case 0x2E58u:
            vm->cpu.ip = 0x2E58u;
            st = pr_vm_call_far(vm, 0x2E5Du, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E5Du:
            vm->cpu.ip = 0x2E5Du;
            pc = pr_cc_e(&vm->cpu) ? 0x2E62u : 0x2E5Fu; break;
        case 0x2E5Fu:
            vm->cpu.ip = 0x2E5Fu;
            pc = 0x32E0u; break;
        case 0x2E62u:
            vm->cpu.ip = 0x2E62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x2E65u; break;
        case 0x2E65u:
            vm->cpu.ip = 0x2E65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E66u; break;
        case 0x2E66u:
            vm->cpu.ip = 0x2E66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x2E69u; break;
        case 0x2E69u:
            vm->cpu.ip = 0x2E69u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E6Au; break;
        case 0x2E6Au:
            vm->cpu.ip = 0x2E6Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x2E6Cu; break;
        case 0x2E6Cu:
            vm->cpu.ip = 0x2E6Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E6Du; break;
        case 0x2E6Du:
            vm->cpu.ip = 0x2E6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u))));
            pc = 0x2E70u; break;
        case 0x2E70u:
            vm->cpu.ip = 0x2E70u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2E71u; break;
        case 0x2E71u:
            vm->cpu.ip = 0x2E71u;
            st = pr_vm_call_far(vm, 0x2E76u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2E76u:
            vm->cpu.ip = 0x2E76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u))));
            pc = 0x2E79u; break;
        case 0x2E79u:
            vm->cpu.ip = 0x2E79u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2E7Bu; break;
        case 0x2E7Bu:
            vm->cpu.ip = 0x2E7Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2E7Du; break;
        case 0x2E7Du:
            vm->cpu.ip = 0x2E7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x2E81u; break;
        case 0x2E81u:
            vm->cpu.ip = 0x2E81u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCDu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2E84u; break;
        case 0x2E84u:
            vm->cpu.ip = 0x2E84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u))));
            pc = 0x2E87u; break;
        case 0x2E87u:
            vm->cpu.ip = 0x2E87u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2E89u; break;
        case 0x2E89u:
            vm->cpu.ip = 0x2E89u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2E8Bu; break;
        case 0x2E8Bu:
            vm->cpu.ip = 0x2E8Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x2E8Fu; break;
        case 0x2E8Fu:
            vm->cpu.ip = 0x2E8Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCCu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x2E92u; break;
        case 0x2E92u:
            vm->cpu.ip = 0x2E92u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2E96u; break;
        case 0x2E96u:
            vm->cpu.ip = 0x2E96u;
            pc = pr_cc_ge(&vm->cpu) ? 0x2E9Cu : 0x2E98u; break;
        case 0x2E98u:
            vm->cpu.ip = 0x2E98u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu), (uint8_t)(0x00u));
            pc = 0x2E9Cu; break;
        case 0x2E9Cu:
            vm->cpu.ip = 0x2E9Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2EA0u; break;
        case 0x2EA0u:
            vm->cpu.ip = 0x2EA0u;
            pc = pr_cc_ge(&vm->cpu) ? 0x2EA6u : 0x2EA2u; break;
        case 0x2EA2u:
            vm->cpu.ip = 0x2EA2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint8_t)(0x00u));
            pc = 0x2EA6u; break;
        case 0x2EA6u:
            vm->cpu.ip = 0x2EA6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x31u); }
            pc = 0x2EAAu; break;
        case 0x2EAAu:
            vm->cpu.ip = 0x2EAAu;
            pc = pr_cc_le(&vm->cpu) ? 0x2EB0u : 0x2EACu; break;
        case 0x2EACu:
            vm->cpu.ip = 0x2EACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu), (uint8_t)(0x31u));
            pc = 0x2EB0u; break;
        case 0x2EB0u:
            vm->cpu.ip = 0x2EB0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x18u); }
            pc = 0x2EB4u; break;
        case 0x2EB4u:
            vm->cpu.ip = 0x2EB4u;
            pc = pr_cc_le(&vm->cpu) ? 0x2EBAu : 0x2EB6u; break;
        case 0x2EB6u:
            vm->cpu.ip = 0x2EB6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint8_t)(0x18u));
            pc = 0x2EBAu; break;
        case 0x2EBAu:
            vm->cpu.ip = 0x2EBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x2EBDu; break;
        case 0x2EBDu:
            vm->cpu.ip = 0x2EBDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EBEu; break;
        case 0x2EBEu:
            vm->cpu.ip = 0x2EBEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x2EC1u; break;
        case 0x2EC1u:
            vm->cpu.ip = 0x2EC1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EC2u; break;
        case 0x2EC2u:
            vm->cpu.ip = 0x2EC2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCBu));
            pc = 0x2EC5u; break;
        case 0x2EC5u:
            vm->cpu.ip = 0x2EC5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2EC6u; break;
        case 0x2EC6u:
            vm->cpu.ip = 0x2EC6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2EC7u; break;
        case 0x2EC7u:
            vm->cpu.ip = 0x2EC7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCAu));
            pc = 0x2ECAu; break;
        case 0x2ECAu:
            vm->cpu.ip = 0x2ECAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2ECBu; break;
        case 0x2ECBu:
            vm->cpu.ip = 0x2ECBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2ECCu; break;
        case 0x2ECCu:
            vm->cpu.ip = 0x2ECCu;
            st = pr_vm_call_far(vm, 0x2ED1u, 0x03E0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ED1u:
            vm->cpu.ip = 0x2ED1u;
            st = pr_vm_call_far(vm, 0x2ED6u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ED6u:
            vm->cpu.ip = 0x2ED6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x00u));
            pc = 0x2EDAu; break;
        case 0x2EDAu:
            vm->cpu.ip = 0x2EDAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u), (uint16_t)(0x00FFu));
            pc = 0x2EDFu; break;
        case 0x2EDFu:
            vm->cpu.ip = 0x2EDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x2EE2u; break;
        case 0x2EE2u:
            vm->cpu.ip = 0x2EE2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2EE5u; break;
        case 0x2EE5u:
            vm->cpu.ip = 0x2EE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x2EE8u; break;
        case 0x2EE8u:
            vm->cpu.ip = 0x2EE8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2EEBu; break;
        case 0x2EEBu:
            vm->cpu.ip = 0x2EEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x2EEEu; break;
        case 0x2EEEu:
            vm->cpu.ip = 0x2EEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x2EF1u; break;
        case 0x2EF1u:
            vm->cpu.ip = 0x2EF1u;
            st = pr_vm_call_far(vm, 0x2EF6u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2EF6u:
            vm->cpu.ip = 0x2EF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EF7u; break;
        case 0x2EF7u:
            vm->cpu.ip = 0x2EF7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x2EFAu; break;
        case 0x2EFAu:
            vm->cpu.ip = 0x2EFAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x2EFDu; break;
        case 0x2EFDu:
            vm->cpu.ip = 0x2EFDu;
            st = pr_vm_call_far(vm, 0x2F02u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F02u:
            vm->cpu.ip = 0x2F02u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F03u; break;
        case 0x2F03u:
            vm->cpu.ip = 0x2F03u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCFu));
            pc = 0x2F06u; break;
        case 0x2F06u:
            vm->cpu.ip = 0x2F06u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F07u; break;
        case 0x2F07u:
            vm->cpu.ip = 0x2F07u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F08u; break;
        case 0x2F08u:
            vm->cpu.ip = 0x2F08u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x2F0Bu; break;
        case 0x2F0Bu:
            vm->cpu.ip = 0x2F0Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F0Cu; break;
        case 0x2F0Cu:
            vm->cpu.ip = 0x2F0Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F0Du; break;
        case 0x2F0Du:
            vm->cpu.ip = 0x2F0Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x2F10u; break;
        case 0x2F10u:
            vm->cpu.ip = 0x2F10u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F11u; break;
        case 0x2F11u:
            vm->cpu.ip = 0x2F11u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F12u; break;
        case 0x2F12u:
            vm->cpu.ip = 0x2F12u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x2F16u; break;
        case 0x2F16u:
            vm->cpu.ip = 0x2F16u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x2F1Au; break;
        case 0x2F1Au:
            vm->cpu.ip = 0x2F1Au;
            st = pr_vm_call_far(vm, 0x2F1Fu, 0x03DBu, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F1Fu:
            vm->cpu.ip = 0x2F1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2F21u; break;
        case 0x2F21u:
            vm->cpu.ip = 0x2F21u;
            pc = pr_cc_e(&vm->cpu) ? 0x2F6Du : 0x2F23u; break;
        case 0x2F23u:
            vm->cpu.ip = 0x2F23u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x01u));
            pc = 0x2F27u; break;
        case 0x2F27u:
            vm->cpu.ip = 0x2F27u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2F2Bu; break;
        case 0x2F2Bu:
            vm->cpu.ip = 0x2F2Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x2F6Bu : 0x2F2Du; break;
        case 0x2F2Du:
            vm->cpu.ip = 0x2F2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2F2Fu; break;
        case 0x2F2Fu:
            vm->cpu.ip = 0x2F2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F30u; break;
        case 0x2F30u:
            vm->cpu.ip = 0x2F30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x2F32u; break;
        case 0x2F32u:
            vm->cpu.ip = 0x2F32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F33u; break;
        case 0x2F33u:
            vm->cpu.ip = 0x2F33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2F35u; break;
        case 0x2F35u:
            vm->cpu.ip = 0x2F35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F36u; break;
        case 0x2F36u:
            vm->cpu.ip = 0x2F36u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDC7u));
            pc = 0x2F3Au; break;
        case 0x2F3Au:
            vm->cpu.ip = 0x2F3Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F3Bu; break;
        case 0x2F3Bu:
            vm->cpu.ip = 0x2F3Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F3Cu; break;
        case 0x2F3Cu:
            vm->cpu.ip = 0x2F3Cu;
            vm->cpu.di = (uint16_t)(0x2DC7u);
            pc = 0x2F3Fu; break;
        case 0x2F3Fu:
            vm->cpu.ip = 0x2F3Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F40u; break;
        case 0x2F40u:
            vm->cpu.ip = 0x2F40u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F41u; break;
        case 0x2F41u:
            vm->cpu.ip = 0x2F41u;
            st = pr_vm_call_far(vm, 0x2F46u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F46u:
            vm->cpu.ip = 0x2F46u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC7u));
            pc = 0x2F4Au; break;
        case 0x2F4Au:
            vm->cpu.ip = 0x2F4Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F4Bu; break;
        case 0x2F4Bu:
            vm->cpu.ip = 0x2F4Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F4Cu; break;
        case 0x2F4Cu:
            vm->cpu.ip = 0x2F4Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u)));
            pc = 0x2F4Fu; break;
        case 0x2F4Fu:
            vm->cpu.ip = 0x2F4Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2F51u; break;
        case 0x2F51u:
            vm->cpu.ip = 0x2F51u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F52u; break;
        case 0x2F52u:
            vm->cpu.ip = 0x2F52u;
            st = pr_vm_call_far(vm, 0x2F57u, 0x00BAu, 0x1073u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F57u:
            vm->cpu.ip = 0x2F57u;
            st = pr_vm_call_far(vm, 0x2F5Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F5Cu:
            vm->cpu.ip = 0x2F5Cu;
            vm->cpu.di = (uint16_t)(0x2DD0u);
            pc = 0x2F5Fu; break;
        case 0x2F5Fu:
            vm->cpu.ip = 0x2F5Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F60u; break;
        case 0x2F60u:
            vm->cpu.ip = 0x2F60u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F61u; break;
        case 0x2F61u:
            vm->cpu.ip = 0x2F61u;
            st = pr_vm_call_far(vm, 0x2F66u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F66u:
            vm->cpu.ip = 0x2F66u;
            st = pr_vm_call_far(vm, 0x2F6Bu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F6Bu:
            vm->cpu.ip = 0x2F6Bu;
            pc = 0x2F84u; break;
        case 0x2F6Du:
            vm->cpu.ip = 0x2F6Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2F71u; break;
        case 0x2F71u:
            vm->cpu.ip = 0x2F71u;
            pc = pr_cc_e(&vm->cpu) ? 0x2F84u : 0x2F73u; break;
        case 0x2F73u:
            vm->cpu.ip = 0x2F73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2F75u; break;
        case 0x2F75u:
            vm->cpu.ip = 0x2F75u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F76u; break;
        case 0x2F76u:
            vm->cpu.ip = 0x2F76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x2F78u; break;
        case 0x2F78u:
            vm->cpu.ip = 0x2F78u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F79u; break;
        case 0x2F79u:
            vm->cpu.ip = 0x2F79u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x2F7Bu; break;
        case 0x2F7Bu:
            vm->cpu.ip = 0x2F7Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F7Cu; break;
        case 0x2F7Cu:
            vm->cpu.ip = 0x2F7Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x2F7Eu; break;
        case 0x2F7Eu:
            vm->cpu.ip = 0x2F7Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F7Fu; break;
        case 0x2F7Fu:
            vm->cpu.ip = 0x2F7Fu;
            st = pr_vm_call_far(vm, 0x2F84u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F84u:
            vm->cpu.ip = 0x2F84u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u)));
            pc = 0x2F87u; break;
        case 0x2F87u:
            vm->cpu.ip = 0x2F87u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2F89u; break;
        case 0x2F89u:
            vm->cpu.ip = 0x2F89u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u), (uint16_t)(vm->cpu.ax));
            pc = 0x2F8Cu; break;
        case 0x2F8Cu:
            vm->cpu.ip = 0x2F8Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2F8Eu; break;
        case 0x2F8Eu:
            vm->cpu.ip = 0x2F8Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u), (uint16_t)(vm->cpu.ax));
            pc = 0x2F91u; break;
        case 0x2F91u:
            vm->cpu.ip = 0x2F91u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u), (uint16_t)(vm->cpu.ax));
            pc = 0x2F94u; break;
        case 0x2F94u:
            vm->cpu.ip = 0x2F94u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2F98u; break;
        case 0x2F98u:
            vm->cpu.ip = 0x2F98u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F9Du : 0x2F9Au; break;
        case 0x2F9Au:
            vm->cpu.ip = 0x2F9Au;
            pc = 0x3025u; break;
        case 0x2F9Du:
            vm->cpu.ip = 0x2F9Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2FA1u; break;
        case 0x2FA1u:
            vm->cpu.ip = 0x2FA1u;
            pc = pr_cc_be(&vm->cpu) ? 0x2FBEu : 0x2FA3u; break;
        case 0x2FA3u:
            vm->cpu.ip = 0x2FA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCBu))));
            pc = 0x2FA6u; break;
        case 0x2FA6u:
            vm->cpu.ip = 0x2FA6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2FA8u; break;
        case 0x2FA8u:
            vm->cpu.ip = 0x2FA8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2FAAu; break;
        case 0x2FAAu:
            vm->cpu.ip = 0x2FAAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2FACu; break;
        case 0x2FACu:
            vm->cpu.ip = 0x2FACu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2FAEu; break;
        case 0x2FAEu:
            vm->cpu.ip = 0x2FAEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x2FB2u; break;
        case 0x2FB2u:
            vm->cpu.ip = 0x2FB2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x2FB6u; break;
        case 0x2FB6u:
            vm->cpu.ip = 0x2FB6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u), (uint16_t)(vm->cpu.ax));
            pc = 0x2FB9u; break;
        case 0x2FB9u:
            vm->cpu.ip = 0x2FB9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u), (uint16_t)(vm->cpu.dx));
            pc = 0x2FBCu; break;
        case 0x2FBCu:
            vm->cpu.ip = 0x2FBCu;
            pc = 0x3025u; break;
        case 0x2FBEu:
            vm->cpu.ip = 0x2FBEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Fu); }
            pc = 0x2FC2u; break;
        case 0x2FC2u:
            vm->cpu.ip = 0x2FC2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3025u : 0x2FC4u; break;
        case 0x2FC4u:
            vm->cpu.ip = 0x2FC4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x2FC7u; break;
        case 0x2FC7u:
            vm->cpu.ip = 0x2FC7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2FCAu; break;
        case 0x2FCAu:
            vm->cpu.ip = 0x2FCAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2FCCu; break;
        case 0x2FCCu:
            vm->cpu.ip = 0x2FCCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u)));
            pc = 0x2FCFu; break;
        case 0x2FCFu:
            vm->cpu.ip = 0x2FCFu;
            pc = pr_cc_a(&vm->cpu) ? 0x3025u : 0x2FD1u; break;
        case 0x2FD1u:
            vm->cpu.ip = 0x2FD1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2FD4u; break;
        case 0x2FD4u:
            vm->cpu.ip = 0x2FD4u;
            pc = 0x2FD9u; break;
        case 0x2FD6u:
            vm->cpu.ip = 0x2FD6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2FD9u; break;
        case 0x2FD9u:
            vm->cpu.ip = 0x2FD9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x2FDCu; break;
        case 0x2FDCu:
            vm->cpu.ip = 0x2FDCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2FDEu; break;
        case 0x2FDEu:
            vm->cpu.ip = 0x2FDEu;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x2FE1u; break;
        case 0x2FE1u:
            vm->cpu.ip = 0x2FE1u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2FE3u; break;
        case 0x2FE3u:
            vm->cpu.ip = 0x2FE3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2FE5u; break;
        case 0x2FE5u:
            vm->cpu.ip = 0x2FE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DAu))));
            pc = 0x2FE9u; break;
        case 0x2FE9u:
            vm->cpu.ip = 0x2FE9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu)));
            pc = 0x2FECu; break;
        case 0x2FECu:
            vm->cpu.ip = 0x2FECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x301Du : 0x2FEEu; break;
        case 0x2FEEu:
            vm->cpu.ip = 0x2FEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x2FF1u; break;
        case 0x2FF1u:
            vm->cpu.ip = 0x2FF1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2FF3u; break;
        case 0x2FF3u:
            vm->cpu.ip = 0x2FF3u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x2FF6u; break;
        case 0x2FF6u:
            vm->cpu.ip = 0x2FF6u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2FF8u; break;
        case 0x2FF8u:
            vm->cpu.ip = 0x2FF8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2FFAu; break;
        case 0x2FFAu:
            vm->cpu.ip = 0x2FFAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DBu))));
            pc = 0x2FFEu; break;
        case 0x2FFEu:
            vm->cpu.ip = 0x2FFEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu)));
            pc = 0x3001u; break;
        case 0x3001u:
            vm->cpu.ip = 0x3001u;
            pc = pr_cc_ne(&vm->cpu) ? 0x301Du : 0x3003u; break;
        case 0x3003u:
            vm->cpu.ip = 0x3003u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x3006u; break;
        case 0x3006u:
            vm->cpu.ip = 0x3006u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3008u; break;
        case 0x3008u:
            vm->cpu.ip = 0x3008u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x300Bu; break;
        case 0x300Bu:
            vm->cpu.ip = 0x300Bu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x300Du; break;
        case 0x300Du:
            vm->cpu.ip = 0x300Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x300Fu; break;
        case 0x300Fu:
            vm->cpu.ip = 0x300Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D6u)));
            pc = 0x3013u; break;
        case 0x3013u:
            vm->cpu.ip = 0x3013u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66D8u)));
            pc = 0x3017u; break;
        case 0x3017u:
            vm->cpu.ip = 0x3017u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u), (uint16_t)(vm->cpu.ax));
            pc = 0x301Au; break;
        case 0x301Au:
            vm->cpu.ip = 0x301Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u), (uint16_t)(vm->cpu.dx));
            pc = 0x301Du; break;
        case 0x301Du:
            vm->cpu.ip = 0x301Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x3020u; break;
        case 0x3020u:
            vm->cpu.ip = 0x3020u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u)));
            pc = 0x3023u; break;
        case 0x3023u:
            vm->cpu.ip = 0x3023u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FD6u : 0x3025u; break;
        case 0x3025u:
            vm->cpu.ip = 0x3025u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3028u; break;
        case 0x3028u:
            vm->cpu.ip = 0x3028u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u))));
            pc = 0x302Bu; break;
        case 0x302Bu:
            vm->cpu.ip = 0x302Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x303Au : 0x302Du; break;
        case 0x302Du:
            vm->cpu.ip = 0x302Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x3030u; break;
        case 0x3030u:
            vm->cpu.ip = 0x3030u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3033u; break;
        case 0x3033u:
            vm->cpu.ip = 0x3033u;
            st = pr_vm_call_far(vm, 0x3038u, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3038u:
            vm->cpu.ip = 0x3038u;
            pc = 0x304Bu; break;
        case 0x303Au:
            vm->cpu.ip = 0x303Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x303Cu; break;
        case 0x303Cu:
            vm->cpu.ip = 0x303Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x303Du; break;
        case 0x303Du:
            vm->cpu.ip = 0x303Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x303Fu; break;
        case 0x303Fu:
            vm->cpu.ip = 0x303Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3040u; break;
        case 0x3040u:
            vm->cpu.ip = 0x3040u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x3042u; break;
        case 0x3042u:
            vm->cpu.ip = 0x3042u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3043u; break;
        case 0x3043u:
            vm->cpu.ip = 0x3043u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x3045u; break;
        case 0x3045u:
            vm->cpu.ip = 0x3045u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3046u; break;
        case 0x3046u:
            vm->cpu.ip = 0x3046u;
            st = pr_vm_call_far(vm, 0x304Bu, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x304Bu:
            vm->cpu.ip = 0x304Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x304Eu; break;
        case 0x304Eu:
            vm->cpu.ip = 0x304Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3050u; break;
        case 0x3050u:
            vm->cpu.ip = 0x3050u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u)));
            pc = 0x3053u; break;
        case 0x3053u:
            vm->cpu.ip = 0x3053u;
            pc = pr_cc_b(&vm->cpu) ? 0x3067u : 0x3055u; break;
        case 0x3055u:
            vm->cpu.ip = 0x3055u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu))));
            pc = 0x3058u; break;
        case 0x3058u:
            vm->cpu.ip = 0x3058u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x305Au; break;
        case 0x305Au:
            vm->cpu.ip = 0x305Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x305Cu; break;
        case 0x305Cu:
            vm->cpu.ip = 0x305Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x305Eu; break;
        case 0x305Eu:
            vm->cpu.ip = 0x305Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x3060u; break;
        case 0x3060u:
            vm->cpu.ip = 0x3060u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x2744u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x3065u; break;
        case 0x3065u:
            vm->cpu.ip = 0x3065u;
            pc = pr_cc_ne(&vm->cpu) ? 0x306Bu : 0x3067u; break;
        case 0x3067u:
            vm->cpu.ip = 0x3067u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x00u));
            pc = 0x306Bu; break;
        case 0x306Bu:
            vm->cpu.ip = 0x306Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x306Eu; break;
        case 0x306Eu:
            vm->cpu.ip = 0x306Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u))));
            pc = 0x3071u; break;
        case 0x3071u:
            vm->cpu.ip = 0x3071u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3076u : 0x3073u; break;
        case 0x3073u:
            vm->cpu.ip = 0x3073u;
            pc = 0x3100u; break;
        case 0x3076u:
            vm->cpu.ip = 0x3076u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x3079u; break;
        case 0x3079u:
            vm->cpu.ip = 0x3079u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x307Cu; break;
        case 0x307Cu:
            vm->cpu.ip = 0x307Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x307Fu; break;
        case 0x307Fu:
            vm->cpu.ip = 0x307Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3082u; break;
        case 0x3082u:
            vm->cpu.ip = 0x3082u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3083u; break;
        case 0x3083u:
            vm->cpu.ip = 0x3083u;
            st = pr_vm_call_near(vm, 0x3086u, 0x1085u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3086u:
            vm->cpu.ip = 0x3086u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x3088u; break;
        case 0x3088u:
            vm->cpu.ip = 0x3088u;
            pc = pr_cc_ne(&vm->cpu) ? 0x308Eu : 0x308Au; break;
        case 0x308Au:
            vm->cpu.ip = 0x308Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x00u));
            pc = 0x308Eu; break;
        case 0x308Eu:
            vm->cpu.ip = 0x308Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3092u; break;
        case 0x3092u:
            vm->cpu.ip = 0x3092u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30FEu : 0x3094u; break;
        case 0x3094u:
            vm->cpu.ip = 0x3094u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x3097u; break;
        case 0x3097u:
            vm->cpu.ip = 0x3097u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x309Au; break;
        case 0x309Au:
            vm->cpu.ip = 0x309Au;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x309Du; break;
        case 0x309Du:
            vm->cpu.ip = 0x309Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x30A4u : 0x309Fu; break;
        case 0x309Fu:
            vm->cpu.ip = 0x309Fu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x30A2u; break;
        case 0x30A2u:
            vm->cpu.ip = 0x30A2u;
            pc = pr_cc_e(&vm->cpu) ? 0x30B0u : 0x30A4u; break;
        case 0x30A4u:
            vm->cpu.ip = 0x30A4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x30A8u; break;
        case 0x30A8u:
            vm->cpu.ip = 0x30A8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30B6u : 0x30AAu; break;
        case 0x30AAu:
            vm->cpu.ip = 0x30AAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Fu); }
            pc = 0x30AEu; break;
        case 0x30AEu:
            vm->cpu.ip = 0x30AEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x30B6u : 0x30B0u; break;
        case 0x30B0u:
            vm->cpu.ip = 0x30B0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x00u));
            pc = 0x30B4u; break;
        case 0x30B4u:
            vm->cpu.ip = 0x30B4u;
            pc = 0x30FEu; break;
        case 0x30B6u:
            vm->cpu.ip = 0x30B6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x30B9u; break;
        case 0x30B9u:
            vm->cpu.ip = 0x30B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x30BCu; break;
        case 0x30BCu:
            vm->cpu.ip = 0x30BCu;
            st = pr_vm_call_far(vm, 0x30C1u, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30C1u:
            vm->cpu.ip = 0x30C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x30C3u; break;
        case 0x30C3u:
            vm->cpu.ip = 0x30C3u;
            pc = pr_cc_e(&vm->cpu) ? 0x30FEu : 0x30C5u; break;
        case 0x30C5u:
            vm->cpu.ip = 0x30C5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x30C8u; break;
        case 0x30C8u:
            vm->cpu.ip = 0x30C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x30CBu; break;
        case 0x30CBu:
            vm->cpu.ip = 0x30CBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x30CEu; break;
        case 0x30CEu:
            vm->cpu.ip = 0x30CEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x30CFu; break;
        case 0x30CFu:
            vm->cpu.ip = 0x30CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30D0u; break;
        case 0x30D0u:
            vm->cpu.ip = 0x30D0u;
            st = pr_vm_call_far(vm, 0x30D5u, 0x00BAu, 0x2E8Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30D5u:
            vm->cpu.ip = 0x30D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x30D7u; break;
        case 0x30D7u:
            vm->cpu.ip = 0x30D7u;
            pc = pr_cc_e(&vm->cpu) ? 0x30FAu : 0x30D9u; break;
        case 0x30D9u:
            vm->cpu.ip = 0x30D9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x30DCu; break;
        case 0x30DCu:
            vm->cpu.ip = 0x30DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x30DFu; break;
        case 0x30DFu:
            vm->cpu.ip = 0x30DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x30E1u; break;
        case 0x30E1u:
            vm->cpu.ip = 0x30E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30E2u; break;
        case 0x30E2u:
            vm->cpu.ip = 0x30E2u;
            st = pr_vm_call_far(vm, 0x30E7u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30E7u:
            vm->cpu.ip = 0x30E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x30E9u; break;
        case 0x30E9u:
            vm->cpu.ip = 0x30E9u;
            pc = pr_cc_be(&vm->cpu) ? 0x30FEu : 0x30EBu; break;
        case 0x30EBu:
            vm->cpu.ip = 0x30EBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x30EEu; break;
        case 0x30EEu:
            vm->cpu.ip = 0x30EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x30F1u; break;
        case 0x30F1u:
            vm->cpu.ip = 0x30F1u;
            st = pr_vm_call_far(vm, 0x30F6u, 0x00BAu, 0x2E46u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30F6u:
            vm->cpu.ip = 0x30F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x30F8u; break;
        case 0x30F8u:
            vm->cpu.ip = 0x30F8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30FEu : 0x30FAu; break;
        case 0x30FAu:
            vm->cpu.ip = 0x30FAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x00u));
            pc = 0x30FEu; break;
        case 0x30FEu:
            vm->cpu.ip = 0x30FEu;
            pc = 0x310Au; break;
        case 0x3100u:
            vm->cpu.ip = 0x3100u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3104u; break;
        case 0x3104u:
            vm->cpu.ip = 0x3104u;
            pc = pr_cc_ne(&vm->cpu) ? 0x310Au : 0x3106u; break;
        case 0x3106u:
            vm->cpu.ip = 0x3106u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(0x00u));
            pc = 0x310Au; break;
        case 0x310Au:
            vm->cpu.ip = 0x310Au;
            vm->cpu.di = (uint16_t)(0x2DD3u);
            pc = 0x310Du; break;
        case 0x310Du:
            vm->cpu.ip = 0x310Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x310Eu; break;
        case 0x310Eu:
            vm->cpu.ip = 0x310Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x310Fu; break;
        case 0x310Fu:
            vm->cpu.ip = 0x310Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x3112u; break;
        case 0x3112u:
            vm->cpu.ip = 0x3112u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3113u; break;
        case 0x3113u:
            vm->cpu.ip = 0x3113u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3114u; break;
        case 0x3114u:
            vm->cpu.ip = 0x3114u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x3117u; break;
        case 0x3117u:
            vm->cpu.ip = 0x3117u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3118u; break;
        case 0x3118u:
            vm->cpu.ip = 0x3118u;
            st = pr_vm_call_far(vm, 0x311Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x311Du:
            vm->cpu.ip = 0x311Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3121u; break;
        case 0x3121u:
            vm->cpu.ip = 0x3121u;
            pc = pr_cc_e(&vm->cpu) ? 0x314Bu : 0x3123u; break;
        case 0x3123u:
            vm->cpu.ip = 0x3123u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC7u));
            pc = 0x3127u; break;
        case 0x3127u:
            vm->cpu.ip = 0x3127u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3128u; break;
        case 0x3128u:
            vm->cpu.ip = 0x3128u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3129u; break;
        case 0x3129u:
            vm->cpu.ip = 0x3129u;
            vm->cpu.di = (uint16_t)(0x2DDFu);
            pc = 0x312Cu; break;
        case 0x312Cu:
            vm->cpu.ip = 0x312Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x312Du; break;
        case 0x312Du:
            vm->cpu.ip = 0x312Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x312Eu; break;
        case 0x312Eu:
            vm->cpu.ip = 0x312Eu;
            st = pr_vm_call_far(vm, 0x3133u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3133u:
            vm->cpu.ip = 0x3133u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x3136u; break;
        case 0x3136u:
            vm->cpu.ip = 0x3136u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3137u; break;
        case 0x3137u:
            vm->cpu.ip = 0x3137u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3138u; break;
        case 0x3138u:
            vm->cpu.ip = 0x3138u;
            st = pr_vm_call_far(vm, 0x313Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x313Du:
            vm->cpu.ip = 0x313Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x3140u; break;
        case 0x3140u:
            vm->cpu.ip = 0x3140u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3141u; break;
        case 0x3141u:
            vm->cpu.ip = 0x3141u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3142u; break;
        case 0x3142u:
            vm->cpu.ip = 0x3142u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x3145u; break;
        case 0x3145u:
            vm->cpu.ip = 0x3145u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3146u; break;
        case 0x3146u:
            vm->cpu.ip = 0x3146u;
            st = pr_vm_call_far(vm, 0x314Bu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x314Bu:
            vm->cpu.ip = 0x314Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB4u));
            pc = 0x314Eu; break;
        case 0x314Eu:
            vm->cpu.ip = 0x314Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x314Fu; break;
        case 0x314Fu:
            vm->cpu.ip = 0x314Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3150u; break;
        case 0x3150u:
            vm->cpu.ip = 0x3150u;
            vm->cpu.di = (uint16_t)(0x2DE7u);
            pc = 0x3153u; break;
        case 0x3153u:
            vm->cpu.ip = 0x3153u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3154u; break;
        case 0x3154u:
            vm->cpu.ip = 0x3154u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3155u; break;
        case 0x3155u:
            vm->cpu.ip = 0x3155u;
            st = pr_vm_call_far(vm, 0x315Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x315Au:
            vm->cpu.ip = 0x315Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x315Du; break;
        case 0x315Du:
            vm->cpu.ip = 0x315Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x315Eu; break;
        case 0x315Eu:
            vm->cpu.ip = 0x315Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x315Fu; break;
        case 0x315Fu:
            vm->cpu.ip = 0x315Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x3161u; break;
        case 0x3161u:
            vm->cpu.ip = 0x3161u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3162u; break;
        case 0x3162u:
            vm->cpu.ip = 0x3162u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3164u; break;
        case 0x3164u:
            vm->cpu.ip = 0x3164u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3165u; break;
        case 0x3165u:
            vm->cpu.ip = 0x3165u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x3167u; break;
        case 0x3167u:
            vm->cpu.ip = 0x3167u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3168u; break;
        case 0x3168u:
            vm->cpu.ip = 0x3168u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x316Au; break;
        case 0x316Au:
            vm->cpu.ip = 0x316Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x316Bu; break;
        case 0x316Bu:
            vm->cpu.ip = 0x316Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x316Du; break;
        case 0x316Du:
            vm->cpu.ip = 0x316Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x316Eu; break;
        case 0x316Eu:
            vm->cpu.ip = 0x316Eu;
            vm->cpu.di = (uint16_t)(0x6E31u);
            pc = 0x3171u; break;
        case 0x3171u:
            vm->cpu.ip = 0x3171u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x3172u; break;
        case 0x3172u:
            vm->cpu.ip = 0x3172u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3173u; break;
        case 0x3173u:
            vm->cpu.ip = 0x3173u;
            st = pr_vm_call_far(vm, 0x3178u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3178u:
            vm->cpu.ip = 0x3178u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x317Bu; break;
        case 0x317Bu:
            vm->cpu.ip = 0x317Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x317Eu; break;
        case 0x317Eu:
            vm->cpu.ip = 0x317Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x3180u; break;
        case 0x3180u:
            vm->cpu.ip = 0x3180u;
            pc = pr_cc_e(&vm->cpu) ? 0x3189u : 0x3182u; break;
        case 0x3182u:
            vm->cpu.ip = 0x3182u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x3184u; break;
        case 0x3184u:
            vm->cpu.ip = 0x3184u;
            pc = pr_cc_e(&vm->cpu) ? 0x3189u : 0x3186u; break;
        case 0x3186u:
            vm->cpu.ip = 0x3186u;
            pc = 0x323Au; break;
        case 0x3189u:
            vm->cpu.ip = 0x3189u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x318Du; break;
        case 0x318Du:
            vm->cpu.ip = 0x318Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x3192u; break;
        case 0x3192u:
            vm->cpu.ip = 0x3192u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3196u; break;
        case 0x3196u:
            vm->cpu.ip = 0x3196u;
            pc = pr_cc_e(&vm->cpu) ? 0x3203u : 0x3198u; break;
        case 0x3198u:
            vm->cpu.ip = 0x3198u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x319Bu; break;
        case 0x319Bu:
            vm->cpu.ip = 0x319Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x319Eu; break;
        case 0x319Eu:
            vm->cpu.ip = 0x319Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x31A2u; break;
        case 0x31A2u:
            vm->cpu.ip = 0x31A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x31A5u; break;
        case 0x31A5u:
            vm->cpu.ip = 0x31A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x31A8u; break;
        case 0x31A8u:
            vm->cpu.ip = 0x31A8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x31ACu; break;
        case 0x31ACu:
            vm->cpu.ip = 0x31ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x31AFu; break;
        case 0x31AFu:
            vm->cpu.ip = 0x31AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u))));
            pc = 0x31B2u; break;
        case 0x31B2u:
            vm->cpu.ip = 0x31B2u;
            pc = pr_cc_e(&vm->cpu) ? 0x31C6u : 0x31B4u; break;
        case 0x31B4u:
            vm->cpu.ip = 0x31B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x31B7u; break;
        case 0x31B7u:
            vm->cpu.ip = 0x31B7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x31BAu; break;
        case 0x31BAu:
            vm->cpu.ip = 0x31BAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x31BDu; break;
        case 0x31BDu:
            vm->cpu.ip = 0x31BDu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x31C0u; break;
        case 0x31C0u:
            vm->cpu.ip = 0x31C0u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x31C4u; break;
        case 0x31C4u:
            vm->cpu.ip = 0x31C4u;
            pc = 0x31D2u; break;
        case 0x31C6u:
            vm->cpu.ip = 0x31C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x31C9u; break;
        case 0x31C9u:
            vm->cpu.ip = 0x31C9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x31CBu; break;
        case 0x31CBu:
            vm->cpu.ip = 0x31CBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x31CEu; break;
        case 0x31CEu:
            vm->cpu.ip = 0x31CEu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.ax));
            pc = 0x31D2u; break;
        case 0x31D2u:
            vm->cpu.ip = 0x31D2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x31D6u; break;
        case 0x31D6u:
            vm->cpu.ip = 0x31D6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x31FCu : 0x31D8u; break;
        case 0x31D8u:
            vm->cpu.ip = 0x31D8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au)));
            pc = 0x31DBu; break;
        case 0x31DBu:
            vm->cpu.ip = 0x31DBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x31DEu; break;
        case 0x31DEu:
            vm->cpu.ip = 0x31DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x31E1u; break;
        case 0x31E1u:
            vm->cpu.ip = 0x31E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x31E5u; break;
        case 0x31E5u:
            vm->cpu.ip = 0x31E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x31E8u; break;
        case 0x31E8u:
            vm->cpu.ip = 0x31E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x31EBu; break;
        case 0x31EBu:
            vm->cpu.ip = 0x31EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31ECu; break;
        case 0x31ECu:
            vm->cpu.ip = 0x31ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x31EFu; break;
        case 0x31EFu:
            vm->cpu.ip = 0x31EFu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x31F0u; break;
        case 0x31F0u:
            vm->cpu.ip = 0x31F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x31F1u; break;
        case 0x31F1u:
            vm->cpu.ip = 0x31F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x31F4u; break;
        case 0x31F4u:
            vm->cpu.ip = 0x31F4u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x31F5u; break;
        case 0x31F5u:
            vm->cpu.ip = 0x31F5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x31F6u; break;
        case 0x31F6u:
            vm->cpu.ip = 0x31F6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x31F7u; break;
        case 0x31F7u:
            vm->cpu.ip = 0x31F7u;
            st = pr_vm_call_near(vm, 0x31FAu, 0x2C3Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31FAu:
            vm->cpu.ip = 0x31FAu;
            pc = 0x3203u; break;
        case 0x31FCu:
            vm->cpu.ip = 0x31FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x31FFu; break;
        case 0x31FFu:
            vm->cpu.ip = 0x31FFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x3203u; break;
        case 0x3203u:
            vm->cpu.ip = 0x3203u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3207u; break;
        case 0x3207u:
            vm->cpu.ip = 0x3207u;
            pc = pr_cc_e(&vm->cpu) ? 0x3212u : 0x3209u; break;
        case 0x3209u:
            vm->cpu.ip = 0x3209u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x320Cu; break;
        case 0x320Cu:
            vm->cpu.ip = 0x320Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3210u; break;
        case 0x3210u:
            vm->cpu.ip = 0x3210u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3237u : 0x3212u; break;
        case 0x3212u:
            vm->cpu.ip = 0x3212u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x3215u; break;
        case 0x3215u:
            vm->cpu.ip = 0x3215u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3216u; break;
        case 0x3216u:
            vm->cpu.ip = 0x3216u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x3219u; break;
        case 0x3219u:
            vm->cpu.ip = 0x3219u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x321Au; break;
        case 0x321Au:
            vm->cpu.ip = 0x321Au;
            st = pr_vm_call_far(vm, 0x321Fu, 0x03E0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x321Fu:
            vm->cpu.ip = 0x321Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3222u; break;
        case 0x3222u:
            vm->cpu.ip = 0x3222u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x3226u; break;
        case 0x3226u:
            vm->cpu.ip = 0x3226u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3229u; break;
        case 0x3229u:
            vm->cpu.ip = 0x3229u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x322Au; break;
        case 0x322Au:
            vm->cpu.ip = 0x322Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x322Bu; break;
        case 0x322Bu:
            vm->cpu.ip = 0x322Bu;
            vm->cpu.ax = (uint16_t)(0x0007u);
            pc = 0x322Eu; break;
        case 0x322Eu:
            vm->cpu.ip = 0x322Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x322Fu; break;
        case 0x322Fu:
            vm->cpu.ip = 0x322Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3231u; break;
        case 0x3231u:
            vm->cpu.ip = 0x3231u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3232u; break;
        case 0x3232u:
            vm->cpu.ip = 0x3232u;
            st = pr_vm_call_far(vm, 0x3237u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3237u:
            vm->cpu.ip = 0x3237u;
            pc = 0x32DDu; break;
        case 0x323Au:
            vm->cpu.ip = 0x323Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x323Cu; break;
        case 0x323Cu:
            vm->cpu.ip = 0x323Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3245u : 0x323Eu; break;
        case 0x323Eu:
            vm->cpu.ip = 0x323Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x00u));
            pc = 0x3242u; break;
        case 0x3242u:
            vm->cpu.ip = 0x3242u;
            pc = 0x32DDu; break;
        case 0x3245u:
            vm->cpu.ip = 0x3245u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x3247u; break;
        case 0x3247u:
            vm->cpu.ip = 0x3247u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3250u : 0x3249u; break;
        case 0x3249u:
            vm->cpu.ip = 0x3249u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x01u));
            pc = 0x324Du; break;
        case 0x324Du:
            vm->cpu.ip = 0x324Du;
            pc = 0x32DDu; break;
        case 0x3250u:
            vm->cpu.ip = 0x3250u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x3252u; break;
        case 0x3252u:
            vm->cpu.ip = 0x3252u;
            pc = pr_cc_ne(&vm->cpu) ? 0x325Bu : 0x3254u; break;
        case 0x3254u:
            vm->cpu.ip = 0x3254u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x02u));
            pc = 0x3258u; break;
        case 0x3258u:
            vm->cpu.ip = 0x3258u;
            pc = 0x32DDu; break;
        case 0x325Bu:
            vm->cpu.ip = 0x325Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x51u);
            pc = 0x325Du; break;
        case 0x325Du:
            vm->cpu.ip = 0x325Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x3265u : 0x325Fu; break;
        case 0x325Fu:
            vm->cpu.ip = 0x325Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x03u));
            pc = 0x3263u; break;
        case 0x3263u:
            vm->cpu.ip = 0x3263u;
            pc = 0x32DDu; break;
        case 0x3265u:
            vm->cpu.ip = 0x3265u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x3267u; break;
        case 0x3267u:
            vm->cpu.ip = 0x3267u;
            pc = pr_cc_ne(&vm->cpu) ? 0x326Fu : 0x3269u; break;
        case 0x3269u:
            vm->cpu.ip = 0x3269u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x04u));
            pc = 0x326Du; break;
        case 0x326Du:
            vm->cpu.ip = 0x326Du;
            pc = 0x32DDu; break;
        case 0x326Fu:
            vm->cpu.ip = 0x326Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x3271u; break;
        case 0x3271u:
            vm->cpu.ip = 0x3271u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3279u : 0x3273u; break;
        case 0x3273u:
            vm->cpu.ip = 0x3273u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x05u));
            pc = 0x3277u; break;
        case 0x3277u:
            vm->cpu.ip = 0x3277u;
            pc = 0x32DDu; break;
        case 0x3279u:
            vm->cpu.ip = 0x3279u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x327Bu; break;
        case 0x327Bu:
            vm->cpu.ip = 0x327Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3283u : 0x327Du; break;
        case 0x327Du:
            vm->cpu.ip = 0x327Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x06u));
            pc = 0x3281u; break;
        case 0x3281u:
            vm->cpu.ip = 0x3281u;
            pc = 0x32DDu; break;
        case 0x3283u:
            vm->cpu.ip = 0x3283u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x3285u; break;
        case 0x3285u:
            vm->cpu.ip = 0x3285u;
            pc = pr_cc_ne(&vm->cpu) ? 0x328Du : 0x3287u; break;
        case 0x3287u:
            vm->cpu.ip = 0x3287u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x07u));
            pc = 0x328Bu; break;
        case 0x328Bu:
            vm->cpu.ip = 0x328Bu;
            pc = 0x32DDu; break;
        case 0x328Du:
            vm->cpu.ip = 0x328Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x328Fu; break;
        case 0x328Fu:
            vm->cpu.ip = 0x328Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x3295u : 0x3291u; break;
        case 0x3291u:
            vm->cpu.ip = 0x3291u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x3293u; break;
        case 0x3293u:
            vm->cpu.ip = 0x3293u;
            pc = pr_cc_ne(&vm->cpu) ? 0x32BCu : 0x3295u; break;
        case 0x3295u:
            vm->cpu.ip = 0x3295u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x3298u; break;
        case 0x3298u:
            vm->cpu.ip = 0x3298u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3299u; break;
        case 0x3299u:
            vm->cpu.ip = 0x3299u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x329Cu; break;
        case 0x329Cu:
            vm->cpu.ip = 0x329Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x329Du; break;
        case 0x329Du:
            vm->cpu.ip = 0x329Du;
            st = pr_vm_call_far(vm, 0x32A2u, 0x03E0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32A2u:
            vm->cpu.ip = 0x32A2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x32A5u; break;
        case 0x32A5u:
            vm->cpu.ip = 0x32A5u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x32A6u; break;
        case 0x32A6u:
            vm->cpu.ip = 0x32A6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x32A7u; break;
        case 0x32A7u:
            vm->cpu.ip = 0x32A7u;
            vm->cpu.ax = (uint16_t)(0x0007u);
            pc = 0x32AAu; break;
        case 0x32AAu:
            vm->cpu.ip = 0x32AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x32ABu; break;
        case 0x32ABu:
            vm->cpu.ip = 0x32ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x32ADu; break;
        case 0x32ADu:
            vm->cpu.ip = 0x32ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x32AEu; break;
        case 0x32AEu:
            vm->cpu.ip = 0x32AEu;
            st = pr_vm_call_far(vm, 0x32B3u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32B3u:
            vm->cpu.ip = 0x32B3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x32B6u; break;
        case 0x32B6u:
            vm->cpu.ip = 0x32B6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x32BAu; break;
        case 0x32BAu:
            vm->cpu.ip = 0x32BAu;
            pc = 0x32DDu; break;
        case 0x32BCu:
            vm->cpu.ip = 0x32BCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x43u);
            pc = 0x32BEu; break;
        case 0x32BEu:
            vm->cpu.ip = 0x32BEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x32D9u : 0x32C0u; break;
        case 0x32C0u:
            vm->cpu.ip = 0x32C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCDu))));
            pc = 0x32C3u; break;
        case 0x32C3u:
            vm->cpu.ip = 0x32C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x32C4u; break;
        case 0x32C4u:
            vm->cpu.ip = 0x32C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x32C7u; break;
        case 0x32C7u:
            vm->cpu.ip = 0x32C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x32C8u; break;
        case 0x32C8u:
            vm->cpu.ip = 0x32C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x32CAu; break;
        case 0x32CAu:
            vm->cpu.ip = 0x32CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x32CBu; break;
        case 0x32CBu:
            vm->cpu.ip = 0x32CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x32CDu; break;
        case 0x32CDu:
            vm->cpu.ip = 0x32CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x32CEu; break;
        case 0x32CEu:
            vm->cpu.ip = 0x32CEu;
            st = pr_vm_call_far(vm, 0x32D3u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32D3u:
            vm->cpu.ip = 0x32D3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x08u));
            pc = 0x32D7u; break;
        case 0x32D7u:
            vm->cpu.ip = 0x32D7u;
            pc = 0x32DDu; break;
        case 0x32D9u:
            vm->cpu.ip = 0x32D9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(0x08u));
            pc = 0x32DDu; break;
        case 0x32DDu:
            vm->cpu.ip = 0x32DDu;
            pc = 0x2E4Fu; break;
        case 0x32E0u:
            vm->cpu.ip = 0x32E0u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x32E2u; break;
        case 0x32E2u:
            vm->cpu.ip = 0x32E2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x32E3u; break;
        case 0x32E3u:
            vm->cpu.ip = 0x32E3u;
            pr_vm_retf(vm, 0x0016u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_2dfa(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_2dfa(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
