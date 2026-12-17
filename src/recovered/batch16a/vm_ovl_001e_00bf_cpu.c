#include "poolrad/batch16a_vm.h"

/* OVL_001E_00BF: canonical_seg=0x001E entry=0x00BF reachable_end=0x022C (365 code B, 394 bound B) */
pr_vm_status pr_vm_body_ovl_001e_00bf(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x00BFu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x00BFu:
            vm->cpu.ip = 0x00BFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x00C2u; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0308u));
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x00C9u; break;
        case 0x00C9u:
            vm->cpu.ip = 0x00C9u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x00CFu; break;
        case 0x00CFu:
            vm->cpu.ip = 0x00CFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x00D4u; break;
        case 0x00D4u:
            vm->cpu.ip = 0x00D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            st = pr_vm_call_far(vm, 0x00DAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00DAu:
            vm->cpu.ip = 0x00DAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF8u));
            pc = 0x00DEu; break;
        case 0x00DEu:
            vm->cpu.ip = 0x00DEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00E0u; break;
        case 0x00E0u:
            vm->cpu.ip = 0x00E0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            st = pr_vm_call_far(vm, 0x00EBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            vm->cpu.di = (uint16_t)(0x0076u);
            pc = 0x00EEu; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            st = pr_vm_call_far(vm, 0x00F5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCF8u));
            pc = 0x00F9u; break;
        case 0x00F9u:
            vm->cpu.ip = 0x00F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00FAu; break;
        case 0x00FAu:
            vm->cpu.ip = 0x00FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            st = pr_vm_call_far(vm, 0x0103u, 0x00BAu, 0x1073u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            st = pr_vm_call_far(vm, 0x0108u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            vm->cpu.di = (uint16_t)(0x0087u);
            pc = 0x010Bu; break;
        case 0x010Bu:
            vm->cpu.ip = 0x010Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x010Cu; break;
        case 0x010Cu:
            vm->cpu.ip = 0x010Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            st = pr_vm_call_far(vm, 0x0112u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0112u:
            vm->cpu.ip = 0x0112u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x0116u; break;
        case 0x0116u:
            vm->cpu.ip = 0x0116u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0117u; break;
        case 0x0117u:
            vm->cpu.ip = 0x0117u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x011Bu; break;
        case 0x011Bu:
            vm->cpu.ip = 0x011Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            st = pr_vm_call_far(vm, 0x0121u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0121u:
            vm->cpu.ip = 0x0121u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0124u; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0126u; break;
        case 0x0126u:
            vm->cpu.ip = 0x0126u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0127u; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0129u; break;
        case 0x0129u:
            vm->cpu.ip = 0x0129u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Au; break;
        case 0x012Au:
            vm->cpu.ip = 0x012Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x012Cu; break;
        case 0x012Cu:
            vm->cpu.ip = 0x012Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Du; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x012Fu; break;
        case 0x012Fu:
            vm->cpu.ip = 0x012Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0130u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0132u; break;
        case 0x0132u:
            vm->cpu.ip = 0x0132u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0133u; break;
        case 0x0133u:
            vm->cpu.ip = 0x0133u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x0137u; break;
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0138u; break;
        case 0x0138u:
            vm->cpu.ip = 0x0138u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0139u; break;
        case 0x0139u:
            vm->cpu.ip = 0x0139u;
            st = pr_vm_call_far(vm, 0x013Eu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x013Eu:
            vm->cpu.ip = 0x013Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEEAu));
            pc = 0x0142u; break;
        case 0x0142u:
            vm->cpu.ip = 0x0142u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0143u; break;
        case 0x0143u:
            vm->cpu.ip = 0x0143u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            vm->cpu.di = (uint16_t)(0x0095u);
            pc = 0x0147u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0148u; break;
        case 0x0148u:
            vm->cpu.ip = 0x0148u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            st = pr_vm_call_far(vm, 0x014Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x014Eu:
            vm->cpu.ip = 0x014Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0150u; break;
        case 0x0150u:
            vm->cpu.ip = 0x0150u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0153u; break;
        case 0x0153u:
            vm->cpu.ip = 0x0153u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0154u; break;
        case 0x0154u:
            vm->cpu.ip = 0x0154u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0157u; break;
        case 0x0157u:
            vm->cpu.ip = 0x0157u;
            st = pr_vm_call_far(vm, 0x015Cu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x015Cu:
            vm->cpu.ip = 0x015Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0165u; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            pc = pr_cc_e(&vm->cpu) ? 0x016Au : 0x0167u; break;
        case 0x0167u:
            vm->cpu.ip = 0x0167u;
            pc = 0x01EDu; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0172u; break;
        case 0x0172u:
            vm->cpu.ip = 0x0172u;
            st = pr_vm_call_far(vm, 0x0177u, 0x0085u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x017Bu; break;
        case 0x017Bu:
            vm->cpu.ip = 0x017Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x0182u; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            pc = pr_cc_a(&vm->cpu) ? 0x0196u : 0x0184u; break;
        case 0x0184u:
            vm->cpu.ip = 0x0184u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0187u; break;
        case 0x0187u:
            vm->cpu.ip = 0x0187u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x018Fu; break;
        case 0x018Fu:
            vm->cpu.ip = 0x018Fu;
            st = pr_vm_call_far(vm, 0x0194u, 0x008Fu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pc = 0x01EDu; break;
        case 0x0196u:
            vm->cpu.ip = 0x0196u;
            vm->cpu.di = (uint16_t)(0x67F4u);
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x019Au; break;
        case 0x019Au:
            vm->cpu.ip = 0x019Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x019Bu; break;
        case 0x019Bu:
            vm->cpu.ip = 0x019Bu;
            st = pr_vm_call_far(vm, 0x01A0u, 0x008Fu, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01ABu; break;
        case 0x01ABu:
            vm->cpu.ip = 0x01ABu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x01B1u; break;
        case 0x01B1u:
            vm->cpu.ip = 0x01B1u;
            pc = pr_cc_l(&vm->cpu) ? 0x01BBu : 0x01B3u; break;
        case 0x01B3u:
            vm->cpu.ip = 0x01B3u;
            pc = pr_cc_g(&vm->cpu) ? 0x01D3u : 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u)));
            pc = 0x01B9u; break;
        case 0x01B9u:
            vm->cpu.ip = 0x01B9u;
            pc = pr_cc_a(&vm->cpu) ? 0x01D3u : 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x01C4u; break;
        case 0x01C4u:
            vm->cpu.ip = 0x01C4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sbb16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x01C8u; break;
        case 0x01C8u:
            vm->cpu.ip = 0x01C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u)));
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            st = pr_vm_call_far(vm, 0x01D1u, 0x008Fu, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01D1u:
            vm->cpu.ip = 0x01D1u;
            pc = 0x01EDu; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE6u));
            pc = 0x01D7u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01D8u; break;
        case 0x01D8u:
            vm->cpu.ip = 0x01D8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01D9u; break;
        case 0x01D9u:
            vm->cpu.ip = 0x01D9u;
            vm->cpu.di = (uint16_t)(0x00A3u);
            pc = 0x01DCu; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01DDu; break;
        case 0x01DDu:
            vm->cpu.ip = 0x01DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            st = pr_vm_call_far(vm, 0x01E3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            st = pr_vm_call_far(vm, 0x01E8u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu), (uint8_t)(0x4Eu));
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x01F2u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x021Cu : 0x01F4u; break;
        case 0x01F4u:
            vm->cpu.ip = 0x01F4u;
            st = pr_vm_call_far(vm, 0x01F9u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F9u:
            vm->cpu.ip = 0x01F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEEEu));
            pc = 0x0205u; break;
        case 0x0205u:
            vm->cpu.ip = 0x0205u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            vm->cpu.di = (uint16_t)(0x00B5u);
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x020Bu; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            st = pr_vm_call_far(vm, 0x0211u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0213u; break;
        case 0x0213u:
            vm->cpu.ip = 0x0213u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            st = pr_vm_call_far(vm, 0x021Cu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu))));
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_00bf(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_00bf(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
