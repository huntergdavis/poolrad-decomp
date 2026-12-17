#include "poolrad/batch16d_vm.h"

/* OVL_009E_0160: canonical_seg=0x009E entry=0x0160 reachable_end=0x02FA (410 code B, 410 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0160(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0160u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0161u; break;
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0163u; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x00E4u));
            pc = 0x0167u; break;
        case 0x0167u:
            vm->cpu.ip = 0x0167u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Fu), (uint8_t)(0x00u));
            pc = 0x016Cu; break;
        case 0x016Cu:
            vm->cpu.ip = 0x016Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0173u; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u), (uint16_t)(vm->cpu.ax));
            pc = 0x0177u; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF26u), (uint16_t)(vm->cpu.dx));
            pc = 0x017Bu; break;
        case 0x017Bu:
            vm->cpu.ip = 0x017Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0184u; break;
        case 0x0184u:
            vm->cpu.ip = 0x0184u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0185u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF20u));
            pc = 0x0189u; break;
        case 0x0189u:
            vm->cpu.ip = 0x0189u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x018Au; break;
        case 0x018Au:
            vm->cpu.ip = 0x018Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            st = pr_vm_call_far(vm, 0x0190u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0192u; break;
        case 0x0192u:
            vm->cpu.ip = 0x0192u;
            pc = pr_cc_e(&vm->cpu) ? 0x019Cu : 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Fu), (uint8_t)(0x01u));
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pc = 0x02D4u; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A0u; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            vm->cpu.di = (uint16_t)(0x0140u);
            pc = 0x01A3u; break;
        case 0x01A3u:
            vm->cpu.ip = 0x01A3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            st = pr_vm_call_far(vm, 0x01AAu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01AAu:
            vm->cpu.ip = 0x01AAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x01AFu : 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            pc = 0x02D4u; break;
        case 0x01AFu:
            vm->cpu.ip = 0x01AFu;
            vm->cpu.di = (uint16_t)(0x671Bu);
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x01B3u; break;
        case 0x01B3u:
            vm->cpu.ip = 0x01B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF28u));
            pc = 0x01B8u; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01B9u; break;
        case 0x01B9u:
            vm->cpu.ip = 0x01B9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01BAu; break;
        case 0x01BAu:
            vm->cpu.ip = 0x01BAu;
            vm->cpu.ax = (uint16_t)(0x00D8u);
            pc = 0x01BDu; break;
        case 0x01BDu:
            vm->cpu.ip = 0x01BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            st = pr_vm_call_far(vm, 0x01C3u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u)));
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF26u))));
            pc = 0x01CBu; break;
        case 0x01CBu:
            vm->cpu.ip = 0x01CBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x01D0u : 0x01CDu; break;
        case 0x01CDu:
            vm->cpu.ip = 0x01CDu;
            pc = 0x02C0u; break;
        case 0x01D0u:
            vm->cpu.ip = 0x01D0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF1Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x01D5u; break;
        case 0x01D5u:
            vm->cpu.ip = 0x01D5u;
            pc = pr_cc_e(&vm->cpu) ? 0x01DAu : 0x01D7u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            pc = 0x02C0u; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF26u)));
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u)));
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E6u; break;
        case 0x01E6u:
            vm->cpu.ip = 0x01E6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF20u));
            pc = 0x01EAu; break;
        case 0x01EAu:
            vm->cpu.ip = 0x01EAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01EBu; break;
        case 0x01EBu:
            vm->cpu.ip = 0x01EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01ECu; break;
        case 0x01ECu:
            vm->cpu.ip = 0x01ECu;
            st = pr_vm_call_far(vm, 0x01F1u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x01F3u; break;
        case 0x01F3u:
            vm->cpu.ip = 0x01F3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x01F8u : 0x01F5u; break;
        case 0x01F5u:
            vm->cpu.ip = 0x01F5u;
            pc = 0x02A7u; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0202u : 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            pc = 0x02A2u; break;
        case 0x0202u:
            vm->cpu.ip = 0x0202u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x31u); }
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pc = pr_cc_ne(&vm->cpu) ? 0x020Fu : 0x0208u; break;
        case 0x0208u:
            vm->cpu.ip = 0x0208u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du), (uint8_t)(0x06u));
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            pc = 0x0214u; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du), (uint8_t)(0x01u));
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF26u)));
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u)));
            pc = 0x021Cu; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            st = pr_vm_call_far(vm, 0x0221u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0221u:
            vm->cpu.ip = 0x0221u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0222u; break;
        case 0x0222u:
            vm->cpu.ip = 0x0222u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF26u)));
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u)));
            pc = 0x022Au; break;
        case 0x022Au:
            vm->cpu.ip = 0x022Au;
            st = pr_vm_call_far(vm, 0x022Fu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Fu:
            vm->cpu.ip = 0x022Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0230u; break;
        case 0x0230u:
            vm->cpu.ip = 0x0230u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du))));
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0237u; break;
        case 0x0237u:
            vm->cpu.ip = 0x0237u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x023Au; break;
        case 0x023Au:
            vm->cpu.ip = 0x023Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF26u)));
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u)));
            pc = 0x0242u; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            st = pr_vm_call_far(vm, 0x0247u, 0x03E0u, 0x0066u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0247u:
            vm->cpu.ip = 0x0247u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0248u; break;
        case 0x0248u:
            vm->cpu.ip = 0x0248u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            st = pr_vm_call_far(vm, 0x0255u, 0x03DBu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x0258u; break;
        case 0x0258u:
            vm->cpu.ip = 0x0258u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Cu)));
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            pc = pr_cc_a(&vm->cpu) ? 0x02A0u : 0x0264u; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Eu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pc = 0x026Eu; break;
        case 0x026Au:
            vm->cpu.ip = 0x026Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF1Eu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x026Eu; break;
        case 0x026Eu:
            vm->cpu.ip = 0x026Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0274u; break;
        case 0x0274u:
            vm->cpu.ip = 0x0274u;
            st = pr_vm_call_far(vm, 0x0279u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Eu))));
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0281u; break;
        case 0x0281u:
            vm->cpu.ip = 0x0281u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0285u; break;
        case 0x0285u:
            vm->cpu.ip = 0x0285u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0287u; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0289u; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x028Du; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x028Fu; break;
        case 0x028Fu:
            vm->cpu.ip = 0x028Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0296u : 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Fu), (uint8_t)(0x01u));
            pc = 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Eu))));
            pc = 0x029Au; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Cu)));
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x026Au : 0x02A0u; break;
        case 0x02A0u:
            vm->cpu.ip = 0x02A0u;
            pc = 0x02A7u; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Fu), (uint8_t)(0x01u));
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u)));
            pc = 0x02ABu; break;
        case 0x02ABu:
            vm->cpu.ip = 0x02ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u), (uint16_t)(vm->cpu.ax));
            pc = 0x02B9u; break;
        case 0x02B9u:
            vm->cpu.ip = 0x02B9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF26u), (uint16_t)(vm->cpu.dx));
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            pc = 0x01C3u; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF28u));
            pc = 0x02C4u; break;
        case 0x02C4u:
            vm->cpu.ip = 0x02C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02C5u; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02C6u; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            vm->cpu.di = (uint16_t)(0x671Bu);
            pc = 0x02C9u; break;
        case 0x02C9u:
            vm->cpu.ip = 0x02C9u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02CAu; break;
        case 0x02CAu:
            vm->cpu.ip = 0x02CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02CBu; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            vm->cpu.ax = (uint16_t)(0x00D8u);
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            st = pr_vm_call_far(vm, 0x02D4u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D4u:
            vm->cpu.ip = 0x02D4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF1Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x02D9u; break;
        case 0x02D9u:
            vm->cpu.ip = 0x02D9u;
            pc = pr_cc_e(&vm->cpu) ? 0x02F4u : 0x02DBu; break;
        case 0x02DBu:
            vm->cpu.ip = 0x02DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x02E5u; break;
        case 0x02E5u:
            vm->cpu.ip = 0x02E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF22u)));
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF20u)));
            pc = 0x02EDu; break;
        case 0x02EDu:
            vm->cpu.ip = 0x02EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02EFu; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            st = pr_vm_call_near(vm, 0x02F4u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02F4u:
            vm->cpu.ip = 0x02F4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0160(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_0160(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
