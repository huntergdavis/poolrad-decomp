#include "poolrad/batch16c_vm.h"

/* OVL_007D_0000: canonical_seg=0x007D entry=0x0000 reachable_end=0x02F2 (754 code B, 754 bound B) */
pr_vm_status pr_vm_body_ovl_007d_0000(pr_vm *vm)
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
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Cu));
            pc = 0x0006u; break;
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x000Bu; break;
        case 0x000Bu:
            vm->cpu.ip = 0x000Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0020u : 0x000Du; break;
        case 0x000Du:
            vm->cpu.ip = 0x000Du;
            vm->cpu.di = (uint16_t)(0x471Eu);
            pc = 0x0010u; break;
        case 0x0010u:
            vm->cpu.ip = 0x0010u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0012u; break;
        case 0x0012u:
            vm->cpu.ip = 0x0012u;
            vm->cpu.ax = (uint16_t)(0x0048u);
            pc = 0x0015u; break;
        case 0x0015u:
            vm->cpu.ip = 0x0015u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0016u; break;
        case 0x0016u:
            vm->cpu.ip = 0x0016u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0018u; break;
        case 0x0018u:
            vm->cpu.ip = 0x0018u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0019u; break;
        case 0x0019u:
            vm->cpu.ip = 0x0019u;
            st = pr_vm_call_far(vm, 0x001Eu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            pc = 0x005Cu; break;
        case 0x0020u:
            vm->cpu.ip = 0x0020u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x00u));
            pc = 0x0024u; break;
        case 0x0024u:
            vm->cpu.ip = 0x0024u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0028u; break;
        case 0x0028u:
            vm->cpu.ip = 0x0028u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x002Bu; break;
        case 0x002Bu:
            vm->cpu.ip = 0x002Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x002Du; break;
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x471Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0034u; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            pc = pr_cc_e(&vm->cpu) ? 0x003Au : 0x0036u; break;
        case 0x0036u:
            vm->cpu.ip = 0x0036u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x01u));
            pc = 0x003Au; break;
        case 0x003Au:
            vm->cpu.ip = 0x003Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x003Du; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0053u : 0x0043u; break;
        case 0x0043u:
            vm->cpu.ip = 0x0043u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0046u; break;
        case 0x0046u:
            vm->cpu.ip = 0x0046u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu)));
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pc = pr_cc_be(&vm->cpu) ? 0x0028u : 0x0053u; break;
        case 0x0053u:
            vm->cpu.ip = 0x0053u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            pc = pr_cc_ne(&vm->cpu) ? 0x005Cu : 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            pc = 0x02ECu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0061u; break;
        case 0x0061u:
            vm->cpu.ip = 0x0061u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0064u; break;
        case 0x0064u:
            vm->cpu.ip = 0x0064u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0067u; break;
        case 0x0067u:
            vm->cpu.ip = 0x0067u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x006Au; break;
        case 0x006Au:
            vm->cpu.ip = 0x006Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x006Eu; break;
        case 0x006Eu:
            vm->cpu.ip = 0x006Eu;
            pc = pr_cc_le(&vm->cpu) ? 0x008Eu : 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x0075u; break;
        case 0x0075u:
            vm->cpu.ip = 0x0075u;
            pr_vm_cbw(vm);
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0078u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x007Au; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x363Au)));
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0087u; break;
        case 0x0087u:
            vm->cpu.ip = 0x0087u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x0089u; break;
        case 0x0089u:
            vm->cpu.ip = 0x0089u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            pc = 0x006Au; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            pc = pr_cc_a(&vm->cpu) ? 0x0097u : 0x0094u; break;
        case 0x0094u:
            vm->cpu.ip = 0x0094u;
            pc = 0x02ECu; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x000Au); }
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x00A3u : 0x009Du; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x0Au));
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            pc = 0x00A9u; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x00ADu; break;
        case 0x00ADu:
            vm->cpu.ip = 0x00ADu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x00B0u; break;
        case 0x00B0u:
            vm->cpu.ip = 0x00B0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x00B7u; break;
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00C5u : 0x00C2u; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            pc = 0x02D8u; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x471Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00D6u : 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pc = 0x02BFu; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x00D9u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00DDu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x471Du), (uint8_t)(0x00u));
            pc = 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x00E9u; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x00EEu; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint16_t)(vm->cpu.ax));
            pc = 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint16_t)(vm->cpu.dx));
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x00F7u; break;
        case 0x00F7u:
            vm->cpu.ip = 0x00F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0103u; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.dx));
            pc = 0x0106u; break;
        case 0x0106u:
            vm->cpu.ip = 0x0106u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0112u; break;
        case 0x0112u:
            vm->cpu.ip = 0x0112u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.dx));
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x011Bu; break;
        case 0x011Bu:
            vm->cpu.ip = 0x011Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint16_t)(vm->cpu.ax));
            pc = 0x0126u; break;
        case 0x0126u:
            vm->cpu.ip = 0x0126u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(vm->cpu.dx));
            pc = 0x0129u; break;
        case 0x0129u:
            vm->cpu.ip = 0x0129u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x012Cu; break;
        case 0x012Cu:
            vm->cpu.ip = 0x012Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0130u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u))));
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            pc = pr_cc_e(&vm->cpu) ? 0x0157u : 0x0137u; break;
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x013Au; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x013Eu; break;
        case 0x013Eu:
            vm->cpu.ip = 0x013Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x0142u; break;
        case 0x0142u:
            vm->cpu.ip = 0x0142u;
            pc = pr_cc_e(&vm->cpu) ? 0x0157u : 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0147u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x014Fu; break;
        case 0x014Fu:
            vm->cpu.ip = 0x014Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.dx));
            pc = 0x0155u; break;
        case 0x0155u:
            vm->cpu.ip = 0x0155u;
            pc = 0x0137u; break;
        case 0x0157u:
            vm->cpu.ip = 0x0157u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x00u));
            pc = 0x015Bu; break;
        case 0x015Bu:
            vm->cpu.ip = 0x015Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x015Eu; break;
        case 0x015Eu:
            vm->cpu.ip = 0x015Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0161u; break;
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0166u : 0x0163u; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            pc = 0x028Eu; break;
        case 0x0166u:
            vm->cpu.ip = 0x0166u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x016Au; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            pc = pr_cc_e(&vm->cpu) ? 0x016Fu : 0x016Cu; break;
        case 0x016Cu:
            vm->cpu.ip = 0x016Cu;
            pc = 0x028Eu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x0172u; break;
        case 0x0172u:
            vm->cpu.ip = 0x0172u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x0175u; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x0178u; break;
        case 0x0178u:
            vm->cpu.ip = 0x0178u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0183u : 0x017Au; break;
        case 0x017Au:
            vm->cpu.ip = 0x017Au;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x017Du; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0183u : 0x017Fu; break;
        case 0x017Fu:
            vm->cpu.ip = 0x017Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x01u));
            pc = 0x0183u; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x0186u; break;
        case 0x0186u:
            vm->cpu.ip = 0x0186u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x01A1u : 0x018Du; break;
        case 0x018Du:
            vm->cpu.ip = 0x018Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x0198u; break;
        case 0x0198u:
            vm->cpu.ip = 0x0198u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint16_t)(vm->cpu.ax));
            pc = 0x019Bu; break;
        case 0x019Bu:
            vm->cpu.ip = 0x019Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint16_t)(vm->cpu.dx));
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            pc = 0x0239u; break;
        case 0x01A1u:
            vm->cpu.ip = 0x01A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01A6u; break;
        case 0x01A6u:
            vm->cpu.ip = 0x01A6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x01A9u; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u)));
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            pc = pr_cc_ae(&vm->cpu) ? 0x01DAu : 0x01AFu; break;
        case 0x01AFu:
            vm->cpu.ip = 0x01AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x01B7u; break;
        case 0x01B7u:
            vm->cpu.ip = 0x01B7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01C2u; break;
        case 0x01C2u:
            vm->cpu.ip = 0x01C2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x471Du), (uint8_t)(0x01u));
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x01CAu; break;
        case 0x01CAu:
            vm->cpu.ip = 0x01CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x01CEu; break;
        case 0x01CEu:
            vm->cpu.ip = 0x01CEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint16_t)(vm->cpu.ax));
            pc = 0x01D5u; break;
        case 0x01D5u:
            vm->cpu.ip = 0x01D5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint16_t)(vm->cpu.dx));
            pc = 0x01D8u; break;
        case 0x01D8u:
            vm->cpu.ip = 0x01D8u;
            pc = 0x0239u; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x01DDu; break;
        case 0x01DDu:
            vm->cpu.ip = 0x01DDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x01E1u; break;
        case 0x01E1u:
            vm->cpu.ip = 0x01E1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint16_t)(vm->cpu.ax));
            pc = 0x01E8u; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(vm->cpu.dx));
            pc = 0x01EBu; break;
        case 0x01EBu:
            vm->cpu.ip = 0x01EBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x01EEu; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x01F4u; break;
        case 0x01F4u:
            vm->cpu.ip = 0x01F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x01F7u; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F8u; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x01FBu; break;
        case 0x01FBu:
            vm->cpu.ip = 0x01FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x01FEu; break;
        case 0x01FEu:
            vm->cpu.ip = 0x01FEu;
            st = pr_vm_call_far(vm, 0x0203u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0211u; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            pc = pr_cc_ne(&vm->cpu) ? 0x022Du : 0x0213u; break;
        case 0x0213u:
            vm->cpu.ip = 0x0213u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            pc = pr_cc_ne(&vm->cpu) ? 0x022Du : 0x0219u; break;
        case 0x0219u:
            vm->cpu.ip = 0x0219u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x021Cu; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint16_t)(vm->cpu.ax));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint16_t)(vm->cpu.dx));
            pc = 0x022Bu; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            pc = 0x0239u; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x0230u; break;
        case 0x0230u:
            vm->cpu.ip = 0x0230u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x0233u; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint16_t)(vm->cpu.ax));
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint16_t)(vm->cpu.dx));
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x023Cu; break;
        case 0x023Cu:
            vm->cpu.ip = 0x023Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0248u; break;
        case 0x0248u:
            vm->cpu.ip = 0x0248u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.dx));
            pc = 0x024Bu; break;
        case 0x024Bu:
            vm->cpu.ip = 0x024Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x0251u; break;
        case 0x0251u:
            vm->cpu.ip = 0x0251u;
            pc = pr_cc_e(&vm->cpu) ? 0x028Bu : 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0256u; break;
        case 0x0256u:
            vm->cpu.ip = 0x0256u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0259u; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0263u : 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            pc = pr_cc_e(&vm->cpu) ? 0x028Bu : 0x0263u; break;
        case 0x0263u:
            vm->cpu.ip = 0x0263u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0266u; break;
        case 0x0266u:
            vm->cpu.ip = 0x0266u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x026Au; break;
        case 0x026Au:
            vm->cpu.ip = 0x026Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x026Eu; break;
        case 0x026Eu:
            vm->cpu.ip = 0x026Eu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0278u : 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x0276u; break;
        case 0x0276u:
            vm->cpu.ip = 0x0276u;
            pc = pr_cc_e(&vm->cpu) ? 0x028Bu : 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0286u; break;
        case 0x0286u:
            vm->cpu.ip = 0x0286u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.dx));
            pc = 0x0289u; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            pc = 0x024Bu; break;
        case 0x028Bu:
            vm->cpu.ip = 0x028Bu;
            pc = 0x015Bu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0294u; break;
        case 0x0294u:
            vm->cpu.ip = 0x0294u;
            pc = pr_cc_e(&vm->cpu) ? 0x02BFu : 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x0299u; break;
        case 0x0299u:
            vm->cpu.ip = 0x0299u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x02ACu : 0x02A0u; break;
        case 0x02A0u:
            vm->cpu.ip = 0x02A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x02A3u; break;
        case 0x02A3u:
            vm->cpu.ip = 0x02A3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02A5u; break;
        case 0x02A5u:
            vm->cpu.ip = 0x02A5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x471Du), (uint8_t)(0x01u));
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x02AFu; break;
        case 0x02AFu:
            vm->cpu.ip = 0x02AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x02B3u; break;
        case 0x02B3u:
            vm->cpu.ip = 0x02B3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x02B7u; break;
        case 0x02B7u:
            vm->cpu.ip = 0x02B7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint16_t)(vm->cpu.ax));
            pc = 0x02BAu; break;
        case 0x02BAu:
            vm->cpu.ip = 0x02BAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint16_t)(vm->cpu.dx));
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            pc = 0x028Eu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x02C5u; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x02CAu; break;
        case 0x02CAu:
            vm->cpu.ip = 0x02CAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            pc = 0x00BAu; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x000Au); }
            pc = 0x02DCu; break;
        case 0x02DCu:
            vm->cpu.ip = 0x02DCu;
            pc = pr_cc_be(&vm->cpu) ? 0x02E4u : 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x000Au))); }
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            pc = 0x02E9u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x02E6u; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pc = 0x008Eu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x02EEu; break;
        case 0x02EEu:
            vm->cpu.ip = 0x02EEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x02EFu; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_007d_0000(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
