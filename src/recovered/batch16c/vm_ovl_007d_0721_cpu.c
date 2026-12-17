#include "poolrad/batch16c_vm.h"

/* OVL_007D_0721: canonical_seg=0x007D entry=0x0721 reachable_end=0x0857 (310 code B, 336 bound B) */
pr_vm_status pr_vm_body_ovl_007d_0721(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0721u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0721u:
            vm->cpu.ip = 0x0721u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0722u; break;
        case 0x0722u:
            vm->cpu.ip = 0x0722u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Eu));
            pc = 0x0727u; break;
        case 0x0727u:
            vm->cpu.ip = 0x0727u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x072Bu; break;
        case 0x072Bu:
            vm->cpu.ip = 0x072Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x02u));
            pc = 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0732u; break;
        case 0x0732u:
            vm->cpu.ip = 0x0732u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0733u; break;
        case 0x0733u:
            vm->cpu.ip = 0x0733u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            st = pr_vm_call_near(vm, 0x0737u, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x073Au; break;
        case 0x073Au:
            vm->cpu.ip = 0x073Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x073Cu; break;
        case 0x073Cu:
            vm->cpu.ip = 0x073Cu;
            vm->cpu.di = (uint16_t)(0x06D8u);
            pc = 0x073Fu; break;
        case 0x073Fu:
            vm->cpu.ip = 0x073Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0740u; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0741u; break;
        case 0x0741u:
            vm->cpu.ip = 0x0741u;
            st = pr_vm_call_far(vm, 0x0746u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0746u:
            vm->cpu.ip = 0x0746u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x0749u; break;
        case 0x0749u:
            vm->cpu.ip = 0x0749u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x074Au; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x074Bu; break;
        case 0x074Bu:
            vm->cpu.ip = 0x074Bu;
            vm->cpu.di = (uint16_t)(0x06D9u);
            pc = 0x074Eu; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x074Fu; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            st = pr_vm_call_far(vm, 0x0755u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0757u; break;
        case 0x0757u:
            vm->cpu.ip = 0x0757u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x075Au; break;
        case 0x075Au:
            vm->cpu.ip = 0x075Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x075Du; break;
        case 0x075Du:
            vm->cpu.ip = 0x075Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0760u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0761u; break;
        case 0x0761u:
            vm->cpu.ip = 0x0761u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0763u; break;
        case 0x0763u:
            vm->cpu.ip = 0x0763u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0767u; break;
        case 0x0767u:
            vm->cpu.ip = 0x0767u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0768u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0769u; break;
        case 0x0769u:
            vm->cpu.ip = 0x0769u;
            st = pr_vm_call_far(vm, 0x076Eu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x076Eu:
            vm->cpu.ip = 0x076Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0771u; break;
        case 0x0771u:
            vm->cpu.ip = 0x0771u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0775u; break;
        case 0x0775u:
            vm->cpu.ip = 0x0775u;
            pc = pr_cc_e(&vm->cpu) ? 0x07C0u : 0x0777u; break;
        case 0x0777u:
            vm->cpu.ip = 0x0777u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x077Au; break;
        case 0x077Au:
            vm->cpu.ip = 0x077Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0784u : 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x49u));
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            pc = 0x07C0u; break;
        case 0x0784u:
            vm->cpu.ip = 0x0784u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            pc = pr_cc_ne(&vm->cpu) ? 0x078Eu : 0x0788u; break;
        case 0x0788u:
            vm->cpu.ip = 0x0788u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x44u));
            pc = 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            pc = 0x07C0u; break;
        case 0x078Eu:
            vm->cpu.ip = 0x078Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07A5u : 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            pc = pr_cc_le(&vm->cpu) ? 0x079Fu : 0x079Bu; break;
        case 0x079Bu:
            vm->cpu.ip = 0x079Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x02u));
            pc = 0x079Fu; break;
        case 0x079Fu:
            vm->cpu.ip = 0x079Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x58u));
            pc = 0x07A3u; break;
        case 0x07A3u:
            vm->cpu.ip = 0x07A3u;
            pc = 0x07C0u; break;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07BCu : 0x07A9u; break;
        case 0x07A9u:
            vm->cpu.ip = 0x07A9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x07ACu; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pc = pr_cc_ge(&vm->cpu) ? 0x07B6u : 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x04u));
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x58u));
            pc = 0x07BAu; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pc = 0x07C0u; break;
        case 0x07BCu:
            vm->cpu.ip = 0x07BCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x58u));
            pc = 0x07C0u; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x07C4u; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07CAu : 0x07C6u; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x52u));
            pc = 0x07CAu; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x07CDu; break;
        case 0x07CDu:
            vm->cpu.ip = 0x07CDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x52u);
            pc = 0x07CFu; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x07D7u : 0x07D1u; break;
        case 0x07D1u:
            vm->cpu.ip = 0x07D1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x07D5u; break;
        case 0x07D5u:
            vm->cpu.ip = 0x07D5u;
            pc = 0x083Du; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x07D9u; break;
        case 0x07D9u:
            vm->cpu.ip = 0x07D9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07E1u : 0x07DBu; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x04u));
            pc = 0x07DFu; break;
        case 0x07DFu:
            vm->cpu.ip = 0x07DFu;
            pc = 0x083Du; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07EBu : 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x03u));
            pc = 0x07E9u; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            pc = 0x083Du; break;
        case 0x07EBu:
            vm->cpu.ip = 0x07EBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x07F5u : 0x07EFu; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x02u));
            pc = 0x07F3u; break;
        case 0x07F3u:
            vm->cpu.ip = 0x07F3u;
            pc = 0x083Du; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x07F7u; break;
        case 0x07F7u:
            vm->cpu.ip = 0x07F7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0818u : 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x07FDu; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0806u : 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DC4u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0005u))); }
            pc = 0x0804u; break;
        case 0x0804u:
            vm->cpu.ip = 0x0804u;
            pc = 0x0812u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pr_vm_cbw(vm);
            pc = 0x080Au; break;
        case 0x080Au:
            vm->cpu.ip = 0x080Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6DC2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0812u; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            st = pr_vm_call_near(vm, 0x0816u, 0x03A3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            pc = 0x083Du; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x083Du : 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            pc = pr_cc_ne(&vm->cpu) ? 0x082Eu : 0x0822u; break;
        case 0x0822u:
            vm->cpu.ip = 0x0822u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0825u; break;
        case 0x0825u:
            vm->cpu.ip = 0x0825u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0827u; break;
        case 0x0827u:
            vm->cpu.ip = 0x0827u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0829u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            st = pr_vm_call_near(vm, 0x082Cu, 0x047Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x082Cu:
            vm->cpu.ip = 0x082Cu;
            pc = 0x0839u; break;
        case 0x082Eu:
            vm->cpu.ip = 0x082Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0831u; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0834u; break;
        case 0x0834u:
            vm->cpu.ip = 0x0834u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0835u; break;
        case 0x0835u:
            vm->cpu.ip = 0x0835u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            st = pr_vm_call_near(vm, 0x0839u, 0x047Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x083Au; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            st = pr_vm_call_near(vm, 0x083Du, 0x03A3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x083Du:
            vm->cpu.ip = 0x083Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0840u; break;
        case 0x0840u:
            vm->cpu.ip = 0x0840u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0841u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            vm->cpu.di = (uint16_t)(0x0701u);
            pc = 0x0844u; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            st = pr_vm_call_far(vm, 0x084Bu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x084Bu:
            vm->cpu.ip = 0x084Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0850u : 0x084Du; break;
        case 0x084Du:
            vm->cpu.ip = 0x084Du;
            pc = 0x072Fu; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0853u; break;
        case 0x0853u:
            vm->cpu.ip = 0x0853u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0855u; break;
        case 0x0855u:
            vm->cpu.ip = 0x0855u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0856u; break;
        case 0x0856u:
            vm->cpu.ip = 0x0856u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_0721(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x007Du };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_007d_0721(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
