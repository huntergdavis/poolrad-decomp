#include "poolrad/batch16a_vm.h"

/* OVL_001C_0450: canonical_seg=0x001C entry=0x0450 reachable_end=0x0817 (967 code B, 967 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0450(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0450u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0450u:
            vm->cpu.ip = 0x0450u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0156u));
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x045Au; break;
        case 0x045Au:
            vm->cpu.ip = 0x045Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x045Eu; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x0461u; break;
        case 0x0461u:
            vm->cpu.ip = 0x0461u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x01u));
            pc = 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x046Au; break;
        case 0x046Au:
            vm->cpu.ip = 0x046Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Bu; break;
        case 0x046Bu:
            vm->cpu.ip = 0x046Bu;
            st = pr_vm_call_far(vm, 0x0470u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4435u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x3Fu); }
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            pc = pr_cc_b(&vm->cpu) ? 0x047Au : 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            pc = 0x0813u; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x047Cu; break;
        case 0x047Cu:
            vm->cpu.ip = 0x047Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0482u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0484u; break;
        case 0x0484u:
            vm->cpu.ip = 0x0484u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0487u; break;
        case 0x0487u:
            vm->cpu.ip = 0x0487u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x048Au; break;
        case 0x048Au:
            vm->cpu.ip = 0x048Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            st = pr_vm_call_far(vm, 0x0492u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0492u:
            vm->cpu.ip = 0x0492u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0495u; break;
        case 0x0495u:
            vm->cpu.ip = 0x0495u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0498u; break;
        case 0x0498u:
            vm->cpu.ip = 0x0498u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x049Cu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x049Du; break;
        case 0x049Du:
            vm->cpu.ip = 0x049Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBEu));
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04A3u; break;
        case 0x04A3u:
            vm->cpu.ip = 0x04A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04A4u; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEB2u));
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04A9u; break;
        case 0x04A9u:
            vm->cpu.ip = 0x04A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04AAu; break;
        case 0x04AAu:
            vm->cpu.ip = 0x04AAu;
            st = pr_vm_call_far(vm, 0x04AFu, 0x002Bu, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x04B2u; break;
        case 0x04B2u:
            vm->cpu.ip = 0x04B2u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x04B3u; break;
        case 0x04B3u:
            vm->cpu.ip = 0x04B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04B4u; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECFu));
            pc = 0x04B8u; break;
        case 0x04B8u:
            vm->cpu.ip = 0x04B8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04BAu; break;
        case 0x04BAu:
            vm->cpu.ip = 0x04BAu;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x04BDu; break;
        case 0x04BDu:
            vm->cpu.ip = 0x04BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BEu; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            st = pr_vm_call_far(vm, 0x04C3u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBEu)));
            pc = 0x04C7u; break;
        case 0x04C7u:
            vm->cpu.ip = 0x04C7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEC0u)));
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB6u), (uint16_t)(vm->cpu.ax));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB8u), (uint16_t)(vm->cpu.dx));
            pc = 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB2u)));
            pc = 0x04D7u; break;
        case 0x04D7u:
            vm->cpu.ip = 0x04D7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB4u)));
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEAAu), (uint16_t)(vm->cpu.ax));
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEACu), (uint16_t)(vm->cpu.dx));
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x04E5u; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            st = pr_vm_call_far(vm, 0x04EBu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EBu:
            vm->cpu.ip = 0x04EBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04EEu; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            pc = pr_cc_a(&vm->cpu) ? 0x04F8u : 0x04F4u; break;
        case 0x04F4u:
            vm->cpu.ip = 0x04F4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            st = pr_vm_call_far(vm, 0x0500u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0506u; break;
        case 0x0506u:
            vm->cpu.ip = 0x0506u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x050Au; break;
        case 0x050Au:
            vm->cpu.ip = 0x050Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x050Du; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0510u; break;
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            vm->cpu.di = (uint16_t)(0x044Bu);
            pc = 0x0513u; break;
        case 0x0513u:
            vm->cpu.ip = 0x0513u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC2u));
            pc = 0x0519u; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x051Bu; break;
        case 0x051Bu:
            vm->cpu.ip = 0x051Bu;
            vm->cpu.ax = (uint16_t)(0x000Cu);
            pc = 0x051Eu; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            st = pr_vm_call_far(vm, 0x0524u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0524u:
            vm->cpu.ip = 0x0524u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC2u));
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0529u; break;
        case 0x0529u:
            vm->cpu.ip = 0x0529u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x052Au; break;
        case 0x052Au:
            vm->cpu.ip = 0x052Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x052Du; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x052Eu; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F83u))));
            pc = 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0532u; break;
        case 0x0532u:
            vm->cpu.ip = 0x0532u;
            st = pr_vm_call_far(vm, 0x0537u, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0537u:
            vm->cpu.ip = 0x0537u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x053Au; break;
        case 0x053Au:
            vm->cpu.ip = 0x053Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u))));
            pc = 0x0544u; break;
        case 0x0544u:
            vm->cpu.ip = 0x0544u;
            pc = pr_cc_e(&vm->cpu) ? 0x055Bu : 0x0546u; break;
        case 0x0546u:
            vm->cpu.ip = 0x0546u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0549u; break;
        case 0x0549u:
            vm->cpu.ip = 0x0549u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x054Eu; break;
        case 0x054Eu:
            vm->cpu.ip = 0x054Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0556u; break;
        case 0x0556u:
            vm->cpu.ip = 0x0556u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pc = 0x0537u; break;
        case 0x055Bu:
            vm->cpu.ip = 0x055Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x055Eu; break;
        case 0x055Eu:
            vm->cpu.ip = 0x055Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x0561u; break;
        case 0x0561u:
            vm->cpu.ip = 0x0561u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0564u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.dx));
            pc = 0x056Eu; break;
        case 0x056Eu:
            vm->cpu.ip = 0x056Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x057Bu; break;
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x057Eu; break;
        case 0x057Eu:
            vm->cpu.ip = 0x057Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F83u))));
            pc = 0x0584u; break;
        case 0x0584u:
            vm->cpu.ip = 0x0584u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.ax));
            pc = 0x059Bu; break;
        case 0x059Bu:
            vm->cpu.ip = 0x059Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4435u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05A2u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x05A5u; break;
        case 0x05A5u:
            vm->cpu.ip = 0x05A5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pc = pr_cc_be(&vm->cpu) ? 0x05ADu : 0x05AAu; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            pc = 0x07FDu; break;
        case 0x05ADu:
            vm->cpu.ip = 0x05ADu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4435u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x3Fu); }
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            pc = pr_cc_b(&vm->cpu) ? 0x05B7u : 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            pc = 0x07FDu; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            st = pr_vm_call_far(vm, 0x05C0u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x05C3u; break;
        case 0x05C3u:
            vm->cpu.ip = 0x05C3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x05C9u; break;
        case 0x05C9u:
            vm->cpu.ip = 0x05C9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.dx));
            pc = 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x05E6u; break;
        case 0x05E6u:
            vm->cpu.ip = 0x05E6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECFu));
            pc = 0x05F0u; break;
        case 0x05F0u:
            vm->cpu.ip = 0x05F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05F2u; break;
        case 0x05F2u:
            vm->cpu.ip = 0x05F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            st = pr_vm_call_far(vm, 0x0600u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F83u))));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.ax));
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x061Du; break;
        case 0x061Du:
            vm->cpu.ip = 0x061Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x061Fu; break;
        case 0x061Fu:
            vm->cpu.ip = 0x061Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x0623u; break;
        case 0x0623u:
            vm->cpu.ip = 0x0623u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u), (uint16_t)(vm->cpu.ax));
            pc = 0x0628u; break;
        case 0x0628u:
            vm->cpu.ip = 0x0628u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x062Bu; break;
        case 0x062Bu:
            vm->cpu.ip = 0x062Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0637u; break;
        case 0x0637u:
            vm->cpu.ip = 0x0637u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4435u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBEu)));
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEC0u))));
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            pc = pr_cc_ne(&vm->cpu) ? 0x064Bu : 0x0648u; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            pc = 0x0710u; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu))));
            pc = 0x0658u; break;
        case 0x0658u:
            vm->cpu.ip = 0x0658u;
            pc = pr_cc_ne(&vm->cpu) ? 0x069Du : 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x065Du; break;
        case 0x065Du:
            vm->cpu.ip = 0x065Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            st = pr_vm_call_far(vm, 0x0663u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0666u; break;
        case 0x0666u:
            vm->cpu.ip = 0x0666u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBEu)));
            pc = 0x0674u; break;
        case 0x0674u:
            vm->cpu.ip = 0x0674u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0675u; break;
        case 0x0675u:
            vm->cpu.ip = 0x0675u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0676u; break;
        case 0x0676u:
            vm->cpu.ip = 0x0676u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0679u; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x067Eu; break;
        case 0x067Eu:
            vm->cpu.ip = 0x067Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0680u; break;
        case 0x0680u:
            vm->cpu.ip = 0x0680u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x0683u; break;
        case 0x0683u:
            vm->cpu.ip = 0x0683u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0684u; break;
        case 0x0684u:
            vm->cpu.ip = 0x0684u;
            st = pr_vm_call_far(vm, 0x0689u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0689u:
            vm->cpu.ip = 0x0689u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0693u; break;
        case 0x0693u:
            vm->cpu.ip = 0x0693u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            pc = 0x06F9u; break;
        case 0x069Du:
            vm->cpu.ip = 0x069Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x06AAu; break;
        case 0x06AAu:
            vm->cpu.ip = 0x06AAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBAu), (uint16_t)(vm->cpu.ax));
            pc = 0x06AEu; break;
        case 0x06AEu:
            vm->cpu.ip = 0x06AEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBCu), (uint16_t)(vm->cpu.dx));
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x06B5u; break;
        case 0x06B5u:
            vm->cpu.ip = 0x06B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            st = pr_vm_call_far(vm, 0x06BBu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x06BEu; break;
        case 0x06BEu:
            vm->cpu.ip = 0x06BEu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x06C3u; break;
        case 0x06C3u:
            vm->cpu.ip = 0x06C3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.dx));
            pc = 0x06C8u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBEu)));
            pc = 0x06CCu; break;
        case 0x06CCu:
            vm->cpu.ip = 0x06CCu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x06CDu; break;
        case 0x06CDu:
            vm->cpu.ip = 0x06CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06CEu; break;
        case 0x06CEu:
            vm->cpu.ip = 0x06CEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x06D1u; break;
        case 0x06D1u:
            vm->cpu.ip = 0x06D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x06D7u; break;
        case 0x06D7u:
            vm->cpu.ip = 0x06D7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x06DBu; break;
        case 0x06DBu:
            vm->cpu.ip = 0x06DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            st = pr_vm_call_far(vm, 0x06E1u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBAu)));
            pc = 0x06E5u; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBCu)));
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x06ECu; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x06F1u; break;
        case 0x06F1u:
            vm->cpu.ip = 0x06F1u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x06F5u; break;
        case 0x06F5u:
            vm->cpu.ip = 0x06F5u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x06F9u; break;
        case 0x06F9u:
            vm->cpu.ip = 0x06F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBEu)));
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0701u; break;
        case 0x0701u:
            vm->cpu.ip = 0x0701u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0709u; break;
        case 0x0709u:
            vm->cpu.ip = 0x0709u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEC0u), (uint16_t)(vm->cpu.dx));
            pc = 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pc = 0x063Eu; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB6u)));
            pc = 0x0714u; break;
        case 0x0714u:
            vm->cpu.ip = 0x0714u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB8u)));
            pc = 0x0718u; break;
        case 0x0718u:
            vm->cpu.ip = 0x0718u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEBEu), (uint16_t)(vm->cpu.ax));
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEC0u), (uint16_t)(vm->cpu.dx));
            pc = 0x0720u; break;
        case 0x0720u:
            vm->cpu.ip = 0x0720u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB2u)));
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB4u))));
            pc = 0x0728u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            pc = pr_cc_ne(&vm->cpu) ? 0x072Du : 0x072Au; break;
        case 0x072Au:
            vm->cpu.ip = 0x072Au;
            pc = 0x07EAu; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0730u; break;
        case 0x0730u:
            vm->cpu.ip = 0x0730u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u))));
            pc = 0x0739u; break;
        case 0x0739u:
            vm->cpu.ip = 0x0739u;
            pc = pr_cc_ne(&vm->cpu) ? 0x077Bu : 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x073Fu; break;
        case 0x073Fu:
            vm->cpu.ip = 0x073Fu;
            st = pr_vm_call_far(vm, 0x0744u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x074Bu; break;
        case 0x074Bu:
            vm->cpu.ip = 0x074Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u), (uint16_t)(vm->cpu.dx));
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB2u)));
            pc = 0x0754u; break;
        case 0x0754u:
            vm->cpu.ip = 0x0754u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0755u; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0756u; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0759u; break;
        case 0x0759u:
            vm->cpu.ip = 0x0759u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x075Du; break;
        case 0x075Du:
            vm->cpu.ip = 0x075Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x075Fu; break;
        case 0x075Fu:
            vm->cpu.ip = 0x075Fu;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x0762u; break;
        case 0x0762u:
            vm->cpu.ip = 0x0762u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0763u; break;
        case 0x0763u:
            vm->cpu.ip = 0x0763u;
            st = pr_vm_call_far(vm, 0x0768u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x076Bu; break;
        case 0x076Bu:
            vm->cpu.ip = 0x076Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0771u; break;
        case 0x0771u:
            vm->cpu.ip = 0x0771u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint16_t)(vm->cpu.ax));
            pc = 0x0775u; break;
        case 0x0775u:
            vm->cpu.ip = 0x0775u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint16_t)(vm->cpu.ax));
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            pc = 0x07D3u; break;
        case 0x077Bu:
            vm->cpu.ip = 0x077Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0787u; break;
        case 0x0787u:
            vm->cpu.ip = 0x0787u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEAEu), (uint16_t)(vm->cpu.ax));
            pc = 0x078Bu; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB0u), (uint16_t)(vm->cpu.dx));
            pc = 0x078Fu; break;
        case 0x078Fu:
            vm->cpu.ip = 0x078Fu;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0793u; break;
        case 0x0793u:
            vm->cpu.ip = 0x0793u;
            st = pr_vm_call_far(vm, 0x0798u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0798u:
            vm->cpu.ip = 0x0798u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x079Bu; break;
        case 0x079Bu:
            vm->cpu.ip = 0x079Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x079Fu; break;
        case 0x079Fu:
            vm->cpu.ip = 0x079Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u), (uint16_t)(vm->cpu.dx));
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB2u)));
            pc = 0x07A8u; break;
        case 0x07A8u:
            vm->cpu.ip = 0x07A8u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x07A9u; break;
        case 0x07A9u:
            vm->cpu.ip = 0x07A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07AAu; break;
        case 0x07AAu:
            vm->cpu.ip = 0x07AAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x07ADu; break;
        case 0x07ADu:
            vm->cpu.ip = 0x07ADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B3u; break;
        case 0x07B3u:
            vm->cpu.ip = 0x07B3u;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            st = pr_vm_call_far(vm, 0x07BCu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07BCu:
            vm->cpu.ip = 0x07BCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEAEu)));
            pc = 0x07C0u; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB0u)));
            pc = 0x07C4u; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x07C7u; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x07CBu; break;
        case 0x07CBu:
            vm->cpu.ip = 0x07CBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint16_t)(vm->cpu.ax));
            pc = 0x07CFu; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint16_t)(vm->cpu.dx));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB2u)));
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x07DBu; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x07DFu; break;
        case 0x07DFu:
            vm->cpu.ip = 0x07DFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB2u), (uint16_t)(vm->cpu.ax));
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB4u), (uint16_t)(vm->cpu.dx));
            pc = 0x07E7u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            pc = 0x0720u; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEAAu)));
            pc = 0x07EEu; break;
        case 0x07EEu:
            vm->cpu.ip = 0x07EEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEACu)));
            pc = 0x07F2u; break;
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB2u), (uint16_t)(vm->cpu.ax));
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEB4u), (uint16_t)(vm->cpu.dx));
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            pc = 0x05A2u; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6F83u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0801u; break;
        case 0x0801u:
            vm->cpu.ip = 0x0801u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E7u), (uint8_t)(0x01u));
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0815u; break;
        case 0x0815u:
            vm->cpu.ip = 0x0815u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0816u; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0450(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_0450(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
