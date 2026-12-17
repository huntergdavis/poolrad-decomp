#include "poolrad/batch16a_vm.h"

/* OVL_0036_002D: canonical_seg=0x0036 entry=0x002D reachable_end=0x0615 (1512 code B, 1512 bound B) */
pr_vm_status pr_vm_body_ovl_0036_002d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x002Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x002Eu; break;
        case 0x002Eu:
            vm->cpu.ip = 0x002Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0030u; break;
        case 0x0030u:
            vm->cpu.ip = 0x0030u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0206u));
            pc = 0x0034u; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x0037u; break;
        case 0x0037u:
            vm->cpu.ip = 0x0037u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0038u; break;
        case 0x0038u:
            vm->cpu.ip = 0x0038u;
            st = pr_vm_call_far(vm, 0x003Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49D2u), (uint16_t)(vm->cpu.ax));
            pc = 0x0040u; break;
        case 0x0040u:
            vm->cpu.ip = 0x0040u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49D4u), (uint16_t)(vm->cpu.dx));
            pc = 0x0044u; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            st = pr_vm_call_far(vm, 0x004Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49D6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0050u; break;
        case 0x0050u:
            vm->cpu.ip = 0x0050u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49D8u), (uint16_t)(vm->cpu.dx));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            vm->cpu.ax = (uint16_t)(0x0400u);
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            st = pr_vm_call_far(vm, 0x005Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x005Du:
            vm->cpu.ip = 0x005Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49DAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0060u; break;
        case 0x0060u:
            vm->cpu.ip = 0x0060u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49DCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0064u; break;
        case 0x0064u:
            vm->cpu.ip = 0x0064u;
            vm->cpu.ax = (uint16_t)(0x1E00u);
            pc = 0x0067u; break;
        case 0x0067u:
            vm->cpu.ip = 0x0067u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            st = pr_vm_call_far(vm, 0x006Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49DEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49E0u), (uint16_t)(vm->cpu.dx));
            pc = 0x0074u; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            vm->cpu.ax = (uint16_t)(0x0588u);
            pc = 0x0077u; break;
        case 0x0077u:
            vm->cpu.ip = 0x0077u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0078u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            st = pr_vm_call_far(vm, 0x007Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5E20u), (uint16_t)(vm->cpu.ax));
            pc = 0x0080u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5E22u), (uint16_t)(vm->cpu.dx));
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            vm->cpu.ax = (uint16_t)(0x0924u);
            pc = 0x0087u; break;
        case 0x0087u:
            vm->cpu.ip = 0x0087u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0088u; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            st = pr_vm_call_far(vm, 0x008Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x008Du:
            vm->cpu.ip = 0x008Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6A58u), (uint16_t)(vm->cpu.ax));
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6A5Au), (uint16_t)(vm->cpu.dx));
            pc = 0x0094u; break;
        case 0x0094u:
            vm->cpu.ip = 0x0094u;
            vm->cpu.ax = (uint16_t)(0x0400u);
            pc = 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0098u; break;
        case 0x0098u:
            vm->cpu.ip = 0x0098u;
            st = pr_vm_call_far(vm, 0x009Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6A5Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6A5Eu), (uint16_t)(vm->cpu.dx));
            pc = 0x00A4u; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00A8u; break;
        case 0x00A8u:
            vm->cpu.ip = 0x00A8u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x00ABu; break;
        case 0x00ABu:
            vm->cpu.ip = 0x00ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x00AEu; break;
        case 0x00AEu:
            vm->cpu.ip = 0x00AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00AFu; break;
        case 0x00AFu:
            vm->cpu.ip = 0x00AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            vm->cpu.di = (uint16_t)(0x5E4Eu);
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x00B6u; break;
        case 0x00B6u:
            vm->cpu.ip = 0x00B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00B7u; break;
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            st = pr_vm_call_far(vm, 0x00BCu, 0x0464u, 0x248Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            vm->cpu.ax = (uint16_t)(0x00A8u);
            pc = 0x00BFu; break;
        case 0x00BFu:
            vm->cpu.ip = 0x00BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            vm->cpu.ax = (uint16_t)(0x0015u);
            pc = 0x00C3u; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00C4u; break;
        case 0x00C4u:
            vm->cpu.ip = 0x00C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00C9u; break;
        case 0x00C9u:
            vm->cpu.ip = 0x00C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            vm->cpu.di = (uint16_t)(0x4A20u);
            pc = 0x00CDu; break;
        case 0x00CDu:
            vm->cpu.ip = 0x00CDu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00CFu; break;
        case 0x00CFu:
            vm->cpu.ip = 0x00CFu;
            st = pr_vm_call_far(vm, 0x00D4u, 0x0464u, 0x248Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00D4u:
            vm->cpu.ip = 0x00D4u;
            vm->cpu.ax = (uint16_t)(0x0018u);
            pc = 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00D8u; break;
        case 0x00D8u:
            vm->cpu.ip = 0x00D8u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00DCu; break;
        case 0x00DCu:
            vm->cpu.ip = 0x00DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x00DEu; break;
        case 0x00DEu:
            vm->cpu.ip = 0x00DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            vm->cpu.di = (uint16_t)(0x4A24u);
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00E7u; break;
        case 0x00E7u:
            vm->cpu.ip = 0x00E7u;
            st = pr_vm_call_far(vm, 0x00ECu, 0x0464u, 0x248Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            vm->cpu.di = (uint16_t)(0x4A28u);
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            vm->cpu.ax = (uint16_t)(0x00A8u);
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F5u; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00F7u; break;
        case 0x00F7u:
            vm->cpu.ip = 0x00F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            st = pr_vm_call_far(vm, 0x00FDu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            vm->cpu.di = (uint16_t)(0x4AD0u);
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0101u; break;
        case 0x0101u:
            vm->cpu.ip = 0x0101u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0102u; break;
        case 0x0102u:
            vm->cpu.ip = 0x0102u;
            vm->cpu.ax = (uint16_t)(0x0150u);
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0106u; break;
        case 0x0106u:
            vm->cpu.ip = 0x0106u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0108u; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            st = pr_vm_call_far(vm, 0x010Eu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            vm->cpu.di = (uint16_t)(0x4C20u);
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0112u; break;
        case 0x0112u:
            vm->cpu.ip = 0x0112u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0113u; break;
        case 0x0113u:
            vm->cpu.ip = 0x0113u;
            vm->cpu.ax = (uint16_t)(0x0150u);
            pc = 0x0116u; break;
        case 0x0116u:
            vm->cpu.ip = 0x0116u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0117u; break;
        case 0x0117u:
            vm->cpu.ip = 0x0117u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0119u; break;
        case 0x0119u:
            vm->cpu.ip = 0x0119u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x011Au; break;
        case 0x011Au:
            vm->cpu.ip = 0x011Au;
            st = pr_vm_call_far(vm, 0x011Fu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            vm->cpu.di = (uint16_t)(0x4D70u);
            pc = 0x0122u; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0124u; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            vm->cpu.ax = (uint16_t)(0x0150u);
            pc = 0x0127u; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x012Au; break;
        case 0x012Au:
            vm->cpu.ip = 0x012Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            st = pr_vm_call_far(vm, 0x0130u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x465Cu), (uint8_t)(0x00u));
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            pc = 0x013Bu; break;
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x013Bu; break;
        case 0x013Bu:
            vm->cpu.ip = 0x013Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x013Eu; break;
        case 0x013Eu:
            vm->cpu.ip = 0x013Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_shr8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x0140u; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0165u : 0x0142u; break;
        case 0x0142u:
            vm->cpu.ip = 0x0142u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0145u; break;
        case 0x0145u:
            vm->cpu.ip = 0x0145u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0147u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x014Du; break;
        case 0x014Du:
            vm->cpu.ip = 0x014Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x014Fu; break;
        case 0x014Fu:
            vm->cpu.ip = 0x014Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0xBA00u));
            pc = 0x0154u; break;
        case 0x0154u:
            vm->cpu.ip = 0x0154u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0159u; break;
        case 0x0159u:
            vm->cpu.ip = 0x0159u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x015Bu; break;
        case 0x015Bu:
            vm->cpu.ip = 0x015Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x015Du; break;
        case 0x015Du:
            vm->cpu.ip = 0x015Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x015Fu; break;
        case 0x015Fu:
            vm->cpu.ip = 0x015Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4EC0u), (uint16_t)(vm->cpu.dx));
            pc = 0x0163u; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            pc = 0x0186u; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x016Au; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x016Cu; break;
        case 0x016Cu:
            vm->cpu.ip = 0x016Cu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0170u; break;
        case 0x0170u:
            vm->cpu.ip = 0x0170u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0172u; break;
        case 0x0172u:
            vm->cpu.ip = 0x0172u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x0174u; break;
        case 0x0174u:
            vm->cpu.ip = 0x0174u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0xB800u));
            pc = 0x0177u; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0179u; break;
        case 0x0179u:
            vm->cpu.ip = 0x0179u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x017Cu; break;
        case 0x017Cu:
            vm->cpu.ip = 0x017Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0180u; break;
        case 0x0180u:
            vm->cpu.ip = 0x0180u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0182u; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4EC0u), (uint16_t)(vm->cpu.dx));
            pc = 0x0186u; break;
        case 0x0186u:
            vm->cpu.ip = 0x0186u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0189u; break;
        case 0x0189u:
            vm->cpu.ip = 0x0189u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            vm->cpu.dx = (uint16_t)(0x0028u);
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0192u; break;
        case 0x0192u:
            vm->cpu.ip = 0x0192u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0195u; break;
        case 0x0195u:
            vm->cpu.ip = 0x0195u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0197u; break;
        case 0x0197u:
            vm->cpu.ip = 0x0197u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x019Bu; break;
        case 0x019Bu:
            vm->cpu.ip = 0x019Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5050u), (uint16_t)(vm->cpu.dx));
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x01A2u; break;
        case 0x01A2u:
            vm->cpu.ip = 0x01A2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_vm_cwd(vm);
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x01AAu; break;
        case 0x01AAu:
            vm->cpu.ip = 0x01AAu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x01ABu; break;
        case 0x01ABu:
            vm->cpu.ip = 0x01ABu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0000u);
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x01D2u : 0x01B0u; break;
        case 0x01B0u:
            vm->cpu.ip = 0x01B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x01B3u; break;
        case 0x01B3u:
            vm->cpu.ip = 0x01B3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x01B7u; break;
        case 0x01B7u:
            vm->cpu.ip = 0x01B7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x01B9u; break;
        case 0x01B9u:
            vm->cpu.ip = 0x01B9u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x01BCu; break;
        case 0x01BCu:
            vm->cpu.ip = 0x01BCu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0xB800u));
            pc = 0x01C1u; break;
        case 0x01C1u:
            vm->cpu.ip = 0x01C1u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x01C3u; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x01C6u; break;
        case 0x01C6u:
            vm->cpu.ip = 0x01C6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01C8u; break;
        case 0x01C8u:
            vm->cpu.ip = 0x01C8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01CAu; break;
        case 0x01CAu:
            vm->cpu.ip = 0x01CAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x51E0u), (uint16_t)(vm->cpu.dx));
            pc = 0x01D0u; break;
        case 0x01D0u:
            vm->cpu.ip = 0x01D0u;
            pc = 0x0245u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0001u);
            pc = 0x01D5u; break;
        case 0x01D5u:
            vm->cpu.ip = 0x01D5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x01F9u : 0x01D7u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x01DAu; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01DCu; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x01E0u; break;
        case 0x01E0u:
            vm->cpu.ip = 0x01E0u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x01E3u; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0xBA00u));
            pc = 0x01E8u; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x01EAu; break;
        case 0x01EAu:
            vm->cpu.ip = 0x01EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01EFu; break;
        case 0x01EFu:
            vm->cpu.ip = 0x01EFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x01F3u; break;
        case 0x01F3u:
            vm->cpu.ip = 0x01F3u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x51E0u), (uint16_t)(vm->cpu.dx));
            pc = 0x01F7u; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            pc = 0x0245u; break;
        case 0x01F9u:
            vm->cpu.ip = 0x01F9u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0002u);
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0220u : 0x01FEu; break;
        case 0x01FEu:
            vm->cpu.ip = 0x01FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0203u; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0205u; break;
        case 0x0205u:
            vm->cpu.ip = 0x0205u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0xBC00u));
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0211u; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x021Au; break;
        case 0x021Au:
            vm->cpu.ip = 0x021Au;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x51E0u), (uint16_t)(vm->cpu.dx));
            pc = 0x021Eu; break;
        case 0x021Eu:
            vm->cpu.ip = 0x021Eu;
            pc = 0x0245u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0003u);
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0245u : 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x022Au; break;
        case 0x022Au:
            vm->cpu.ip = 0x022Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x022Cu; break;
        case 0x022Cu:
            vm->cpu.ip = 0x022Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x022Eu; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x0231u; break;
        case 0x0231u:
            vm->cpu.ip = 0x0231u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0233u; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0xBE00u));
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x023Fu; break;
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0241u; break;
        case 0x0241u:
            vm->cpu.ip = 0x0241u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x51E0u), (uint16_t)(vm->cpu.dx));
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xC7u); }
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            pc = pr_cc_e(&vm->cpu) ? 0x024Fu : 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            pc = 0x0137u; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            vm->cpu.di = (uint16_t)(0x5E3Au);
            pc = 0x0252u; break;
        case 0x0252u:
            vm->cpu.ip = 0x0252u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            vm->cpu.ax = (uint16_t)(0x0014u);
            pc = 0x0257u; break;
        case 0x0257u:
            vm->cpu.ip = 0x0257u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0258u; break;
        case 0x0258u:
            vm->cpu.ip = 0x0258u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x025Bu; break;
        case 0x025Bu:
            vm->cpu.ip = 0x025Bu;
            st = pr_vm_call_far(vm, 0x0260u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0260u:
            vm->cpu.ip = 0x0260u;
            vm->cpu.di = (uint16_t)(0x5E52u);
            pc = 0x0263u; break;
        case 0x0263u:
            vm->cpu.ip = 0x0263u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0264u; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x026Cu; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            st = pr_vm_call_far(vm, 0x0271u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0275u; break;
        case 0x0275u:
            vm->cpu.ip = 0x0275u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0276u; break;
        case 0x0276u:
            vm->cpu.ip = 0x0276u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x027Au; break;
        case 0x027Au:
            vm->cpu.ip = 0x027Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x027Du; break;
        case 0x027Du:
            vm->cpu.ip = 0x027Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x027Eu; break;
        case 0x027Eu:
            vm->cpu.ip = 0x027Eu;
            st = pr_vm_call_far(vm, 0x0283u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0287u; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0288u; break;
        case 0x0288u:
            vm->cpu.ip = 0x0288u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0289u; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x028Cu; break;
        case 0x028Cu:
            vm->cpu.ip = 0x028Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x028Du; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x028Fu; break;
        case 0x028Fu:
            vm->cpu.ip = 0x028Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0290u; break;
        case 0x0290u:
            vm->cpu.ip = 0x0290u;
            st = pr_vm_call_far(vm, 0x0295u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0295u:
            vm->cpu.ip = 0x0295u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DAu)));
            pc = 0x0299u; break;
        case 0x0299u:
            vm->cpu.ip = 0x0299u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x029Au; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x029Bu; break;
        case 0x029Bu:
            vm->cpu.ip = 0x029Bu;
            vm->cpu.ax = (uint16_t)(0x0400u);
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x029Fu; break;
        case 0x029Fu:
            vm->cpu.ip = 0x029Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02A1u; break;
        case 0x02A1u:
            vm->cpu.ip = 0x02A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02A2u; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            st = pr_vm_call_far(vm, 0x02A7u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DEu)));
            pc = 0x02ABu; break;
        case 0x02ABu:
            vm->cpu.ip = 0x02ABu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02ADu; break;
        case 0x02ADu:
            vm->cpu.ip = 0x02ADu;
            vm->cpu.ax = (uint16_t)(0x1E00u);
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B1u; break;
        case 0x02B1u:
            vm->cpu.ip = 0x02B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02B3u; break;
        case 0x02B3u:
            vm->cpu.ip = 0x02B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            st = pr_vm_call_far(vm, 0x02B9u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02B9u:
            vm->cpu.ip = 0x02B9u;
            vm->cpu.di = (uint16_t)(0x5E5Au);
            pc = 0x02BCu; break;
        case 0x02BCu:
            vm->cpu.ip = 0x02BCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02BEu; break;
        case 0x02BEu:
            vm->cpu.ip = 0x02BEu;
            vm->cpu.ax = (uint16_t)(0x00D0u);
            pc = 0x02C1u; break;
        case 0x02C1u:
            vm->cpu.ip = 0x02C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02C4u; break;
        case 0x02C4u:
            vm->cpu.ip = 0x02C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C5u; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            st = pr_vm_call_far(vm, 0x02CAu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02CAu:
            vm->cpu.ip = 0x02CAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x465Cu), (uint8_t)(0x01u));
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            pc = 0x02D5u; break;
        case 0x02D1u:
            vm->cpu.ip = 0x02D1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02DCu; break;
        case 0x02DCu:
            vm->cpu.ip = 0x02DCu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x02E0u; break;
        case 0x02E0u:
            vm->cpu.ip = 0x02E0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AFBu), (uint8_t)(0xFFu));
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02EEu; break;
        case 0x02EEu:
            vm->cpu.ip = 0x02EEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x02F4u; break;
        case 0x02F4u:
            vm->cpu.ip = 0x02F4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x02F8u; break;
        case 0x02F8u:
            vm->cpu.ip = 0x02F8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x02FAu; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x02FEu; break;
        case 0x02FEu:
            vm->cpu.ip = 0x02FEu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0302u; break;
        case 0x0302u:
            vm->cpu.ip = 0x0302u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0307u; break;
        case 0x0307u:
            vm->cpu.ip = 0x0307u;
            pc = pr_cc_ne(&vm->cpu) ? 0x02D1u : 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x030Du; break;
        case 0x030Du:
            vm->cpu.ip = 0x030Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x030Eu; break;
        case 0x030Eu:
            vm->cpu.ip = 0x030Eu;
            vm->cpu.ax = (uint16_t)(0x0042u);
            pc = 0x0311u; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0312u; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            st = pr_vm_call_far(vm, 0x031Au, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x031Cu; break;
        case 0x031Cu:
            vm->cpu.ip = 0x031Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.ax));
            pc = 0x0322u; break;
        case 0x0322u:
            vm->cpu.ip = 0x0322u;
            vm->cpu.di = (uint16_t)(0x6AADu);
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0327u; break;
        case 0x0327u:
            vm->cpu.ip = 0x0327u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x032Au; break;
        case 0x032Au:
            vm->cpu.ip = 0x032Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            st = pr_vm_call_far(vm, 0x0333u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0333u:
            vm->cpu.ip = 0x0333u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AADu), (uint8_t)(0x0Fu));
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu), (uint8_t)(0x01u));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(0x06u));
            pc = 0x0342u; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            vm->cpu.di = (uint16_t)(0x6DDEu);
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0346u; break;
        case 0x0346u:
            vm->cpu.ip = 0x0346u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0347u; break;
        case 0x0347u:
            vm->cpu.ip = 0x0347u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x034Bu; break;
        case 0x034Bu:
            vm->cpu.ip = 0x034Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x034Eu; break;
        case 0x034Eu:
            vm->cpu.ip = 0x034Eu;
            st = pr_vm_call_far(vm, 0x0353u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0353u:
            vm->cpu.ip = 0x0353u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0355u; break;
        case 0x0355u:
            vm->cpu.ip = 0x0355u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6AB2u), (uint16_t)(vm->cpu.ax));
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6AB4u), (uint16_t)(0x0001u));
            pc = 0x035Eu; break;
        case 0x035Eu:
            vm->cpu.ip = 0x035Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x465Cu), (uint8_t)(0x02u));
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            pc = 0x0369u; break;
        case 0x0365u:
            vm->cpu.ip = 0x0365u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0370u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0374u; break;
        case 0x0374u:
            vm->cpu.ip = 0x0374u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AAEu), (uint16_t)(0xFFFFu));
            pc = 0x037Au; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0381u; break;
        case 0x0381u:
            vm->cpu.ip = 0x0381u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0383u; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AB0u), (uint16_t)(0xFFFFu));
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0390u; break;
        case 0x0390u:
            vm->cpu.ip = 0x0390u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0365u : 0x0392u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F5u), (uint8_t)(0x01u));
            pc = 0x0397u; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F6u), (uint8_t)(0x01u));
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F7u), (uint8_t)(0x00u));
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4A00u), (uint8_t)(0x01u));
            pc = 0x03A6u; break;
        case 0x03A6u:
            vm->cpu.ip = 0x03A6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F8u), (uint8_t)(0x00u));
            pc = 0x03ABu; break;
        case 0x03ABu:
            vm->cpu.ip = 0x03ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49FBu), (uint16_t)(vm->cpu.ax));
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03B2u; break;
        case 0x03B2u:
            vm->cpu.ip = 0x03B2u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D96u), (uint16_t)(vm->cpu.ax));
            pc = 0x03B5u; break;
        case 0x03B5u:
            vm->cpu.ip = 0x03B5u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D98u), (uint16_t)(vm->cpu.ax));
            pc = 0x03B8u; break;
        case 0x03B8u:
            vm->cpu.ip = 0x03B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03BAu; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.ax));
            pc = 0x03C0u; break;
        case 0x03C0u:
            vm->cpu.ip = 0x03C0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49EDu), (uint16_t)(0x9900u));
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49E2u), (uint8_t)(0x01u));
            pc = 0x03CBu; break;
        case 0x03CBu:
            vm->cpu.ip = 0x03CBu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F4u), (uint8_t)(0x00u));
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5376u), (uint8_t)(0x01u));
            pc = 0x03D5u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5377u), (uint8_t)(0x01u));
            pc = 0x03DAu; break;
        case 0x03DAu:
            vm->cpu.ip = 0x03DAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x547Au), (uint16_t)(0x0001u));
            pc = 0x03E0u; break;
        case 0x03E0u:
            vm->cpu.ip = 0x03E0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5378u), (uint16_t)(0x0001u));
            pc = 0x03E6u; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AACu), (uint8_t)(0x00u));
            pc = 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F9u), (uint8_t)(0x01u));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FAu), (uint8_t)(0x01u));
            pc = 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03FBu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DDCu), (uint8_t)(0x00u));
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B29u), (uint16_t)(0x0001u));
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84D4u), (uint8_t)(0x00u));
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DDAu), (uint8_t)(0x00u));
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DDu), (uint8_t)(0x00u));
            pc = 0x041Au; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DEu), (uint8_t)(0x00u));
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DFu), (uint8_t)(0x00u));
            pc = 0x0424u; break;
        case 0x0424u:
            vm->cpu.ip = 0x0424u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x00u));
            pc = 0x0429u; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FFu), (uint8_t)(0x00u));
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5370u), (uint8_t)(0x01u));
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E3u), (uint8_t)(0x00u));
            pc = 0x0438u; break;
        case 0x0438u:
            vm->cpu.ip = 0x0438u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x557Cu), (uint8_t)(0x00u));
            pc = 0x043Du; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B0Au), (uint8_t)(0x00u));
            pc = 0x0442u; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B1Cu), (uint8_t)(0xFFu));
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x557Du), (uint8_t)(0x00u));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6F69u), (uint8_t)(0xE8u));
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6F68u), (uint8_t)(0xDBu));
            pc = 0x0456u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E9u), (uint8_t)(0x00u));
            pc = 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5374u), (uint16_t)(vm->cpu.ax));
            pc = 0x0460u; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x0463u; break;
        case 0x0463u:
            vm->cpu.ip = 0x0463u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            st = pr_vm_call_far(vm, 0x0469u, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            vm->cpu.di = (uint16_t)(0x547Cu);
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            vm->cpu.di = (uint16_t)(0x4661u);
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0472u; break;
        case 0x0472u:
            vm->cpu.ip = 0x0472u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0476u; break;
        case 0x0476u:
            vm->cpu.ip = 0x0476u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            st = pr_vm_call_far(vm, 0x047Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x047Cu:
            vm->cpu.ip = 0x047Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x547Cu), (uint8_t)(0x00u));
            pc = 0x0481u; break;
        case 0x0481u:
            vm->cpu.ip = 0x0481u;
            st = pr_vm_call_far(vm, 0x0486u, 0x0709u, 0x017Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0486u:
            vm->cpu.ip = 0x0486u;
            st = pr_vm_call_far(vm, 0x048Bu, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x048Eu; break;
        case 0x048Eu:
            vm->cpu.ip = 0x048Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x0490u; break;
        case 0x0490u:
            vm->cpu.ip = 0x0490u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0491u; break;
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0493u; break;
        case 0x0493u:
            vm->cpu.ip = 0x0493u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x0497u; break;
        case 0x0497u:
            vm->cpu.ip = 0x0497u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0498u; break;
        case 0x0498u:
            vm->cpu.ip = 0x0498u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x049Cu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x049Du; break;
        case 0x049Du:
            vm->cpu.ip = 0x049Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            st = pr_vm_call_far(vm, 0x04A3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A3u:
            vm->cpu.ip = 0x04A3u;
            st = pr_vm_call_far(vm, 0x04A8u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xCAu));
            pc = 0x04AAu; break;
        case 0x04AAu:
            vm->cpu.ip = 0x04AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04ABu; break;
        case 0x04ABu:
            vm->cpu.ip = 0x04ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x04ADu; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04AEu; break;
        case 0x04AEu:
            vm->cpu.ip = 0x04AEu;
            st = pr_vm_call_far(vm, 0x04B3u, 0x0428u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B3u:
            vm->cpu.ip = 0x04B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xCBu));
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B6u; break;
        case 0x04B6u:
            vm->cpu.ip = 0x04B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04B8u; break;
        case 0x04B8u:
            vm->cpu.ip = 0x04B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            st = pr_vm_call_far(vm, 0x04BEu, 0x0428u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C3u; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            vm->cpu.di = (uint16_t)(0x0016u);
            pc = 0x04C6u; break;
        case 0x04C6u:
            vm->cpu.ip = 0x04C6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04C7u; break;
        case 0x04C7u:
            vm->cpu.ip = 0x04C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C8u; break;
        case 0x04C8u:
            vm->cpu.ip = 0x04C8u;
            st = pr_vm_call_far(vm, 0x04CDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04CDu:
            vm->cpu.ip = 0x04CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D0u; break;
        case 0x04D0u:
            vm->cpu.ip = 0x04D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04D2u; break;
        case 0x04D2u:
            vm->cpu.ip = 0x04D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            vm->cpu.di = (uint16_t)(0x5E52u);
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04DAu; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            st = pr_vm_call_far(vm, 0x04E0u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04E0u:
            vm->cpu.ip = 0x04E0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04E4u; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04E5u; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            vm->cpu.di = (uint16_t)(0x0016u);
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04EAu; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            st = pr_vm_call_far(vm, 0x04EFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EFu:
            vm->cpu.ip = 0x04EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x04F1u; break;
        case 0x04F1u:
            vm->cpu.ip = 0x04F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04F4u; break;
        case 0x04F4u:
            vm->cpu.ip = 0x04F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F5u; break;
        case 0x04F5u:
            vm->cpu.ip = 0x04F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04F7u; break;
        case 0x04F7u:
            vm->cpu.ip = 0x04F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            vm->cpu.di = (uint16_t)(0x5E56u);
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04FCu; break;
        case 0x04FCu:
            vm->cpu.ip = 0x04FCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04FDu; break;
        case 0x04FDu:
            vm->cpu.ip = 0x04FDu;
            st = pr_vm_call_far(vm, 0x0502u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0502u:
            vm->cpu.ip = 0x0502u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x465Cu), (uint8_t)(0x00u));
            pc = 0x0507u; break;
        case 0x0507u:
            vm->cpu.ip = 0x0507u;
            pc = 0x050Du; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x050Du; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x0510u; break;
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0512u; break;
        case 0x0512u:
            vm->cpu.ip = 0x0512u;
            vm->cpu.di = (uint16_t)(0x001Eu);
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0516u; break;
        case 0x0516u:
            vm->cpu.ip = 0x0516u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            st = pr_vm_call_far(vm, 0x051Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0520u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x465Cu))));
            pc = 0x0523u; break;
        case 0x0523u:
            vm->cpu.ip = 0x0523u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0525u; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Du));
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0529u; break;
        case 0x0529u:
            vm->cpu.ip = 0x0529u;
            st = pr_vm_call_far(vm, 0x052Eu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x465Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Bu); }
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0509u : 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x0538u; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x053Au; break;
        case 0x053Au:
            vm->cpu.ip = 0x053Au;
            vm->cpu.di = (uint16_t)(0x001Eu);
            pc = 0x053Du; break;
        case 0x053Du:
            vm->cpu.ip = 0x053Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x053Eu; break;
        case 0x053Eu:
            vm->cpu.ip = 0x053Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            st = pr_vm_call_far(vm, 0x0544u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0544u:
            vm->cpu.ip = 0x0544u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x0546u; break;
        case 0x0546u:
            vm->cpu.ip = 0x0546u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0547u; break;
        case 0x0547u:
            vm->cpu.ip = 0x0547u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x0549u; break;
        case 0x0549u:
            vm->cpu.ip = 0x0549u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x054Au; break;
        case 0x054Au:
            vm->cpu.ip = 0x054Au;
            st = pr_vm_call_far(vm, 0x054Fu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x0552u; break;
        case 0x0552u:
            vm->cpu.ip = 0x0552u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0554u; break;
        case 0x0554u:
            vm->cpu.ip = 0x0554u;
            vm->cpu.di = (uint16_t)(0x0025u);
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0558u; break;
        case 0x0558u:
            vm->cpu.ip = 0x0558u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            st = pr_vm_call_far(vm, 0x055Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x055Eu:
            vm->cpu.ip = 0x055Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFAu));
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0563u; break;
        case 0x0563u:
            vm->cpu.ip = 0x0563u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0564u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            vm->cpu.dx = (uint16_t)(0x001Eu);
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x056Eu; break;
        case 0x056Eu:
            vm->cpu.ip = 0x056Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0570u; break;
        case 0x0570u:
            vm->cpu.ip = 0x0570u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x2614u));
            pc = 0x0574u; break;
        case 0x0574u:
            vm->cpu.ip = 0x0574u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            st = pr_vm_call_far(vm, 0x057Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x057Fu; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0580u; break;
        case 0x0580u:
            vm->cpu.ip = 0x0580u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x547Du))));
            pc = 0x0584u; break;
        case 0x0584u:
            vm->cpu.ip = 0x0584u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            st = pr_vm_call_far(vm, 0x058Au, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            st = pr_vm_call_far(vm, 0x058Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            vm->cpu.di = (uint16_t)(0x002Bu);
            pc = 0x0592u; break;
        case 0x0592u:
            vm->cpu.ip = 0x0592u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0594u; break;
        case 0x0594u:
            vm->cpu.ip = 0x0594u;
            st = pr_vm_call_far(vm, 0x0599u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x059Bu; break;
        case 0x059Bu:
            vm->cpu.ip = 0x059Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x059Cu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            vm->cpu.di = (uint16_t)(0x468Cu);
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05A0u; break;
        case 0x05A0u:
            vm->cpu.ip = 0x05A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            st = pr_vm_call_far(vm, 0x05A6u, 0x0802u, 0x025Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05A6u:
            vm->cpu.ip = 0x05A6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4660u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05A9u; break;
        case 0x05A9u:
            vm->cpu.ip = 0x05A9u;
            vm->cpu.di = (uint16_t)(0x468Cu);
            pc = 0x05ACu; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05ADu; break;
        case 0x05ADu:
            vm->cpu.ip = 0x05ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x05B1u; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            st = pr_vm_call_far(vm, 0x05B7u, 0x0AF8u, 0x1410u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            vm->cpu.di = (uint16_t)(0x468Cu);
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05BCu; break;
        case 0x05BCu:
            vm->cpu.ip = 0x05BCu;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x05BFu; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C3u; break;
        case 0x05C3u:
            vm->cpu.ip = 0x05C3u;
            st = pr_vm_call_far(vm, 0x05C8u, 0x0AF8u, 0x1563u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            vm->cpu.di = (uint16_t)(0x468Cu);
            pc = 0x05CBu; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            vm->cpu.di = (uint16_t)(0x5582u);
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05D2u; break;
        case 0x05D2u:
            vm->cpu.ip = 0x05D2u;
            vm->cpu.ax = (uint16_t)(0x0810u);
            pc = 0x05D5u; break;
        case 0x05D5u:
            vm->cpu.ip = 0x05D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05D6u; break;
        case 0x05D6u:
            vm->cpu.ip = 0x05D6u;
            vm->cpu.di = (uint16_t)(0x5E1Eu);
            pc = 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05DAu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05DBu; break;
        case 0x05DBu:
            vm->cpu.ip = 0x05DBu;
            st = pr_vm_call_far(vm, 0x05E0u, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            vm->cpu.di = (uint16_t)(0x468Cu);
            pc = 0x05E3u; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05E4u; break;
        case 0x05E4u:
            vm->cpu.ip = 0x05E4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05E5u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            st = pr_vm_call_far(vm, 0x05EAu, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            vm->cpu.di = (uint16_t)(0x4661u);
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05EFu; break;
        case 0x05EFu:
            vm->cpu.ip = 0x05EFu;
            vm->cpu.di = (uint16_t)(0x547Cu);
            pc = 0x05F2u; break;
        case 0x05F2u:
            vm->cpu.ip = 0x05F2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05F4u; break;
        case 0x05F4u:
            vm->cpu.ip = 0x05F4u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05F8u; break;
        case 0x05F8u:
            vm->cpu.ip = 0x05F8u;
            st = pr_vm_call_far(vm, 0x05FDu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05FDu:
            vm->cpu.ip = 0x05FDu;
            st = pr_vm_call_far(vm, 0x0602u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0602u:
            vm->cpu.ip = 0x0602u;
            st = pr_vm_call_far(vm, 0x0607u, 0x0AF8u, 0x1247u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            st = pr_vm_call_far(vm, 0x060Cu, 0x0096u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x060Cu:
            vm->cpu.ip = 0x060Cu;
            st = pr_vm_call_far(vm, 0x0611u, 0x0041u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0613u; break;
        case 0x0613u:
            vm->cpu.ip = 0x0613u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0614u; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0036_002d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0036u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0036_002d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
