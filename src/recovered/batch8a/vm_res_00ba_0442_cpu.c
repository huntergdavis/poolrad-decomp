#include "poolrad/recovered/batch8a_vm.h"

/* RES_00BA_0442: canonical_seg=0x00BA entry=0x0442 reachable_end=0x075B (793 code B, 805 bound B) */
pr_vm_status pr_vm_body_res_00ba_0442(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0442u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x020Cu));
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0450u; break;
        case 0x0450u:
            vm->cpu.ip = 0x0450u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0454u; break;
        case 0x0454u:
            vm->cpu.ip = 0x0454u;
            pc = pr_cc_e(&vm->cpu) ? 0x0488u : 0x0456u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0459u; break;
        case 0x0459u:
            vm->cpu.ip = 0x0459u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x045Eu; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0475u : 0x0460u; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            vm->cpu.di = (uint16_t)(0x042Du);
            pc = 0x0463u; break;
        case 0x0463u:
            vm->cpu.ip = 0x0463u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0465u; break;
        case 0x0465u:
            vm->cpu.ip = 0x0465u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x046Au; break;
        case 0x046Au:
            vm->cpu.ip = 0x046Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            st = pr_vm_call_far(vm, 0x0473u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pc = 0x0488u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            vm->cpu.di = (uint16_t)(0x0434u);
            pc = 0x0478u; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0479u; break;
        case 0x0479u:
            vm->cpu.ip = 0x0479u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x047Au; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x047Eu; break;
        case 0x047Eu:
            vm->cpu.ip = 0x047Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0482u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            st = pr_vm_call_far(vm, 0x0488u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0493u; break;
        case 0x0493u:
            vm->cpu.ip = 0x0493u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0496u; break;
        case 0x0496u:
            vm->cpu.ip = 0x0496u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x049Cu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x04D6u : 0x04A1u; break;
        case 0x04A1u:
            vm->cpu.ip = 0x04A1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04D6u : 0x04A7u; break;
        case 0x04A7u:
            vm->cpu.ip = 0x04A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x04AAu; break;
        case 0x04AAu:
            vm->cpu.ip = 0x04AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x04ADu; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x04AFu; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x04B3u; break;
        case 0x04B3u:
            vm->cpu.ip = 0x04B3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04B4u; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04B6u; break;
        case 0x04B6u:
            vm->cpu.ip = 0x04B6u;
            st = pr_vm_call_near(vm, 0x04B9u, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            pc = pr_cc_e(&vm->cpu) ? 0x04C1u : 0x04BDu; break;
        case 0x04BDu:
            vm->cpu.ip = 0x04BDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x04C4u; break;
        case 0x04C4u:
            vm->cpu.ip = 0x04C4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x04C9u; break;
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x04CEu; break;
        case 0x04CEu:
            vm->cpu.ip = 0x04CEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pc = 0x0499u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04DAu; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            pc = pr_cc_e(&vm->cpu) ? 0x052Cu : 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04E4u; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            pc = pr_cc_g(&vm->cpu) ? 0x04FAu : 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0033u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04EEu; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            pc = pr_cc_g(&vm->cpu) ? 0x04FAu : 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            pc = pr_cc_e(&vm->cpu) ? 0x052Cu : 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0505u; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            st = pr_vm_call_far(vm, 0x050Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x050Au:
            vm->cpu.ip = 0x050Au;
            vm->cpu.di = (uint16_t)(0x043Bu);
            pc = 0x050Du; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x050Eu; break;
        case 0x050Eu:
            vm->cpu.ip = 0x050Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x050Fu; break;
        case 0x050Fu:
            vm->cpu.ip = 0x050Fu;
            st = pr_vm_call_far(vm, 0x0514u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            vm->cpu.di = (uint16_t)(0x043Du);
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0518u; break;
        case 0x0518u:
            vm->cpu.ip = 0x0518u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0519u; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            st = pr_vm_call_far(vm, 0x051Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0521u; break;
        case 0x0521u:
            vm->cpu.ip = 0x0521u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0523u; break;
        case 0x0523u:
            vm->cpu.ip = 0x0523u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0527u; break;
        case 0x0527u:
            vm->cpu.ip = 0x0527u;
            st = pr_vm_call_far(vm, 0x052Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x052Cu:
            vm->cpu.ip = 0x052Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x052Fu; break;
        case 0x052Fu:
            vm->cpu.ip = 0x052Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0534u; break;
        case 0x0534u:
            vm->cpu.ip = 0x0534u;
            pc = pr_cc_be(&vm->cpu) ? 0x0575u : 0x0536u; break;
        case 0x0536u:
            vm->cpu.ip = 0x0536u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF4u));
            pc = 0x053Au; break;
        case 0x053Au:
            vm->cpu.ip = 0x053Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x053Cu; break;
        case 0x053Cu:
            vm->cpu.ip = 0x053Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0540u; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            st = pr_vm_call_far(vm, 0x0546u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0546u:
            vm->cpu.ip = 0x0546u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x054Au; break;
        case 0x054Au:
            vm->cpu.ip = 0x054Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x054Cu; break;
        case 0x054Cu:
            vm->cpu.ip = 0x054Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0039u))));
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0554u; break;
        case 0x0554u:
            vm->cpu.ip = 0x0554u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0555u; break;
        case 0x0555u:
            vm->cpu.ip = 0x0555u;
            st = pr_vm_call_near(vm, 0x0558u, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0558u:
            vm->cpu.ip = 0x0558u;
            st = pr_vm_call_far(vm, 0x055Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x055Du:
            vm->cpu.ip = 0x055Du;
            vm->cpu.di = (uint16_t)(0x043Du);
            pc = 0x0560u; break;
        case 0x0560u:
            vm->cpu.ip = 0x0560u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0561u; break;
        case 0x0561u:
            vm->cpu.ip = 0x0561u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            st = pr_vm_call_far(vm, 0x0567u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x056Bu; break;
        case 0x056Bu:
            vm->cpu.ip = 0x056Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0570u; break;
        case 0x0570u:
            vm->cpu.ip = 0x0570u;
            st = pr_vm_call_far(vm, 0x0575u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0579u; break;
        case 0x0579u:
            vm->cpu.ip = 0x0579u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x057Du; break;
        case 0x057Du:
            vm->cpu.ip = 0x057Du;
            pc = 0x0582u; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0582u; break;
        case 0x0582u:
            vm->cpu.ip = 0x0582u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x058Au; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pc = pr_cc_e(&vm->cpu) ? 0x05C7u : 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0598u; break;
        case 0x0598u:
            vm->cpu.ip = 0x0598u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x059Au; break;
        case 0x059Au:
            vm->cpu.ip = 0x059Au;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0035u))));
            pc = 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05AAu; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            vm->cpu.cx = (uint16_t)(vm->cpu.dx);
            pc = 0x05ACu; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x05B1u; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05C7u : 0x05B5u; break;
        case 0x05B5u:
            vm->cpu.ip = 0x05B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x05B8u; break;
        case 0x05B8u:
            vm->cpu.ip = 0x05B8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            vm->cpu.cx = (uint16_t)(vm->cpu.dx);
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x05CBu; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x057Fu : 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x00u));
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x03u));
            pc = 0x05D5u; break;
        case 0x05D5u:
            vm->cpu.ip = 0x05D5u;
            pc = 0x05DAu; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05DAu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x05DDu; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05DFu; break;
        case 0x05DFu:
            vm->cpu.ip = 0x05DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x05E5u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05E7u; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            vm->cpu.cx = (uint16_t)(vm->cpu.dx);
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x05EBu; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x05F0u; break;
        case 0x05F0u:
            vm->cpu.ip = 0x05F0u;
            pc = pr_cc_g(&vm->cpu) ? 0x05F5u : 0x05F2u; break;
        case 0x05F2u:
            vm->cpu.ip = 0x05F2u;
            pc = 0x0731u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x05F9u; break;
        case 0x05F9u:
            vm->cpu.ip = 0x05F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x05FFu; break;
        case 0x05FFu:
            vm->cpu.ip = 0x05FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            st = pr_vm_call_far(vm, 0x0605u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0605u:
            vm->cpu.ip = 0x0605u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x060Du; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0613u; break;
        case 0x0613u:
            vm->cpu.ip = 0x0613u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x10A7u));
            pc = 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0621u; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            st = pr_vm_call_far(vm, 0x0627u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x062Bu; break;
        case 0x062Bu:
            vm->cpu.ip = 0x062Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x062Cu; break;
        case 0x062Cu:
            vm->cpu.ip = 0x062Cu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0630u; break;
        case 0x0630u:
            vm->cpu.ip = 0x0630u;
            st = pr_vm_call_far(vm, 0x0635u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            pc = pr_cc_b(&vm->cpu) ? 0x0645u : 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0643u; break;
        case 0x0643u:
            vm->cpu.ip = 0x0643u;
            pc = pr_cc_e(&vm->cpu) ? 0x0670u : 0x0645u; break;
        case 0x0645u:
            vm->cpu.ip = 0x0645u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x0649u; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0650u; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            st = pr_vm_call_far(vm, 0x0655u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            vm->cpu.di = (uint16_t)(0x043Du);
            pc = 0x0658u; break;
        case 0x0658u:
            vm->cpu.ip = 0x0658u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            st = pr_vm_call_far(vm, 0x065Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x065Fu:
            vm->cpu.ip = 0x065Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0662u; break;
        case 0x0662u:
            vm->cpu.ip = 0x0662u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0663u; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0664u; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0668u; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            st = pr_vm_call_far(vm, 0x066Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x066Du:
            vm->cpu.ip = 0x066Du;
            pc = 0x0731u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0675u; break;
        case 0x0675u:
            vm->cpu.ip = 0x0675u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x0677u; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x067Au; break;
        case 0x067Au:
            vm->cpu.ip = 0x067Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x067Cu; break;
        case 0x067Cu:
            vm->cpu.ip = 0x067Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x067Du; break;
        case 0x067Du:
            vm->cpu.ip = 0x067Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            vm->cpu.cx = (uint16_t)(vm->cpu.dx);
            pc = 0x0684u; break;
        case 0x0684u:
            vm->cpu.ip = 0x0684u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.bx);
            pc = 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pc = pr_cc_e(&vm->cpu) ? 0x06DBu : 0x068Au; break;
        case 0x068Au:
            vm->cpu.ip = 0x068Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06A0u : 0x0690u; break;
        case 0x0690u:
            vm->cpu.ip = 0x0690u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            pc = pr_cc_be(&vm->cpu) ? 0x06A0u : 0x0696u; break;
        case 0x0696u:
            vm->cpu.ip = 0x0696u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0699u; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x56u); }
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06DBu : 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x06A4u; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06ADu : 0x06A6u; break;
        case 0x06A6u:
            vm->cpu.ip = 0x06A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_shr8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            pc = pr_cc_ae(&vm->cpu) ? 0x06DBu : 0x06ADu; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06BDu : 0x06B3u; break;
        case 0x06B3u:
            vm->cpu.ip = 0x06B3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x56u); }
            pc = 0x06BBu; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            pc = pr_cc_e(&vm->cpu) ? 0x06DBu : 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x49u); }
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            pc = pr_cc_e(&vm->cpu) ? 0x06D1u : 0x06C7u; break;
        case 0x06C7u:
            vm->cpu.ip = 0x06C7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Cu); }
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0709u : 0x06D1u; break;
        case 0x06D1u:
            vm->cpu.ip = 0x06D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x06D4u; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0031u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xB1u); }
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            pc = pr_cc_e(&vm->cpu) ? 0x0709u : 0x06DBu; break;
        case 0x06DBu:
            vm->cpu.ip = 0x06DBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x06DFu; break;
        case 0x06DFu:
            vm->cpu.ip = 0x06DFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06E0u; break;
        case 0x06E0u:
            vm->cpu.ip = 0x06E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06E1u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x06E4u; break;
        case 0x06E4u:
            vm->cpu.ip = 0x06E4u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x06E5u; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            st = pr_vm_call_far(vm, 0x06EBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06EBu:
            vm->cpu.ip = 0x06EBu;
            vm->cpu.di = (uint16_t)(0x043Fu);
            pc = 0x06EEu; break;
        case 0x06EEu:
            vm->cpu.ip = 0x06EEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06F0u; break;
        case 0x06F0u:
            vm->cpu.ip = 0x06F0u;
            st = pr_vm_call_far(vm, 0x06F5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06F5u:
            vm->cpu.ip = 0x06F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x06F8u; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x06F9u; break;
        case 0x06F9u:
            vm->cpu.ip = 0x06F9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06FAu; break;
        case 0x06FAu:
            vm->cpu.ip = 0x06FAu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            st = pr_vm_call_far(vm, 0x0703u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pc = 0x0731u; break;
        case 0x0709u:
            vm->cpu.ip = 0x0709u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x070Fu; break;
        case 0x070Fu:
            vm->cpu.ip = 0x070Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0712u; break;
        case 0x0712u:
            vm->cpu.ip = 0x0712u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0713u; break;
        case 0x0713u:
            vm->cpu.ip = 0x0713u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0714u; break;
        case 0x0714u:
            vm->cpu.ip = 0x0714u;
            st = pr_vm_call_far(vm, 0x0719u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0719u:
            vm->cpu.ip = 0x0719u;
            vm->cpu.di = (uint16_t)(0x043Du);
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x071Du; break;
        case 0x071Du:
            vm->cpu.ip = 0x071Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            st = pr_vm_call_far(vm, 0x0723u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0727u; break;
        case 0x0727u:
            vm->cpu.ip = 0x0727u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0728u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x072Bu; break;
        case 0x072Bu:
            vm->cpu.ip = 0x072Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x072Cu; break;
        case 0x072Cu:
            vm->cpu.ip = 0x072Cu;
            st = pr_vm_call_far(vm, 0x0731u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0735u; break;
        case 0x0735u:
            vm->cpu.ip = 0x0735u;
            pc = pr_cc_e(&vm->cpu) ? 0x073Au : 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            pc = 0x05D7u; break;
        case 0x073Au:
            vm->cpu.ip = 0x073Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0755u : 0x0740u; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0743u; break;
        case 0x0743u:
            vm->cpu.ip = 0x0743u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0744u; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0748u; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x074Au; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x074Bu; break;
        case 0x074Bu:
            vm->cpu.ip = 0x074Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x074Eu; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x074Fu; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            st = pr_vm_call_far(vm, 0x0755u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0757u; break;
        case 0x0757u:
            vm->cpu.ip = 0x0757u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pr_vm_retf(vm, 0x0010u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_0442(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_0442(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
