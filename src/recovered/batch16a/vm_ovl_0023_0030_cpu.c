#include "poolrad/batch16a_vm.h"

/* OVL_0023_0030: canonical_seg=0x0023 entry=0x0030 reachable_end=0x022E (510 code B, 521 bound B) */
pr_vm_status pr_vm_body_ovl_0023_0030(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0030u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0030u:
            vm->cpu.ip = 0x0030u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0031u; break;
        case 0x0031u:
            vm->cpu.ip = 0x0031u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0033u; break;
        case 0x0033u:
            vm->cpu.ip = 0x0033u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0048u));
            pc = 0x0036u; break;
        case 0x0036u:
            vm->cpu.ip = 0x0036u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC5u), (uint8_t)(0x01u));
            pc = 0x003Au; break;
        case 0x003Au:
            vm->cpu.ip = 0x003Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x003Du; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0044u; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x004Au; break;
        case 0x004Au:
            vm->cpu.ip = 0x004Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0052u : 0x004Fu; break;
        case 0x004Fu:
            vm->cpu.ip = 0x004Fu;
            pc = 0x0146u; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0056u; break;
        case 0x0056u:
            vm->cpu.ip = 0x0056u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x005Au; break;
        case 0x005Au:
            vm->cpu.ip = 0x005Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x005Bu; break;
        case 0x005Bu:
            vm->cpu.ip = 0x005Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            vm->cpu.ax = (uint16_t)(0x001Eu);
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0060u; break;
        case 0x0060u:
            vm->cpu.ip = 0x0060u;
            st = pr_vm_call_far(vm, 0x0065u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Au);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x006Du; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0078u : 0x006Fu; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0072u; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Au), (uint16_t)(0x0001u));
            pc = 0x0078u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x007Bu; break;
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Au)));
            pc = 0x007Fu; break;
        case 0x007Fu:
            vm->cpu.ip = 0x007Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0086u; break;
        case 0x0086u:
            vm->cpu.ip = 0x0086u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE7u));
            pc = 0x0089u; break;
        case 0x0089u:
            vm->cpu.ip = 0x0089u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x008Au; break;
        case 0x008Au:
            vm->cpu.ip = 0x008Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            vm->cpu.ax = (uint16_t)(0x0010u);
            pc = 0x008Eu; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x008Fu; break;
        case 0x008Fu:
            vm->cpu.ip = 0x008Fu;
            st = pr_vm_call_far(vm, 0x0094u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0094u:
            vm->cpu.ip = 0x0094u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u))));
            pc = 0x009Du; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x00A2u; break;
        case 0x00A2u:
            vm->cpu.ip = 0x00A2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u)));
            pc = 0x00A5u; break;
        case 0x00A5u:
            vm->cpu.ip = 0x00A5u;
            pc = pr_cc_a(&vm->cpu) ? 0x00DBu : 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00AAu; break;
        case 0x00AAu:
            vm->cpu.ip = 0x00AAu;
            pc = 0x00AFu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x00AFu; break;
        case 0x00AFu:
            vm->cpu.ip = 0x00AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u))));
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00B6u; break;
        case 0x00B6u:
            vm->cpu.ip = 0x00B6u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE7u))));
            pc = 0x00B9u; break;
        case 0x00B9u:
            vm->cpu.ip = 0x00B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u))));
            pc = 0x00BCu; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00BEu; break;
        case 0x00BEu:
            vm->cpu.ip = 0x00BEu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u))));
            pc = 0x00C3u; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00C5u; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            vm->cpu.ax = (uint16_t)(0x001Eu);
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFC8u), (uint8_t)(pr_cpu_bl(&vm->cpu)));
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u))));
            pc = 0x00D6u; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u)));
            pc = 0x00D9u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00ACu : 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x00DEu; break;
        case 0x00DEu:
            vm->cpu.ip = 0x00DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC7u))));
            pc = 0x00E7u; break;
        case 0x00E7u:
            vm->cpu.ip = 0x00E7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00EAu; break;
        case 0x00EAu:
            vm->cpu.ip = 0x00EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x00ECu; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u)));
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pc = pr_cc_a(&vm->cpu) ? 0x0118u : 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            pc = 0x00F9u; break;
        case 0x00F6u:
            vm->cpu.ip = 0x00F6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x00F9u; break;
        case 0x00F9u:
            vm->cpu.ip = 0x00F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u))));
            pc = 0x00FCu; break;
        case 0x00FCu:
            vm->cpu.ip = 0x00FCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0101u; break;
        case 0x0101u:
            vm->cpu.ip = 0x0101u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0103u; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0106u; break;
        case 0x0106u:
            vm->cpu.ip = 0x0106u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u))));
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x010Bu; break;
        case 0x010Bu:
            vm->cpu.ip = 0x010Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFC8u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u))));
            pc = 0x0113u; break;
        case 0x0113u:
            vm->cpu.ip = 0x0113u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u)));
            pc = 0x0116u; break;
        case 0x0116u:
            vm->cpu.ip = 0x0116u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00F6u : 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x011Bu; break;
        case 0x011Bu:
            vm->cpu.ip = 0x011Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0121u; break;
        case 0x0121u:
            vm->cpu.ip = 0x0121u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0122u; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0125u; break;
        case 0x0125u:
            vm->cpu.ip = 0x0125u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0126u; break;
        case 0x0126u:
            vm->cpu.ip = 0x0126u;
            st = pr_vm_call_far(vm, 0x012Bu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x1Eu));
            pc = 0x0132u; break;
        case 0x0132u:
            vm->cpu.ip = 0x0132u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0139u; break;
        case 0x0139u:
            vm->cpu.ip = 0x0139u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x013Du; break;
        case 0x013Du:
            vm->cpu.ip = 0x013Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0140u; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0143u; break;
        case 0x0143u:
            vm->cpu.ip = 0x0143u;
            pc = 0x0047u; break;
        case 0x0146u:
            vm->cpu.ip = 0x0146u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0148u; break;
        case 0x0148u:
            vm->cpu.ip = 0x0148u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x014Cu; break;
        case 0x014Cu:
            vm->cpu.ip = 0x014Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x014Eu; break;
        case 0x014Eu:
            vm->cpu.ip = 0x014Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x014Fu; break;
        case 0x014Fu:
            vm->cpu.ip = 0x014Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0154u; break;
        case 0x0154u:
            vm->cpu.ip = 0x0154u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0155u; break;
        case 0x0155u:
            vm->cpu.ip = 0x0155u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0157u; break;
        case 0x0157u:
            vm->cpu.ip = 0x0157u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0158u; break;
        case 0x0158u:
            vm->cpu.ip = 0x0158u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x015Bu; break;
        case 0x015Bu:
            vm->cpu.ip = 0x015Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x015Cu; break;
        case 0x015Cu:
            vm->cpu.ip = 0x015Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x015Du; break;
        case 0x015Du:
            vm->cpu.ip = 0x015Du;
            vm->cpu.di = (uint16_t)(0x001Fu);
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0161u; break;
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0162u; break;
        case 0x0162u:
            vm->cpu.ip = 0x0162u;
            st = pr_vm_call_far(vm, 0x0167u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0167u:
            vm->cpu.ip = 0x0167u;
            st = pr_vm_call_far(vm, 0x016Cu, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x016Cu:
            vm->cpu.ip = 0x016Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x0173u; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0176u; break;
        case 0x0176u:
            vm->cpu.ip = 0x0176u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0179u; break;
        case 0x0179u:
            vm->cpu.ip = 0x0179u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBDu));
            pc = 0x017Cu; break;
        case 0x017Cu:
            vm->cpu.ip = 0x017Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x017Du; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            vm->cpu.di = (uint16_t)(0x0024u);
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0182u; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0183u; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            st = pr_vm_call_far(vm, 0x0188u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0188u:
            vm->cpu.ip = 0x0188u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB9u));
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x018Cu; break;
        case 0x018Cu:
            vm->cpu.ip = 0x018Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x018Du; break;
        case 0x018Du:
            vm->cpu.ip = 0x018Du;
            vm->cpu.di = (uint16_t)(0x002Cu);
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0191u; break;
        case 0x0191u:
            vm->cpu.ip = 0x0191u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0192u; break;
        case 0x0192u:
            vm->cpu.ip = 0x0192u;
            st = pr_vm_call_far(vm, 0x0197u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0197u:
            vm->cpu.ip = 0x0197u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Au; break;
        case 0x019Au:
            vm->cpu.ip = 0x019Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x019Cu; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Du; break;
        case 0x019Du:
            vm->cpu.ip = 0x019Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A0u; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01A2u; break;
        case 0x01A2u:
            vm->cpu.ip = 0x01A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A3u; break;
        case 0x01A3u:
            vm->cpu.ip = 0x01A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A6u; break;
        case 0x01A6u:
            vm->cpu.ip = 0x01A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A9u; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x01ABu; break;
        case 0x01ABu:
            vm->cpu.ip = 0x01ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x01AFu; break;
        case 0x01AFu:
            vm->cpu.ip = 0x01AFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC5u));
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
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01BDu; break;
        case 0x01BDu:
            vm->cpu.ip = 0x01BDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01BFu; break;
        case 0x01BFu:
            vm->cpu.ip = 0x01BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x01C2u; break;
        case 0x01C2u:
            vm->cpu.ip = 0x01C2u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x01C3u; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01C4u; break;
        case 0x01C4u:
            vm->cpu.ip = 0x01C4u;
            st = pr_vm_call_far(vm, 0x01C9u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x01D5u; break;
        case 0x01D5u:
            vm->cpu.ip = 0x01D5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x01D9u; break;
        case 0x01D9u:
            vm->cpu.ip = 0x01D9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x01DCu; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x01E3u; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x01E6u; break;
        case 0x01E6u:
            vm->cpu.ip = 0x01E6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x01EAu; break;
        case 0x01EAu:
            vm->cpu.ip = 0x01EAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x01F0u; break;
        case 0x01F0u:
            vm->cpu.ip = 0x01F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x01F3u; break;
        case 0x01F3u:
            vm->cpu.ip = 0x01F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x01F6u; break;
        case 0x01F6u:
            vm->cpu.ip = 0x01F6u;
            pc = pr_cc_e(&vm->cpu) ? 0x0228u : 0x01F8u; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FEu; break;
        case 0x01FEu:
            vm->cpu.ip = 0x01FEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0204u; break;
        case 0x0204u:
            vm->cpu.ip = 0x0204u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            st = pr_vm_call_far(vm, 0x0215u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0215u:
            vm->cpu.ip = 0x0215u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x021Cu; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            pc = 0x01F0u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x022Au; break;
        case 0x022Au:
            vm->cpu.ip = 0x022Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x022Bu; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            pr_vm_retf(vm, 0x0010u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0023_0030(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0023u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0023_0030(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
