#include "poolrad/batch16d_vm.h"

/* OVL_0086_1F41: canonical_seg=0x0086 entry=0x1F41 reachable_end=0x2063 (290 code B, 302 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1f41(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1F41u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1F41u:
            vm->cpu.ip = 0x1F41u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1F42u; break;
        case 0x1F42u:
            vm->cpu.ip = 0x1F42u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1F44u; break;
        case 0x1F44u:
            vm->cpu.ip = 0x1F44u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x1F47u; break;
        case 0x1F47u:
            vm->cpu.ip = 0x1F47u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x1F4Bu; break;
        case 0x1F4Bu:
            vm->cpu.ip = 0x1F4Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x1F4Eu; break;
        case 0x1F4Eu:
            vm->cpu.ip = 0x1F4Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x1F52u; break;
        case 0x1F52u:
            vm->cpu.ip = 0x1F52u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1F55u; break;
        case 0x1F55u:
            vm->cpu.ip = 0x1F55u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1F58u; break;
        case 0x1F58u:
            vm->cpu.ip = 0x1F58u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1F5Bu; break;
        case 0x1F5Bu:
            vm->cpu.ip = 0x1F5Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x009Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1F61u; break;
        case 0x1F61u:
            vm->cpu.ip = 0x1F61u;
            pc = pr_cc_le(&vm->cpu) ? 0x1F71u : 0x1F63u; break;
        case 0x1F63u:
            vm->cpu.ip = 0x1F63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F65u; break;
        case 0x1F65u:
            vm->cpu.ip = 0x1F65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F66u; break;
        case 0x1F66u:
            vm->cpu.ip = 0x1F66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1F68u; break;
        case 0x1F68u:
            vm->cpu.ip = 0x1F68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F69u; break;
        case 0x1F69u:
            vm->cpu.ip = 0x1F69u;
            st = pr_vm_call_far(vm, 0x1F6Eu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F6Eu:
            vm->cpu.ip = 0x1F6Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F71u; break;
        case 0x1F71u:
            vm->cpu.ip = 0x1F71u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1F74u; break;
        case 0x1F74u:
            vm->cpu.ip = 0x1F74u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1F7Au; break;
        case 0x1F7Au:
            vm->cpu.ip = 0x1F7Au;
            pc = pr_cc_g(&vm->cpu) ? 0x1F87u : 0x1F7Cu; break;
        case 0x1F7Cu:
            vm->cpu.ip = 0x1F7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1F7Fu; break;
        case 0x1F7Fu:
            vm->cpu.ip = 0x1F7Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x009Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1F85u; break;
        case 0x1F85u:
            vm->cpu.ip = 0x1F85u;
            pc = pr_cc_le(&vm->cpu) ? 0x1F95u : 0x1F87u; break;
        case 0x1F87u:
            vm->cpu.ip = 0x1F87u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F89u; break;
        case 0x1F89u:
            vm->cpu.ip = 0x1F89u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F8Au; break;
        case 0x1F8Au:
            vm->cpu.ip = 0x1F8Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x1F8Cu; break;
        case 0x1F8Cu:
            vm->cpu.ip = 0x1F8Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F8Du; break;
        case 0x1F8Du:
            vm->cpu.ip = 0x1F8Du;
            st = pr_vm_call_far(vm, 0x1F92u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F95u; break;
        case 0x1F95u:
            vm->cpu.ip = 0x1F95u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1F98u; break;
        case 0x1F98u:
            vm->cpu.ip = 0x1F98u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0098u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1F9Eu; break;
        case 0x1F9Eu:
            vm->cpu.ip = 0x1F9Eu;
            pc = pr_cc_le(&vm->cpu) ? 0x1FAEu : 0x1FA0u; break;
        case 0x1FA0u:
            vm->cpu.ip = 0x1FA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1FA2u; break;
        case 0x1FA2u:
            vm->cpu.ip = 0x1FA2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FA3u; break;
        case 0x1FA3u:
            vm->cpu.ip = 0x1FA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1FA5u; break;
        case 0x1FA5u:
            vm->cpu.ip = 0x1FA5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FA6u; break;
        case 0x1FA6u:
            vm->cpu.ip = 0x1FA6u;
            st = pr_vm_call_far(vm, 0x1FABu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FABu:
            vm->cpu.ip = 0x1FABu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1FAEu; break;
        case 0x1FAEu:
            vm->cpu.ip = 0x1FAEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x1FB1u; break;
        case 0x1FB1u:
            vm->cpu.ip = 0x1FB1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FB3u; break;
        case 0x1FB3u:
            vm->cpu.ip = 0x1FB3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1FB5u; break;
        case 0x1FB5u:
            vm->cpu.ip = 0x1FB5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1FB8u; break;
        case 0x1FB8u:
            vm->cpu.ip = 0x1FB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1FBCu; break;
        case 0x1FBCu:
            vm->cpu.ip = 0x1FBCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FBEu; break;
        case 0x1FBEu:
            vm->cpu.ip = 0x1FBEu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1FC0u; break;
        case 0x1FC0u:
            vm->cpu.ip = 0x1FC0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1FC3u; break;
        case 0x1FC3u:
            vm->cpu.ip = 0x1FC3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x12u); }
            pc = 0x1FC7u; break;
        case 0x1FC7u:
            vm->cpu.ip = 0x1FC7u;
            pc = pr_cc_be(&vm->cpu) ? 0x2005u : 0x1FC9u; break;
        case 0x1FC9u:
            vm->cpu.ip = 0x1FC9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1FCCu; break;
        case 0x1FCCu:
            vm->cpu.ip = 0x1FCCu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0098u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1FD2u; break;
        case 0x1FD2u:
            vm->cpu.ip = 0x1FD2u;
            pc = pr_cc_le(&vm->cpu) ? 0x2001u : 0x1FD4u; break;
        case 0x1FD4u:
            vm->cpu.ip = 0x1FD4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x1FD7u; break;
        case 0x1FD7u:
            vm->cpu.ip = 0x1FD7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FD9u; break;
        case 0x1FD9u:
            vm->cpu.ip = 0x1FD9u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0012u));
            pc = 0x1FDCu; break;
        case 0x1FDCu:
            vm->cpu.ip = 0x1FDCu;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1FDFu; break;
        case 0x1FDFu:
            vm->cpu.ip = 0x1FDFu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1FE1u; break;
        case 0x1FE1u:
            vm->cpu.ip = 0x1FE1u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1FE3u; break;
        case 0x1FE3u:
            vm->cpu.ip = 0x1FE3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1FE6u; break;
        case 0x1FE6u:
            vm->cpu.ip = 0x1FE6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u))));
            pc = 0x1FEAu; break;
        case 0x1FEAu:
            vm->cpu.ip = 0x1FEAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FECu; break;
        case 0x1FECu:
            vm->cpu.ip = 0x1FECu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1FEEu; break;
        case 0x1FEEu:
            vm->cpu.ip = 0x1FEEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1FF1u; break;
        case 0x1FF1u:
            vm->cpu.ip = 0x1FF1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x64u); }
            pc = 0x1FF5u; break;
        case 0x1FF5u:
            vm->cpu.ip = 0x1FF5u;
            pc = pr_cc_be(&vm->cpu) ? 0x1FFBu : 0x1FF7u; break;
        case 0x1FF7u:
            vm->cpu.ip = 0x1FF7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x64u));
            pc = 0x1FFBu; break;
        case 0x1FFBu:
            vm->cpu.ip = 0x1FFBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x12u));
            pc = 0x1FFFu; break;
        case 0x1FFFu:
            vm->cpu.ip = 0x1FFFu;
            pc = 0x2005u; break;
        case 0x2001u:
            vm->cpu.ip = 0x2001u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x12u));
            pc = 0x2005u; break;
        case 0x2005u:
            vm->cpu.ip = 0x2005u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2008u; break;
        case 0x2008u:
            vm->cpu.ip = 0x2008u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x200Bu; break;
        case 0x200Bu:
            vm->cpu.ip = 0x200Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x200Eu; break;
        case 0x200Eu:
            vm->cpu.ip = 0x200Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x200Fu; break;
        case 0x200Fu:
            vm->cpu.ip = 0x200Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2012u; break;
        case 0x2012u:
            vm->cpu.ip = 0x2012u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2013u; break;
        case 0x2013u:
            vm->cpu.ip = 0x2013u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x2016u; break;
        case 0x2016u:
            vm->cpu.ip = 0x2016u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2017u; break;
        case 0x2017u:
            vm->cpu.ip = 0x2017u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2018u; break;
        case 0x2018u:
            vm->cpu.ip = 0x2018u;
            st = pr_vm_call_far(vm, 0x201Du, 0x00B0u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x201Du:
            vm->cpu.ip = 0x201Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x201Fu; break;
        case 0x201Fu:
            vm->cpu.ip = 0x201Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x2041u : 0x2021u; break;
        case 0x2021u:
            vm->cpu.ip = 0x2021u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2024u; break;
        case 0x2024u:
            vm->cpu.ip = 0x2024u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2027u; break;
        case 0x2027u:
            vm->cpu.ip = 0x2027u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x202Au; break;
        case 0x202Au:
            vm->cpu.ip = 0x202Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x202Bu; break;
        case 0x202Bu:
            vm->cpu.ip = 0x202Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x202Cu; break;
        case 0x202Cu:
            vm->cpu.ip = 0x202Cu;
            vm->cpu.di = (uint16_t)(0x1F35u);
            pc = 0x202Fu; break;
        case 0x202Fu:
            vm->cpu.ip = 0x202Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2030u; break;
        case 0x2030u:
            vm->cpu.ip = 0x2030u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2031u; break;
        case 0x2031u:
            vm->cpu.ip = 0x2031u;
            st = pr_vm_call_far(vm, 0x2036u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2036u:
            vm->cpu.ip = 0x2036u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2038u; break;
        case 0x2038u:
            vm->cpu.ip = 0x2038u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2039u; break;
        case 0x2039u:
            vm->cpu.ip = 0x2039u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x203Bu; break;
        case 0x203Bu:
            vm->cpu.ip = 0x203Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x203Cu; break;
        case 0x203Cu:
            vm->cpu.ip = 0x203Cu;
            st = pr_vm_call_far(vm, 0x2041u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2041u:
            vm->cpu.ip = 0x2041u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2044u; break;
        case 0x2044u:
            vm->cpu.ip = 0x2044u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2047u; break;
        case 0x2047u:
            vm->cpu.ip = 0x2047u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2049u; break;
        case 0x2049u:
            vm->cpu.ip = 0x2049u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x204Au; break;
        case 0x204Au:
            vm->cpu.ip = 0x204Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x204Du; break;
        case 0x204Du:
            vm->cpu.ip = 0x204Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x204Eu; break;
        case 0x204Eu:
            vm->cpu.ip = 0x204Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x204Fu; break;
        case 0x204Fu:
            vm->cpu.ip = 0x204Fu;
            st = pr_vm_call_near(vm, 0x2052u, 0x07D6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2052u:
            vm->cpu.ip = 0x2052u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2053u; break;
        case 0x2053u:
            vm->cpu.ip = 0x2053u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x2056u; break;
        case 0x2056u:
            vm->cpu.ip = 0x2056u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2057u; break;
        case 0x2057u:
            vm->cpu.ip = 0x2057u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2059u; break;
        case 0x2059u:
            vm->cpu.ip = 0x2059u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x205Au; break;
        case 0x205Au:
            vm->cpu.ip = 0x205Au;
            st = pr_vm_call_far(vm, 0x205Fu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x205Fu:
            vm->cpu.ip = 0x205Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2061u; break;
        case 0x2061u:
            vm->cpu.ip = 0x2061u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2062u; break;
        case 0x2062u:
            vm->cpu.ip = 0x2062u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1f41(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1f41(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
