#include "poolrad/batch16c_vm.h"

/* OVL_0086_008A: canonical_seg=0x0086 entry=0x008A reachable_end=0x0287 (509 code B, 515 bound B) */
pr_vm_status pr_vm_body_ovl_0086_008a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x008Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x008Au:
            vm->cpu.ip = 0x008Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x008Du; break;
        case 0x008Du:
            vm->cpu.ip = 0x008Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0062u));
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0093u; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0095u; break;
        case 0x0095u:
            vm->cpu.ip = 0x0095u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00ACu : 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x009Cu; break;
        case 0x009Cu:
            vm->cpu.ip = 0x009Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA5u));
            pc = 0x009Fu; break;
        case 0x009Fu:
            vm->cpu.ip = 0x009Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x00A4u; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00A5u; break;
        case 0x00A5u:
            vm->cpu.ip = 0x00A5u;
            st = pr_vm_call_far(vm, 0x00AAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00AAu:
            vm->cpu.ip = 0x00AAu;
            pc = 0x00FBu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x00AEu; break;
        case 0x00AEu:
            vm->cpu.ip = 0x00AEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x00C5u : 0x00B0u; break;
        case 0x00B0u:
            vm->cpu.ip = 0x00B0u;
            vm->cpu.di = (uint16_t)(0x0005u);
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA5u));
            pc = 0x00B8u; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00B9u; break;
        case 0x00B9u:
            vm->cpu.ip = 0x00B9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00BEu; break;
        case 0x00BEu:
            vm->cpu.ip = 0x00BEu;
            st = pr_vm_call_far(vm, 0x00C3u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            pc = 0x00FBu; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00DEu : 0x00C9u; break;
        case 0x00C9u:
            vm->cpu.ip = 0x00C9u;
            vm->cpu.di = (uint16_t)(0x000Eu);
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00CDu; break;
        case 0x00CDu:
            vm->cpu.ip = 0x00CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA5u));
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00D2u; break;
        case 0x00D2u:
            vm->cpu.ip = 0x00D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x00D6u; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            st = pr_vm_call_far(vm, 0x00DCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00DCu:
            vm->cpu.ip = 0x00DCu;
            pc = 0x00FBu; break;
        case 0x00DEu:
            vm->cpu.ip = 0x00DEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x00E0u; break;
        case 0x00E0u:
            vm->cpu.ip = 0x00E0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00F7u : 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            vm->cpu.di = (uint16_t)(0x0015u);
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00E7u; break;
        case 0x00E7u:
            vm->cpu.ip = 0x00E7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA5u));
            pc = 0x00EAu; break;
        case 0x00EAu:
            vm->cpu.ip = 0x00EAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00ECu; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            st = pr_vm_call_far(vm, 0x00F5u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            pc = 0x00FBu; break;
        case 0x00F7u:
            vm->cpu.ip = 0x00F7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA5u), (uint8_t)(0x00u));
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00FFu; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            vm->cpu.di = (uint16_t)(0x001Bu);
            pc = 0x0102u; break;
        case 0x0102u:
            vm->cpu.ip = 0x0102u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0103u; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0104u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            st = pr_vm_call_far(vm, 0x0109u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            pc = pr_cc_e(&vm->cpu) ? 0x0120u : 0x010Bu; break;
        case 0x010Bu:
            vm->cpu.ip = 0x010Bu;
            vm->cpu.di = (uint16_t)(0x003Bu);
            pc = 0x010Eu; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x010Fu; break;
        case 0x010Fu:
            vm->cpu.ip = 0x010Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x0113u; break;
        case 0x0113u:
            vm->cpu.ip = 0x0113u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0114u; break;
        case 0x0114u:
            vm->cpu.ip = 0x0114u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0119u; break;
        case 0x0119u:
            vm->cpu.ip = 0x0119u;
            st = pr_vm_call_far(vm, 0x011Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x011Eu:
            vm->cpu.ip = 0x011Eu;
            pc = 0x0124u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCEu), (uint8_t)(0x00u));
            pc = 0x0124u; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0130u : 0x012Au; break;
        case 0x012Au:
            vm->cpu.ip = 0x012Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA2u), (uint8_t)(0x0Fu));
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pc = 0x0134u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA2u), (uint8_t)(0x16u));
            pc = 0x0134u; break;
        case 0x0134u:
            vm->cpu.ip = 0x0134u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0138u; break;
        case 0x0138u:
            vm->cpu.ip = 0x0138u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0140u : 0x013Au; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(0x00u));
            pc = 0x013Eu; break;
        case 0x013Eu:
            vm->cpu.ip = 0x013Eu;
            pc = 0x0144u; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(0x01u));
            pc = 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu), (uint8_t)(0x00u));
            pc = 0x0148u; break;
        case 0x0148u:
            vm->cpu.ip = 0x0148u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x014Fu; break;
        case 0x014Fu:
            vm->cpu.ip = 0x014Fu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0184u : 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0153u; break;
        case 0x0153u:
            vm->cpu.ip = 0x0153u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0154u; break;
        case 0x0154u:
            vm->cpu.ip = 0x0154u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0157u; break;
        case 0x0157u:
            vm->cpu.ip = 0x0157u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0159u; break;
        case 0x0159u:
            vm->cpu.ip = 0x0159u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x015Au; break;
        case 0x015Au:
            vm->cpu.ip = 0x015Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA2u))));
            pc = 0x015Du; break;
        case 0x015Du:
            vm->cpu.ip = 0x015Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x015Eu; break;
        case 0x015Eu:
            vm->cpu.ip = 0x015Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0161u; break;
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0163u; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF9Eu));
            pc = 0x0167u; break;
        case 0x0167u:
            vm->cpu.ip = 0x0167u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0169u; break;
        case 0x0169u:
            vm->cpu.ip = 0x0169u;
            vm->cpu.di = (uint16_t)(0x001Cu);
            pc = 0x016Cu; break;
        case 0x016Cu:
            vm->cpu.ip = 0x016Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            st = pr_vm_call_far(vm, 0x0173u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            st = pr_vm_call_far(vm, 0x0178u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0178u:
            vm->cpu.ip = 0x0178u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu), (uint8_t)(0x01u));
            pc = 0x017Cu; break;
        case 0x017Cu:
            vm->cpu.ip = 0x017Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x017Fu; break;
        case 0x017Fu:
            vm->cpu.ip = 0x017Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x0184u; break;
        case 0x0184u:
            vm->cpu.ip = 0x0184u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0188u; break;
        case 0x0188u:
            vm->cpu.ip = 0x0188u;
            pc = pr_cc_e(&vm->cpu) ? 0x0190u : 0x018Au; break;
        case 0x018Au:
            vm->cpu.ip = 0x018Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0194u : 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu), (uint8_t)(0x01u));
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0196u; break;
        case 0x0196u:
            vm->cpu.ip = 0x0196u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.ax));
            pc = 0x019Cu; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01A0u; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01A1u; break;
        case 0x01A1u:
            vm->cpu.ip = 0x01A1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA5u));
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01A6u; break;
        case 0x01A6u:
            vm->cpu.ip = 0x01A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A9u; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x01ABu; break;
        case 0x01ABu:
            vm->cpu.ip = 0x01ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01AFu; break;
        case 0x01AFu:
            vm->cpu.ip = 0x01AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01B1u; break;
        case 0x01B1u:
            vm->cpu.ip = 0x01B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x01B7u; break;
        case 0x01B7u:
            vm->cpu.ip = 0x01B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B8u; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA2u))));
            pc = 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01BCu; break;
        case 0x01BCu:
            vm->cpu.ip = 0x01BCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4768u)));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4766u)));
            pc = 0x01C4u; break;
        case 0x01C4u:
            vm->cpu.ip = 0x01C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u))));
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C8u; break;
        case 0x01C8u:
            vm->cpu.ip = 0x01C8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF9Fu));
            pc = 0x01CBu; break;
        case 0x01CBu:
            vm->cpu.ip = 0x01CBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01CDu; break;
        case 0x01CDu:
            vm->cpu.ip = 0x01CDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01D0u; break;
        case 0x01D0u:
            vm->cpu.ip = 0x01D0u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x01D1u; break;
        case 0x01D1u:
            vm->cpu.ip = 0x01D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x01D5u; break;
        case 0x01D5u:
            vm->cpu.ip = 0x01D5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01D6u; break;
        case 0x01D6u:
            vm->cpu.ip = 0x01D6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01D7u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            st = pr_vm_call_far(vm, 0x01DCu, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u))));
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E3u; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            vm->cpu.di = (uint16_t)(0x004Au);
            pc = 0x01E6u; break;
        case 0x01E6u:
            vm->cpu.ip = 0x01E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01E7u; break;
        case 0x01E7u:
            vm->cpu.ip = 0x01E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01E8u; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            st = pr_vm_call_far(vm, 0x01EDu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pc = pr_cc_e(&vm->cpu) ? 0x019Cu : 0x01EFu; break;
        case 0x01EFu:
            vm->cpu.ip = 0x01EFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4766u)));
            pc = 0x01F2u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4768u)));
            pc = 0x01F6u; break;
        case 0x01F6u:
            vm->cpu.ip = 0x01F6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x01F9u; break;
        case 0x01F9u:
            vm->cpu.ip = 0x01F9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u), (uint8_t)(0x00u));
            pc = 0x0200u; break;
        case 0x0200u:
            vm->cpu.ip = 0x0200u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0203u; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0210u : 0x020Bu; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x020Eu; break;
        case 0x020Eu:
            vm->cpu.ip = 0x020Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0230u : 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0213u; break;
        case 0x0213u:
            vm->cpu.ip = 0x0213u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0029u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pc = pr_cc_ne(&vm->cpu) ? 0x021Du : 0x021Au; break;
        case 0x021Au:
            vm->cpu.ip = 0x021Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFA3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x021Du; break;
        case 0x021Du:
            vm->cpu.ip = 0x021Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0224u; break;
        case 0x0224u:
            vm->cpu.ip = 0x0224u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x022Bu; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x022Eu; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            pc = 0x0200u; break;
        case 0x0230u:
            vm->cpu.ip = 0x0230u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u))));
            pc = 0x0233u; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            vm->cpu.di = (uint16_t)(0x006Au);
            pc = 0x0237u; break;
        case 0x0237u:
            vm->cpu.ip = 0x0237u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            st = pr_vm_call_far(vm, 0x023Eu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0246u : 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0244u; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            pc = 0x0254u; break;
        case 0x0246u:
            vm->cpu.ip = 0x0246u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u))));
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x024Bu; break;
        case 0x024Bu:
            vm->cpu.ip = 0x024Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x024Du; break;
        case 0x024Du:
            vm->cpu.ip = 0x024Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x476Au))));
            pc = 0x0251u; break;
        case 0x0251u:
            vm->cpu.ip = 0x0251u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0258u; break;
        case 0x0258u:
            vm->cpu.ip = 0x0258u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0274u : 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u))));
            pc = 0x025Du; break;
        case 0x025Du:
            vm->cpu.ip = 0x025Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x025Fu; break;
        case 0x025Fu:
            vm->cpu.ip = 0x025Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0263u; break;
        case 0x0263u:
            vm->cpu.ip = 0x0263u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x477Fu)));
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4781u)));
            pc = 0x026Du; break;
        case 0x026Du:
            vm->cpu.ip = 0x026Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B80u), (uint16_t)(vm->cpu.ax));
            pc = 0x0270u; break;
        case 0x0270u:
            vm->cpu.ip = 0x0270u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B82u), (uint16_t)(vm->cpu.dx));
            pc = 0x0274u; break;
        case 0x0274u:
            vm->cpu.ip = 0x0274u;
            vm->cpu.di = (uint16_t)(0x4766u);
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0279u; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            st = pr_vm_call_far(vm, 0x027Eu, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x027Eu:
            vm->cpu.ip = 0x027Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0281u; break;
        case 0x0281u:
            vm->cpu.ip = 0x0281u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0284u; break;
        case 0x0284u:
            vm->cpu.ip = 0x0284u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_008a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_008a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
