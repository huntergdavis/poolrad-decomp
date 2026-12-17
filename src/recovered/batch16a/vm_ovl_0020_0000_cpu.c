#include "poolrad/batch16a_vm.h"

/* OVL_0020_0000: canonical_seg=0x0020 entry=0x0000 reachable_end=0x0355 (853 code B, 853 bound B) */
pr_vm_status pr_vm_body_ovl_0020_0000(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0000u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0000u:
            vm->cpu.ip = 0x0000u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0001u; break;
        case 0x0001u:
            vm->cpu.ip = 0x0001u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0003u; break;
        case 0x0003u:
            vm->cpu.ip = 0x0003u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x0006u; break;
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x000Bu; break;
        case 0x000Bu:
            vm->cpu.ip = 0x000Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0035u : 0x000Du; break;
        case 0x000Du:
            vm->cpu.ip = 0x000Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x05CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            pc = pr_cc_e(&vm->cpu) ? 0x0035u : 0x0019u; break;
        case 0x0019u:
            vm->cpu.ip = 0x0019u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x001Du; break;
        case 0x001Du:
            vm->cpu.ip = 0x001Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0073u))));
            pc = 0x0021u; break;
        case 0x0021u:
            vm->cpu.ip = 0x0021u;
            pr_vm_cbw(vm);
            pc = 0x0022u; break;
        case 0x0022u:
            vm->cpu.ip = 0x0022u;
            vm->cpu.dx = (uint16_t)(0x0064u);
            pc = 0x0025u; break;
        case 0x0025u:
            vm->cpu.ip = 0x0025u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0027u; break;
        case 0x0027u:
            vm->cpu.ip = 0x0027u;
            pr_vm_cwd(vm);
            pc = 0x0028u; break;
        case 0x0028u:
            vm->cpu.ip = 0x0028u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x002Bu; break;
        case 0x002Bu:
            vm->cpu.ip = 0x002Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x002Eu; break;
        case 0x002Eu:
            vm->cpu.ip = 0x002Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x0032u; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            pc = 0x034Fu; break;
        case 0x0035u:
            vm->cpu.ip = 0x0035u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0037u; break;
        case 0x0037u:
            vm->cpu.ip = 0x0037u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x003Au; break;
        case 0x003Au:
            vm->cpu.ip = 0x003Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x003Du; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0040u; break;
        case 0x0040u:
            vm->cpu.ip = 0x0040u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0044u; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x004Au; break;
        case 0x004Au:
            vm->cpu.ip = 0x004Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(0x00u));
            pc = 0x004Eu; break;
        case 0x004Eu:
            vm->cpu.ip = 0x004Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0059u : 0x0056u; break;
        case 0x0056u:
            vm->cpu.ip = 0x0056u;
            pc = 0x0233u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0061u; break;
        case 0x0061u:
            vm->cpu.ip = 0x0061u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x0069u; break;
        case 0x0069u:
            vm->cpu.ip = 0x0069u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.dx));
            pc = 0x006Cu; break;
        case 0x006Cu:
            vm->cpu.ip = 0x006Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x006Fu; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0075u; break;
        case 0x0075u:
            vm->cpu.ip = 0x0075u;
            pc = pr_cc_e(&vm->cpu) ? 0x007Au : 0x0077u; break;
        case 0x0077u:
            vm->cpu.ip = 0x0077u;
            pc = 0x021Du; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x007Du; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0088u : 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            pc = 0x021Du; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Au), (uint8_t)(0x01u));
            pc = 0x008Du; break;
        case 0x008Du:
            vm->cpu.ip = 0x008Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x0091u; break;
        case 0x0091u:
            vm->cpu.ip = 0x0091u;
            pc = 0x0096u; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0096u; break;
        case 0x0096u:
            vm->cpu.ip = 0x0096u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0099u; break;
        case 0x0099u:
            vm->cpu.ip = 0x0099u;
            pr_vm_cbw(vm);
            pc = 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x009Cu; break;
        case 0x009Cu:
            vm->cpu.ip = 0x009Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x009Fu; break;
        case 0x009Fu:
            vm->cpu.ip = 0x009Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x00A8u; break;
        case 0x00A8u:
            vm->cpu.ip = 0x00A8u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x00AAu; break;
        case 0x00AAu:
            vm->cpu.ip = 0x00AAu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x00AFu; break;
        case 0x00AFu:
            vm->cpu.ip = 0x00AFu;
            pr_vm_cbw(vm);
            pc = 0x00B0u; break;
        case 0x00B0u:
            vm->cpu.ip = 0x00B0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00B6u; break;
        case 0x00B6u:
            vm->cpu.ip = 0x00B6u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F4u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.cx))); }
            pc = 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.bx))); }
            pc = 0x00BEu; break;
        case 0x00BEu:
            vm->cpu.ip = 0x00BEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x00C2u; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0093u : 0x00C4u; break;
        case 0x00C4u:
            vm->cpu.ip = 0x00C4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B1u))));
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BAu))));
            pc = 0x00D8u; break;
        case 0x00D8u:
            vm->cpu.ip = 0x00D8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00DAu; break;
        case 0x00DAu:
            vm->cpu.ip = 0x00DAu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x00DCu; break;
        case 0x00DCu:
            vm->cpu.ip = 0x00DCu;
            pr_vm_cwd(vm);
            pc = 0x00DDu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B8u)));
            pc = 0x00E9u; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x00EEu; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x00F5u; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x00FFu; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x05C6u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0001u); }
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            pc = pr_cc_ne(&vm->cpu) ? 0x010Au : 0x0107u; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            pc = 0x021Du; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0115u : 0x0112u; break;
        case 0x0112u:
            vm->cpu.ip = 0x0112u;
            pc = 0x021Du; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Au);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            pc = pr_cc_a(&vm->cpu) ? 0x013Au : 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            pc = pr_cc_b(&vm->cpu) ? 0x0128u : 0x0125u; break;
        case 0x0125u:
            vm->cpu.ip = 0x0125u;
            pc = 0x0209u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x012Au; break;
        case 0x012Au:
            vm->cpu.ip = 0x012Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x012Du; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            st = pr_vm_call_far(vm, 0x0133u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0133u:
            vm->cpu.ip = 0x0133u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            pc = pr_cc_be(&vm->cpu) ? 0x013Au : 0x0137u; break;
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            pc = 0x0209u; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x013Du; break;
        case 0x013Du:
            vm->cpu.ip = 0x013Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x0140u; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u))));
            pc = 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            pc = pr_cc_ne(&vm->cpu) ? 0x01A0u : 0x0146u; break;
        case 0x0146u:
            vm->cpu.ip = 0x0146u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x014Au; break;
        case 0x014Au:
            vm->cpu.ip = 0x014Au;
            st = pr_vm_call_far(vm, 0x014Fu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x014Fu:
            vm->cpu.ip = 0x014Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.dx));
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0159u; break;
        case 0x0159u:
            vm->cpu.ip = 0x0159u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x015Cu; break;
        case 0x015Cu:
            vm->cpu.ip = 0x015Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x015Fu; break;
        case 0x015Fu:
            vm->cpu.ip = 0x015Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0162u; break;
        case 0x0162u:
            vm->cpu.ip = 0x0162u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0165u; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0167u; break;
        case 0x0167u:
            vm->cpu.ip = 0x0167u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x016Au; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x016Bu; break;
        case 0x016Bu:
            vm->cpu.ip = 0x016Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            st = pr_vm_call_far(vm, 0x0173u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0176u; break;
        case 0x0176u:
            vm->cpu.ip = 0x0176u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0177u; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0178u; break;
        case 0x0178u:
            vm->cpu.ip = 0x0178u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x017Cu; break;
        case 0x017Cu:
            vm->cpu.ip = 0x017Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x017Du; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0182u; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            st = pr_vm_call_far(vm, 0x0187u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0187u:
            vm->cpu.ip = 0x0187u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x00u));
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0196u; break;
        case 0x0196u:
            vm->cpu.ip = 0x0196u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x019Au; break;
        case 0x019Au:
            vm->cpu.ip = 0x019Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            pc = 0x0209u; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x01A3u; break;
        case 0x01A3u:
            vm->cpu.ip = 0x01A3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x01A7u; break;
        case 0x01A7u:
            vm->cpu.ip = 0x01A7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x01AAu; break;
        case 0x01AAu:
            vm->cpu.ip = 0x01AAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.dx));
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x01B0u; break;
        case 0x01B0u:
            vm->cpu.ip = 0x01B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B1u; break;
        case 0x01B1u:
            vm->cpu.ip = 0x01B1u;
            st = pr_vm_call_far(vm, 0x01B6u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01B6u:
            vm->cpu.ip = 0x01B6u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x01B9u; break;
        case 0x01B9u:
            vm->cpu.ip = 0x01B9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.dx));
            pc = 0x01BDu; break;
        case 0x01BDu:
            vm->cpu.ip = 0x01BDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x01C3u; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x01C6u; break;
        case 0x01C6u:
            vm->cpu.ip = 0x01C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x01C9u; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01CBu; break;
        case 0x01CBu:
            vm->cpu.ip = 0x01CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01CEu; break;
        case 0x01CEu:
            vm->cpu.ip = 0x01CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01D1u; break;
        case 0x01D1u:
            vm->cpu.ip = 0x01D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01D4u; break;
        case 0x01D4u:
            vm->cpu.ip = 0x01D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01D5u; break;
        case 0x01D5u:
            vm->cpu.ip = 0x01D5u;
            st = pr_vm_call_far(vm, 0x01DAu, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x01DDu; break;
        case 0x01DDu:
            vm->cpu.ip = 0x01DDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x01E3u; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x01E4u; break;
        case 0x01E4u:
            vm->cpu.ip = 0x01E4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x01E8u; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E9u; break;
        case 0x01E9u:
            vm->cpu.ip = 0x01E9u;
            st = pr_vm_call_far(vm, 0x01EEu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x01F2u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x00u));
            pc = 0x01F7u; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0205u; break;
        case 0x0205u:
            vm->cpu.ip = 0x0205u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.dx));
            pc = 0x021Au; break;
        case 0x021Au:
            vm->cpu.ip = 0x021Au;
            pc = 0x010Au; break;
        case 0x021Du:
            vm->cpu.ip = 0x021Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x022Au; break;
        case 0x022Au:
            vm->cpu.ip = 0x022Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x022Du; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0230u; break;
        case 0x0230u:
            vm->cpu.ip = 0x0230u;
            pc = 0x004Eu; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x67F4u)));
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x67F6u)));
            pc = 0x023Au; break;
        case 0x023Au:
            vm->cpu.ip = 0x023Au;
            vm->cpu.cx = (uint16_t)(0x00C8u);
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x023Fu; break;
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            st = pr_vm_call_far(vm, 0x0244u, 0x0AF8u, 0x0A76u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0247u; break;
        case 0x0247u:
            vm->cpu.ip = 0x0247u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x67F8u)));
            pc = 0x024Du; break;
        case 0x024Du:
            vm->cpu.ip = 0x024Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x67FAu)));
            pc = 0x0251u; break;
        case 0x0251u:
            vm->cpu.ip = 0x0251u;
            vm->cpu.cx = (uint16_t)(0x0014u);
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x0256u; break;
        case 0x0256u:
            vm->cpu.ip = 0x0256u;
            st = pr_vm_call_far(vm, 0x025Bu, 0x0AF8u, 0x0A76u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x025Bu:
            vm->cpu.ip = 0x025Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x67FCu)));
            pc = 0x0264u; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x67FEu)));
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            vm->cpu.cx = (uint16_t)(0x0002u);
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x026Du; break;
        case 0x026Du:
            vm->cpu.ip = 0x026Du;
            st = pr_vm_call_far(vm, 0x0272u, 0x0AF8u, 0x0A76u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0272u:
            vm->cpu.ip = 0x0272u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0275u; break;
        case 0x0275u:
            vm->cpu.ip = 0x0275u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6800u)));
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6802u)));
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0282u; break;
        case 0x0282u:
            vm->cpu.ip = 0x0282u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x0285u; break;
        case 0x0285u:
            vm->cpu.ip = 0x0285u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6804u)));
            pc = 0x0288u; break;
        case 0x0288u:
            vm->cpu.ip = 0x0288u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6806u)));
            pc = 0x028Cu; break;
        case 0x028Cu:
            vm->cpu.ip = 0x028Cu;
            vm->cpu.cx = (uint16_t)(0x0005u);
            pc = 0x028Fu; break;
        case 0x028Fu:
            vm->cpu.ip = 0x028Fu;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            st = pr_vm_call_far(vm, 0x0296u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0299u; break;
        case 0x0299u:
            vm->cpu.ip = 0x0299u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x029Cu; break;
        case 0x029Cu:
            vm->cpu.ip = 0x029Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6808u)));
            pc = 0x029Fu; break;
        case 0x029Fu:
            vm->cpu.ip = 0x029Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x680Au)));
            pc = 0x02A3u; break;
        case 0x02A3u:
            vm->cpu.ip = 0x02A3u;
            vm->cpu.cx = (uint16_t)(0x00FAu);
            pc = 0x02A6u; break;
        case 0x02A6u:
            vm->cpu.ip = 0x02A6u;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x02A8u; break;
        case 0x02A8u:
            vm->cpu.ip = 0x02A8u;
            st = pr_vm_call_far(vm, 0x02ADu, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02ADu:
            vm->cpu.ip = 0x02ADu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x02B3u; break;
        case 0x02B3u:
            vm->cpu.ip = 0x02B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x680Cu)));
            pc = 0x02B6u; break;
        case 0x02B6u:
            vm->cpu.ip = 0x02B6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x680Eu)));
            pc = 0x02BAu; break;
        case 0x02BAu:
            vm->cpu.ip = 0x02BAu;
            vm->cpu.cx = (uint16_t)(0x0898u);
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x02BFu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            st = pr_vm_call_far(vm, 0x02C4u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02C4u:
            vm->cpu.ip = 0x02C4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x02C7u; break;
        case 0x02C7u:
            vm->cpu.ip = 0x02C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x02CAu; break;
        case 0x02CAu:
            vm->cpu.ip = 0x02CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x02CDu; break;
        case 0x02CDu:
            vm->cpu.ip = 0x02CDu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x02D1u; break;
        case 0x02D1u:
            vm->cpu.ip = 0x02D1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x02D4u; break;
        case 0x02D4u:
            vm->cpu.ip = 0x02D4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.dx));
            pc = 0x02D7u; break;
        case 0x02D7u:
            vm->cpu.ip = 0x02D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x02DDu; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0322u : 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x02E5u; break;
        case 0x02E5u:
            vm->cpu.ip = 0x02E5u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D9Cu)));
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x02F1u : 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D9Au)));
            pc = 0x02EFu; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            pc = pr_cc_e(&vm->cpu) ? 0x0322u : 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x02F4u; break;
        case 0x02F4u:
            vm->cpu.ip = 0x02F4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x02F9u; break;
        case 0x02F9u:
            vm->cpu.ip = 0x02F9u;
            pc = pr_cc_le(&vm->cpu) ? 0x030Fu : 0x02FBu; break;
        case 0x02FBu:
            vm->cpu.ip = 0x02FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x02FEu; break;
        case 0x02FEu:
            vm->cpu.ip = 0x02FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x0302u; break;
        case 0x0302u:
            vm->cpu.ip = 0x0302u;
            pr_vm_cbw(vm);
            pc = 0x0303u; break;
        case 0x0303u:
            vm->cpu.ip = 0x0303u;
            vm->cpu.dx = (uint16_t)(0x0190u);
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0308u; break;
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            pr_vm_cwd(vm);
            pc = 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x0312u; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0316u; break;
        case 0x0316u:
            vm->cpu.ip = 0x0316u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x031Au; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x031Du; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.dx));
            pc = 0x0320u; break;
        case 0x0320u:
            vm->cpu.ip = 0x0320u;
            pc = 0x02D7u; break;
        case 0x0322u:
            vm->cpu.ip = 0x0322u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84D5u))));
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0327u; break;
        case 0x0327u:
            vm->cpu.ip = 0x0327u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0329u; break;
        case 0x0329u:
            vm->cpu.ip = 0x0329u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu)));
            pc = 0x0332u; break;
        case 0x0332u:
            vm->cpu.ip = 0x0332u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0334u; break;
        case 0x0334u:
            vm->cpu.ip = 0x0334u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0336u; break;
        case 0x0336u:
            vm->cpu.ip = 0x0336u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x033Au; break;
        case 0x033Au:
            vm->cpu.ip = 0x033Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0340u; break;
        case 0x0340u:
            vm->cpu.ip = 0x0340u;
            st = pr_vm_call_far(vm, 0x0345u, 0x0AF8u, 0x0A76u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0348u; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x034Bu; break;
        case 0x034Bu:
            vm->cpu.ip = 0x034Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x034Fu; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0352u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0020u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0020_0000(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
