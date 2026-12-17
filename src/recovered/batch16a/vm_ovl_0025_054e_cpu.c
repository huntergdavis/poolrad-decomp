#include "poolrad/batch16a_vm.h"

/* OVL_0025_054E: canonical_seg=0x0025 entry=0x054E reachable_end=0x06AF (353 code B, 353 bound B) */
pr_vm_status pr_vm_body_ovl_0025_054e(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x054Eu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x054Eu:
            vm->cpu.ip = 0x054Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0551u; break;
        case 0x0551u:
            vm->cpu.ip = 0x0551u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x0554u; break;
        case 0x0554u:
            vm->cpu.ip = 0x0554u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x055Cu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x056Cu : 0x055Eu; break;
        case 0x055Eu:
            vm->cpu.ip = 0x055Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0561u; break;
        case 0x0561u:
            vm->cpu.ip = 0x0561u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0565u; break;
        case 0x0565u:
            vm->cpu.ip = 0x0565u;
            pc = pr_cc_e(&vm->cpu) ? 0x056Cu : 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            st = pr_vm_call_far(vm, 0x056Cu, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0572u; break;
        case 0x0572u:
            vm->cpu.ip = 0x0572u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0578u; break;
        case 0x0578u:
            vm->cpu.ip = 0x0578u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x057Du; break;
        case 0x057Du:
            vm->cpu.ip = 0x057Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x05E9u : 0x057Fu; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0582u; break;
        case 0x0582u:
            vm->cpu.ip = 0x0582u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05C5u : 0x0588u; break;
        case 0x0588u:
            vm->cpu.ip = 0x0588u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AACu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0599u : 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AACu), (uint8_t)(0x00u));
            pc = 0x0594u; break;
        case 0x0594u:
            vm->cpu.ip = 0x0594u;
            st = pr_vm_call_far(vm, 0x0599u, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x059Cu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x059Eu; break;
        case 0x059Eu:
            vm->cpu.ip = 0x059Eu;
            vm->cpu.di = (uint16_t)(0x0544u);
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05A2u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            st = pr_vm_call_far(vm, 0x05A8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05ACu; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            st = pr_vm_call_far(vm, 0x05B9u, 0x03D0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05BCu; break;
        case 0x05BCu:
            vm->cpu.ip = 0x05BCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E3u), (uint8_t)(0x01u));
            pc = 0x05C5u; break;
        case 0x05C5u:
            vm->cpu.ip = 0x05C5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x05DCu : 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x05D3u; break;
        case 0x05D3u:
            vm->cpu.ip = 0x05D3u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05D5u; break;
        case 0x05D5u:
            vm->cpu.ip = 0x05D5u;
            st = pr_vm_call_far(vm, 0x05DAu, 0x03D0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            pc = 0x05E9u; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x05DEu; break;
        case 0x05DEu:
            vm->cpu.ip = 0x05DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05DFu; break;
        case 0x05DFu:
            vm->cpu.ip = 0x05DFu;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05E3u; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05E4u; break;
        case 0x05E4u:
            vm->cpu.ip = 0x05E4u;
            st = pr_vm_call_far(vm, 0x05E9u, 0x03D0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0606u : 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84EAu))));
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05F8u; break;
        case 0x05F8u:
            vm->cpu.ip = 0x05F8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x05FCu; break;
        case 0x05FCu:
            vm->cpu.ip = 0x05FCu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05C2u)));
            pc = 0x0601u; break;
        case 0x0601u:
            vm->cpu.ip = 0x0601u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0606u : 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pc = 0x06A9u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            pc = pr_cc_e(&vm->cpu) ? 0x060Fu : 0x060Cu; break;
        case 0x060Cu:
            vm->cpu.ip = 0x060Cu;
            pc = 0x06A9u; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0614u; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pc = pr_cc_e(&vm->cpu) ? 0x0619u : 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            pc = 0x06A9u; break;
        case 0x0619u:
            vm->cpu.ip = 0x0619u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x061Eu; break;
        case 0x061Eu:
            vm->cpu.ip = 0x061Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x062Au : 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0625u; break;
        case 0x0625u:
            vm->cpu.ip = 0x0625u;
            pc = pr_cc_ne(&vm->cpu) ? 0x062Au : 0x0627u; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pc = 0x06A9u; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x062Eu; break;
        case 0x062Eu:
            vm->cpu.ip = 0x062Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05C2u))));
            pc = 0x0633u; break;
        case 0x0633u:
            vm->cpu.ip = 0x0633u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84EAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x01u));
            pc = 0x063Bu; break;
        case 0x063Bu:
            vm->cpu.ip = 0x063Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x05C2u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00FFu); }
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            pc = pr_cc_ne(&vm->cpu) ? 0x068Au : 0x0648u; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x064Cu; break;
        case 0x064Cu:
            vm->cpu.ip = 0x064Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x064Du; break;
        case 0x064Du:
            vm->cpu.ip = 0x064Du;
            vm->cpu.di = (uint16_t)(0x054Au);
            pc = 0x0650u; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0651u; break;
        case 0x0651u:
            vm->cpu.ip = 0x0651u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            st = pr_vm_call_far(vm, 0x0657u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0657u:
            vm->cpu.ip = 0x0657u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x065Bu; break;
        case 0x065Bu:
            vm->cpu.ip = 0x065Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x065Du; break;
        case 0x065Du:
            vm->cpu.ip = 0x065Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0662u; break;
        case 0x0662u:
            vm->cpu.ip = 0x0662u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0663u; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            st = pr_vm_call_far(vm, 0x0668u, 0x03D0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x01u));
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0674u; break;
        case 0x0674u:
            vm->cpu.ip = 0x0674u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0677u; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0678u; break;
        case 0x0678u:
            vm->cpu.ip = 0x0678u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x067Au; break;
        case 0x067Au:
            vm->cpu.ip = 0x067Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x067Bu; break;
        case 0x067Bu:
            vm->cpu.ip = 0x067Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6AC6u)));
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6AC4u)));
            pc = 0x0683u; break;
        case 0x0683u:
            vm->cpu.ip = 0x0683u;
            st = pr_vm_call_far(vm, 0x0688u, 0x03D0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pc = 0x06A9u; break;
        case 0x068Au:
            vm->cpu.ip = 0x068Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05C2u))));
            pc = 0x0693u; break;
        case 0x0693u:
            vm->cpu.ip = 0x0693u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0699u; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            st = pr_vm_call_near(vm, 0x069Cu, 0x0511u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x069Cu:
            vm->cpu.ip = 0x069Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x01u));
            pc = 0x06A4u; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E1u), (uint8_t)(0x00u));
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x06ACu; break;
        case 0x06ACu:
            vm->cpu.ip = 0x06ACu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_054e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_054e(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
