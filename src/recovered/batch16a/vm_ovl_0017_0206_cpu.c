#include "poolrad/batch16a_vm.h"

/* OVL_0017_0206: canonical_seg=0x0017 entry=0x0206 reachable_end=0x0621 (1051 code B, 1057 bound B) */
pr_vm_status pr_vm_body_ovl_0017_0206(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0206u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0026u));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x020Eu; break;
        case 0x020Eu:
            vm->cpu.ip = 0x020Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0211u; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0215u; break;
        case 0x0215u:
            vm->cpu.ip = 0x0215u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x021Au; break;
        case 0x021Au:
            vm->cpu.ip = 0x021Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x021Du; break;
        case 0x021Du:
            vm->cpu.ip = 0x021Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x021Eu; break;
        case 0x021Eu:
            vm->cpu.ip = 0x021Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0221u; break;
        case 0x0221u:
            vm->cpu.ip = 0x0221u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0222u; break;
        case 0x0222u:
            vm->cpu.ip = 0x0222u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            vm->cpu.di = (uint16_t)(0x004Au);
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0227u; break;
        case 0x0227u:
            vm->cpu.ip = 0x0227u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            st = pr_vm_call_far(vm, 0x022Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            st = pr_vm_call_far(vm, 0x0232u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0232u:
            vm->cpu.ip = 0x0232u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0235u; break;
        case 0x0235u:
            vm->cpu.ip = 0x0235u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0237u; break;
        case 0x0237u:
            vm->cpu.ip = 0x0237u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x023Au; break;
        case 0x023Au:
            vm->cpu.ip = 0x023Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0241u; break;
        case 0x0241u:
            vm->cpu.ip = 0x0241u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0243u; break;
        case 0x0243u:
            vm->cpu.ip = 0x0243u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0244u; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0247u; break;
        case 0x0247u:
            vm->cpu.ip = 0x0247u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0248u; break;
        case 0x0248u:
            vm->cpu.ip = 0x0248u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            vm->cpu.di = (uint16_t)(0x004Au);
            pc = 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x024Du; break;
        case 0x024Du:
            vm->cpu.ip = 0x024Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            st = pr_vm_call_far(vm, 0x0253u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            st = pr_vm_call_far(vm, 0x0258u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0258u:
            vm->cpu.ip = 0x0258u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x025Bu; break;
        case 0x025Bu:
            vm->cpu.ip = 0x025Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x025Du; break;
        case 0x025Du:
            vm->cpu.ip = 0x025Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0260u; break;
        case 0x0260u:
            vm->cpu.ip = 0x0260u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x0264u; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0266u; break;
        case 0x0266u:
            vm->cpu.ip = 0x0266u;
            vm->cpu.di = (uint16_t)(0x004Bu);
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x026Au; break;
        case 0x026Au:
            vm->cpu.ip = 0x026Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            st = pr_vm_call_far(vm, 0x0270u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0270u:
            vm->cpu.ip = 0x0270u;
            st = pr_vm_call_far(vm, 0x0275u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0275u:
            vm->cpu.ip = 0x0275u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Au));
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x027Au; break;
        case 0x027Au:
            vm->cpu.ip = 0x027Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x027Du; break;
        case 0x027Du:
            vm->cpu.ip = 0x027Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x027Eu; break;
        case 0x027Eu:
            vm->cpu.ip = 0x027Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x0281u; break;
        case 0x0281u:
            vm->cpu.ip = 0x0281u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0282u; break;
        case 0x0282u:
            vm->cpu.ip = 0x0282u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            vm->cpu.di = (uint16_t)(0x0060u);
            pc = 0x0286u; break;
        case 0x0286u:
            vm->cpu.ip = 0x0286u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0287u; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0288u; break;
        case 0x0288u:
            vm->cpu.ip = 0x0288u;
            st = pr_vm_call_far(vm, 0x028Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            st = pr_vm_call_far(vm, 0x0292u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0292u:
            vm->cpu.ip = 0x0292u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0294u; break;
        case 0x0294u:
            vm->cpu.ip = 0x0294u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0295u; break;
        case 0x0295u:
            vm->cpu.ip = 0x0295u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0297u; break;
        case 0x0297u:
            vm->cpu.ip = 0x0297u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0298u; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x029Au; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x029Bu; break;
        case 0x029Bu:
            vm->cpu.ip = 0x029Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x029Fu; break;
        case 0x029Fu:
            vm->cpu.ip = 0x029Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02A0u; break;
        case 0x02A0u:
            vm->cpu.ip = 0x02A0u;
            vm->cpu.di = (uint16_t)(0x006Au);
            pc = 0x02A3u; break;
        case 0x02A3u:
            vm->cpu.ip = 0x02A3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02A4u; break;
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02A5u; break;
        case 0x02A5u:
            vm->cpu.ip = 0x02A5u;
            st = pr_vm_call_far(vm, 0x02AAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02AAu:
            vm->cpu.ip = 0x02AAu;
            st = pr_vm_call_far(vm, 0x02AFu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02AFu:
            vm->cpu.ip = 0x02AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x02B1u; break;
        case 0x02B1u:
            vm->cpu.ip = 0x02B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B2u; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x02B7u; break;
        case 0x02B7u:
            vm->cpu.ip = 0x02B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B8u; break;
        case 0x02B8u:
            vm->cpu.ip = 0x02B8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x02BBu; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02BCu; break;
        case 0x02BCu:
            vm->cpu.ip = 0x02BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            vm->cpu.di = (uint16_t)(0x0073u);
            pc = 0x02C0u; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02C1u; break;
        case 0x02C1u:
            vm->cpu.ip = 0x02C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            st = pr_vm_call_far(vm, 0x02C7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02C7u:
            vm->cpu.ip = 0x02C7u;
            st = pr_vm_call_far(vm, 0x02CCu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02CCu:
            vm->cpu.ip = 0x02CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x02D1u; break;
        case 0x02D1u:
            vm->cpu.ip = 0x02D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x02D4u; break;
        case 0x02D4u:
            vm->cpu.ip = 0x02D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02D9u; break;
        case 0x02D9u:
            vm->cpu.ip = 0x02D9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            vm->cpu.di = (uint16_t)(0x0098u);
            pc = 0x02DDu; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            st = pr_vm_call_far(vm, 0x02E4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            st = pr_vm_call_far(vm, 0x02E9u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x02EEu; break;
        case 0x02EEu:
            vm->cpu.ip = 0x02EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02EFu; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            vm->cpu.di = (uint16_t)(0x00A9u);
            pc = 0x02FAu; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02FBu; break;
        case 0x02FBu:
            vm->cpu.ip = 0x02FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02FCu; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            st = pr_vm_call_far(vm, 0x0301u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0301u:
            vm->cpu.ip = 0x0301u;
            st = pr_vm_call_far(vm, 0x0306u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0308u; break;
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x030Eu; break;
        case 0x030Eu:
            vm->cpu.ip = 0x030Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0312u; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            vm->cpu.di = (uint16_t)(0x00BEu);
            pc = 0x0317u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0318u; break;
        case 0x0318u:
            vm->cpu.ip = 0x0318u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0319u; break;
        case 0x0319u:
            vm->cpu.ip = 0x0319u;
            st = pr_vm_call_far(vm, 0x031Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            st = pr_vm_call_far(vm, 0x0323u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0329u; break;
        case 0x0329u:
            vm->cpu.ip = 0x0329u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x032Cu; break;
        case 0x032Cu:
            vm->cpu.ip = 0x032Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x032Fu; break;
        case 0x032Fu:
            vm->cpu.ip = 0x032Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0330u; break;
        case 0x0330u:
            vm->cpu.ip = 0x0330u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            vm->cpu.di = (uint16_t)(0x00CAu);
            pc = 0x0334u; break;
        case 0x0334u:
            vm->cpu.ip = 0x0334u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0335u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0336u; break;
        case 0x0336u:
            vm->cpu.ip = 0x0336u;
            st = pr_vm_call_far(vm, 0x033Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x033Bu:
            vm->cpu.ip = 0x033Bu;
            st = pr_vm_call_far(vm, 0x0340u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0340u:
            vm->cpu.ip = 0x0340u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0342u; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0343u; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0346u; break;
        case 0x0346u:
            vm->cpu.ip = 0x0346u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0348u; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0349u; break;
        case 0x0349u:
            vm->cpu.ip = 0x0349u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x034Eu; break;
        case 0x034Eu:
            vm->cpu.ip = 0x034Eu;
            vm->cpu.di = (uint16_t)(0x00D7u);
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0352u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0353u; break;
        case 0x0353u:
            vm->cpu.ip = 0x0353u;
            st = pr_vm_call_far(vm, 0x0358u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            st = pr_vm_call_far(vm, 0x035Du, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x035Fu; break;
        case 0x035Fu:
            vm->cpu.ip = 0x035Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0360u; break;
        case 0x0360u:
            vm->cpu.ip = 0x0360u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0362u; break;
        case 0x0362u:
            vm->cpu.ip = 0x0362u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0365u; break;
        case 0x0365u:
            vm->cpu.ip = 0x0365u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0366u; break;
        case 0x0366u:
            vm->cpu.ip = 0x0366u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x036Au; break;
        case 0x036Au:
            vm->cpu.ip = 0x036Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            vm->cpu.di = (uint16_t)(0x00E0u);
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x036Fu; break;
        case 0x036Fu:
            vm->cpu.ip = 0x036Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0370u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            st = pr_vm_call_far(vm, 0x0375u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0375u:
            vm->cpu.ip = 0x0375u;
            st = pr_vm_call_far(vm, 0x037Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x037Cu; break;
        case 0x037Cu:
            vm->cpu.ip = 0x037Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0380u; break;
        case 0x0380u:
            vm->cpu.ip = 0x0380u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0382u; break;
        case 0x0382u:
            vm->cpu.ip = 0x0382u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0383u; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0387u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0388u; break;
        case 0x0388u:
            vm->cpu.ip = 0x0388u;
            vm->cpu.di = (uint16_t)(0x00CAu);
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x038Cu; break;
        case 0x038Cu:
            vm->cpu.ip = 0x038Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            st = pr_vm_call_far(vm, 0x0392u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            st = pr_vm_call_far(vm, 0x0397u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0399u; break;
        case 0x0399u:
            vm->cpu.ip = 0x0399u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x039Fu; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03A0u; break;
        case 0x03A0u:
            vm->cpu.ip = 0x03A0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03A4u; break;
        case 0x03A4u:
            vm->cpu.ip = 0x03A4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03A5u; break;
        case 0x03A5u:
            vm->cpu.ip = 0x03A5u;
            vm->cpu.di = (uint16_t)(0x00EDu);
            pc = 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03A9u; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            st = pr_vm_call_far(vm, 0x03AFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03AFu:
            vm->cpu.ip = 0x03AFu;
            st = pr_vm_call_far(vm, 0x03B4u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x03B6u; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x03B9u; break;
        case 0x03B9u:
            vm->cpu.ip = 0x03B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03BAu; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x03BCu; break;
        case 0x03BCu:
            vm->cpu.ip = 0x03BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x03C0u; break;
        case 0x03C0u:
            vm->cpu.ip = 0x03C0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            vm->cpu.di = (uint16_t)(0x00F8u);
            pc = 0x03C5u; break;
        case 0x03C5u:
            vm->cpu.ip = 0x03C5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            st = pr_vm_call_far(vm, 0x03CCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            st = pr_vm_call_far(vm, 0x03D1u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03D1u:
            vm->cpu.ip = 0x03D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x03D3u; break;
        case 0x03D3u:
            vm->cpu.ip = 0x03D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03D4u; break;
        case 0x03D4u:
            vm->cpu.ip = 0x03D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03D7u; break;
        case 0x03D7u:
            vm->cpu.ip = 0x03D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03DAu; break;
        case 0x03DAu:
            vm->cpu.ip = 0x03DAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03DFu; break;
        case 0x03DFu:
            vm->cpu.ip = 0x03DFu;
            vm->cpu.di = (uint16_t)(0x0104u);
            pc = 0x03E2u; break;
        case 0x03E2u:
            vm->cpu.ip = 0x03E2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03E3u; break;
        case 0x03E3u:
            vm->cpu.ip = 0x03E3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03E4u; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            st = pr_vm_call_far(vm, 0x03E9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            st = pr_vm_call_far(vm, 0x03EEu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x03F6u; break;
        case 0x03F6u:
            vm->cpu.ip = 0x03F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F7u; break;
        case 0x03F7u:
            vm->cpu.ip = 0x03F7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x03FAu; break;
        case 0x03FAu:
            vm->cpu.ip = 0x03FAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03FBu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03FCu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            vm->cpu.di = (uint16_t)(0x00EDu);
            pc = 0x03FFu; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0401u; break;
        case 0x0401u:
            vm->cpu.ip = 0x0401u;
            st = pr_vm_call_far(vm, 0x0406u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            st = pr_vm_call_far(vm, 0x040Bu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x040Du; break;
        case 0x040Du:
            vm->cpu.ip = 0x040Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x040Eu; break;
        case 0x040Eu:
            vm->cpu.ip = 0x040Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0414u; break;
        case 0x0414u:
            vm->cpu.ip = 0x0414u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0418u; break;
        case 0x0418u:
            vm->cpu.ip = 0x0418u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            vm->cpu.di = (uint16_t)(0x010Fu);
            pc = 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            st = pr_vm_call_far(vm, 0x0423u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0423u:
            vm->cpu.ip = 0x0423u;
            st = pr_vm_call_far(vm, 0x0428u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x042Au; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x042Bu; break;
        case 0x042Bu:
            vm->cpu.ip = 0x042Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x042Du; break;
        case 0x042Du:
            vm->cpu.ip = 0x042Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0431u; break;
        case 0x0431u:
            vm->cpu.ip = 0x0431u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x0434u; break;
        case 0x0434u:
            vm->cpu.ip = 0x0434u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0435u; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            vm->cpu.di = (uint16_t)(0x0119u);
            pc = 0x0439u; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x043Bu; break;
        case 0x043Bu:
            vm->cpu.ip = 0x043Bu;
            st = pr_vm_call_far(vm, 0x0440u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            st = pr_vm_call_far(vm, 0x0445u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0448u; break;
        case 0x0448u:
            vm->cpu.ip = 0x0448u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x044Au; break;
        case 0x044Au:
            vm->cpu.ip = 0x044Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Eu; break;
        case 0x044Eu:
            vm->cpu.ip = 0x044Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0452u; break;
        case 0x0452u:
            vm->cpu.ip = 0x0452u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            vm->cpu.di = (uint16_t)(0x0127u);
            pc = 0x0456u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0458u; break;
        case 0x0458u:
            vm->cpu.ip = 0x0458u;
            st = pr_vm_call_far(vm, 0x045Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            st = pr_vm_call_far(vm, 0x0462u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0465u; break;
        case 0x0465u:
            vm->cpu.ip = 0x0465u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0467u; break;
        case 0x0467u:
            vm->cpu.ip = 0x0467u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x046Au; break;
        case 0x046Au:
            vm->cpu.ip = 0x046Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Bu; break;
        case 0x046Bu:
            vm->cpu.ip = 0x046Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            vm->cpu.di = (uint16_t)(0x0139u);
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            st = pr_vm_call_far(vm, 0x047Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            st = pr_vm_call_far(vm, 0x047Fu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0481u; break;
        case 0x0481u:
            vm->cpu.ip = 0x0481u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0482u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0484u; break;
        case 0x0484u:
            vm->cpu.ip = 0x0484u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0487u; break;
        case 0x0487u:
            vm->cpu.ip = 0x0487u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0488u; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x048Bu; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            vm->cpu.di = (uint16_t)(0x0142u);
            pc = 0x0490u; break;
        case 0x0490u:
            vm->cpu.ip = 0x0490u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0491u; break;
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0492u; break;
        case 0x0492u:
            vm->cpu.ip = 0x0492u;
            st = pr_vm_call_far(vm, 0x0497u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0497u:
            vm->cpu.ip = 0x0497u;
            st = pr_vm_call_far(vm, 0x049Cu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x04A1u; break;
        case 0x04A1u:
            vm->cpu.ip = 0x04A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x04A4u; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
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
            vm->cpu.di = (uint16_t)(0x014Eu);
            pc = 0x04ADu; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04AEu; break;
        case 0x04AEu:
            vm->cpu.ip = 0x04AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04AFu; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            st = pr_vm_call_far(vm, 0x04B4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            st = pr_vm_call_far(vm, 0x04B9u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BCu; break;
        case 0x04BCu:
            vm->cpu.ip = 0x04BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x04BEu; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BFu; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04C6u; break;
        case 0x04C6u:
            vm->cpu.ip = 0x04C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C7u; break;
        case 0x04C7u:
            vm->cpu.ip = 0x04C7u;
            vm->cpu.di = (uint16_t)(0x0104u);
            pc = 0x04CAu; break;
        case 0x04CAu:
            vm->cpu.ip = 0x04CAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            st = pr_vm_call_far(vm, 0x04D1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            st = pr_vm_call_far(vm, 0x04D6u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x10u));
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x04DEu; break;
        case 0x04DEu:
            vm->cpu.ip = 0x04DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x04E2u; break;
        case 0x04E2u:
            vm->cpu.ip = 0x04E2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04E4u; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            vm->cpu.di = (uint16_t)(0x0159u);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            st = pr_vm_call_far(vm, 0x04EEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            st = pr_vm_call_far(vm, 0x04F3u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x04F5u; break;
        case 0x04F5u:
            vm->cpu.ip = 0x04F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F6u; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x10u));
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F9u; break;
        case 0x04F9u:
            vm->cpu.ip = 0x04F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04FCu; break;
        case 0x04FCu:
            vm->cpu.ip = 0x04FCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0501u; break;
        case 0x0501u:
            vm->cpu.ip = 0x0501u;
            vm->cpu.di = (uint16_t)(0x0167u);
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0505u; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0506u; break;
        case 0x0506u:
            vm->cpu.ip = 0x0506u;
            st = pr_vm_call_far(vm, 0x050Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            st = pr_vm_call_far(vm, 0x0510u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0512u; break;
        case 0x0512u:
            vm->cpu.ip = 0x0512u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0513u; break;
        case 0x0513u:
            vm->cpu.ip = 0x0513u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0516u; break;
        case 0x0516u:
            vm->cpu.ip = 0x0516u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0518u; break;
        case 0x0518u:
            vm->cpu.ip = 0x0518u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0519u; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x051Du; break;
        case 0x051Du:
            vm->cpu.ip = 0x051Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x051Eu; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            vm->cpu.di = (uint16_t)(0x0175u);
            pc = 0x0521u; break;
        case 0x0521u:
            vm->cpu.ip = 0x0521u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0523u; break;
        case 0x0523u:
            vm->cpu.ip = 0x0523u;
            st = pr_vm_call_far(vm, 0x0528u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            st = pr_vm_call_far(vm, 0x052Du, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x052Fu; break;
        case 0x052Fu:
            vm->cpu.ip = 0x052Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0532u; break;
        case 0x0532u:
            vm->cpu.ip = 0x0532u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0536u; break;
        case 0x0536u:
            vm->cpu.ip = 0x0536u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x053Au; break;
        case 0x053Au:
            vm->cpu.ip = 0x053Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            vm->cpu.di = (uint16_t)(0x0184u);
            pc = 0x053Eu; break;
        case 0x053Eu:
            vm->cpu.ip = 0x053Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0540u; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            st = pr_vm_call_far(vm, 0x0545u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            st = pr_vm_call_far(vm, 0x054Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x054Au:
            vm->cpu.ip = 0x054Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x054Cu; break;
        case 0x054Cu:
            vm->cpu.ip = 0x054Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0550u; break;
        case 0x0550u:
            vm->cpu.ip = 0x0550u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0552u; break;
        case 0x0552u:
            vm->cpu.ip = 0x0552u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0556u; break;
        case 0x0556u:
            vm->cpu.ip = 0x0556u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0558u; break;
        case 0x0558u:
            vm->cpu.ip = 0x0558u;
            vm->cpu.di = (uint16_t)(0x0191u);
            pc = 0x055Bu; break;
        case 0x055Bu:
            vm->cpu.ip = 0x055Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x055Cu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x055Du; break;
        case 0x055Du:
            vm->cpu.ip = 0x055Du;
            st = pr_vm_call_far(vm, 0x0562u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            st = pr_vm_call_far(vm, 0x0567u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x056Du; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0570u; break;
        case 0x0570u:
            vm->cpu.ip = 0x0570u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x0573u; break;
        case 0x0573u:
            vm->cpu.ip = 0x0573u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0574u; break;
        case 0x0574u:
            vm->cpu.ip = 0x0574u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            vm->cpu.di = (uint16_t)(0x01A1u);
            pc = 0x0578u; break;
        case 0x0578u:
            vm->cpu.ip = 0x0578u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0579u; break;
        case 0x0579u:
            vm->cpu.ip = 0x0579u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            st = pr_vm_call_far(vm, 0x057Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            st = pr_vm_call_far(vm, 0x0584u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0584u:
            vm->cpu.ip = 0x0584u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Au; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x0590u; break;
        case 0x0590u:
            vm->cpu.ip = 0x0590u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0592u; break;
        case 0x0592u:
            vm->cpu.ip = 0x0592u;
            vm->cpu.di = (uint16_t)(0x0167u);
            pc = 0x0595u; break;
        case 0x0595u:
            vm->cpu.ip = 0x0595u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            st = pr_vm_call_far(vm, 0x059Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            st = pr_vm_call_far(vm, 0x05A1u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x05A6u; break;
        case 0x05A6u:
            vm->cpu.ip = 0x05A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x05A9u; break;
        case 0x05A9u:
            vm->cpu.ip = 0x05A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05AAu; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x05ADu; break;
        case 0x05ADu:
            vm->cpu.ip = 0x05ADu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            vm->cpu.di = (uint16_t)(0x01ACu);
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            st = pr_vm_call_far(vm, 0x05B9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            st = pr_vm_call_far(vm, 0x05BEu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x05C3u; break;
        case 0x05C3u:
            vm->cpu.ip = 0x05C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05CBu; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            vm->cpu.di = (uint16_t)(0x01BEu);
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            st = pr_vm_call_far(vm, 0x05D6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05D6u:
            vm->cpu.ip = 0x05D6u;
            st = pr_vm_call_far(vm, 0x05DBu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05DBu:
            vm->cpu.ip = 0x05DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x05DDu; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05DEu; break;
        case 0x05DEu:
            vm->cpu.ip = 0x05DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x05E3u; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E4u; break;
        case 0x05E4u:
            vm->cpu.ip = 0x05E4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE5u));
            pc = 0x05E7u; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05E8u; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            vm->cpu.di = (uint16_t)(0x01C7u);
            pc = 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            st = pr_vm_call_far(vm, 0x05F3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            st = pr_vm_call_far(vm, 0x05F8u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05F8u:
            vm->cpu.ip = 0x05F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x05FDu; break;
        case 0x05FDu:
            vm->cpu.ip = 0x05FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0601u; break;
        case 0x0601u:
            vm->cpu.ip = 0x0601u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0605u; break;
        case 0x0605u:
            vm->cpu.ip = 0x0605u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            vm->cpu.di = (uint16_t)(0x01E2u);
            pc = 0x0609u; break;
        case 0x0609u:
            vm->cpu.ip = 0x0609u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            st = pr_vm_call_far(vm, 0x0610u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            st = pr_vm_call_far(vm, 0x0615u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0619u; break;
        case 0x0619u:
            vm->cpu.ip = 0x0619u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            st = pr_vm_call_near(vm, 0x061Du, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x061Du:
            vm->cpu.ip = 0x061Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x061Fu; break;
        case 0x061Fu:
            vm->cpu.ip = 0x061Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0017_0206(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0017u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0017_0206(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
