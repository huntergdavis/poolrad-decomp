#include "poolrad/batch16c_vm.h"

/* OVL_006F_0010: canonical_seg=0x006F entry=0x0010 reachable_end=0x0197 (391 code B, 424 bound B) */
pr_vm_status pr_vm_body_ovl_006f_0010(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0010u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0010u:
            vm->cpu.ip = 0x0010u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0013u; break;
        case 0x0013u:
            vm->cpu.ip = 0x0013u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x020Cu));
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x001Au; break;
        case 0x001Au:
            vm->cpu.ip = 0x001Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x001Cu; break;
        case 0x001Cu:
            vm->cpu.ip = 0x001Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x001Fu; break;
        case 0x001Fu:
            vm->cpu.ip = 0x001Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.ax));
            pc = 0x0023u; break;
        case 0x0023u:
            vm->cpu.ip = 0x0023u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0024u; break;
        case 0x0024u:
            vm->cpu.ip = 0x0024u;
            st = pr_vm_call_near(vm, 0x0027u, 0x02AEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0027u:
            vm->cpu.ip = 0x0027u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF4u));
            pc = 0x002Bu; break;
        case 0x002Bu:
            vm->cpu.ip = 0x002Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x002Cu; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x002Du; break;
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x0030u; break;
        case 0x0030u:
            vm->cpu.ip = 0x0030u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0031u; break;
        case 0x0031u:
            vm->cpu.ip = 0x0031u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0032u; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            st = pr_vm_call_far(vm, 0x0037u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0037u:
            vm->cpu.ip = 0x0037u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x003Au; break;
        case 0x003Au:
            vm->cpu.ip = 0x003Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x003Cu; break;
        case 0x003Cu:
            vm->cpu.ip = 0x003Cu;
            st = pr_vm_call_far(vm, 0x0041u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            st = pr_vm_call_far(vm, 0x0046u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0046u:
            vm->cpu.ip = 0x0046u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            pc = pr_cc_ne(&vm->cpu) ? 0x004Du : 0x004Au; break;
        case 0x004Au:
            vm->cpu.ip = 0x004Au;
            pc = 0x0191u; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0052u; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0053u; break;
        case 0x0053u:
            vm->cpu.ip = 0x0053u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF4u));
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x005Du; break;
        case 0x005Du:
            vm->cpu.ip = 0x005Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x005Eu; break;
        case 0x005Eu:
            vm->cpu.ip = 0x005Eu;
            st = pr_vm_call_far(vm, 0x0063u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0063u:
            vm->cpu.ip = 0x0063u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0067u; break;
        case 0x0067u:
            vm->cpu.ip = 0x0067u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            st = pr_vm_call_far(vm, 0x006Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            st = pr_vm_call_far(vm, 0x0072u, 0x0AF8u, 0x04F7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0077u; break;
        case 0x0077u:
            vm->cpu.ip = 0x0077u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0078u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            st = pr_vm_call_far(vm, 0x007Du, 0x0AF8u, 0x0567u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            st = pr_vm_call_far(vm, 0x0088u, 0x0AF8u, 0x0A04u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x008Au; break;
        case 0x008Au:
            vm->cpu.ip = 0x008Au;
            pc = pr_cc_e(&vm->cpu) ? 0x008Fu : 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            pc = 0x0186u; break;
        case 0x008Fu:
            vm->cpu.ip = 0x008Fu;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0093u; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            st = pr_vm_call_far(vm, 0x0098u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0098u:
            vm->cpu.ip = 0x0098u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x00A2u; break;
        case 0x00A2u:
            vm->cpu.ip = 0x00A2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00A3u; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00AAu; break;
        case 0x00AAu:
            vm->cpu.ip = 0x00AAu;
            st = pr_vm_call_far(vm, 0x00AFu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00AFu:
            vm->cpu.ip = 0x00AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x00B9u; break;
        case 0x00B9u:
            vm->cpu.ip = 0x00B9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00DDu : 0x00BBu; break;
        case 0x00BBu:
            vm->cpu.ip = 0x00BBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00BEu; break;
        case 0x00BEu:
            vm->cpu.ip = 0x00BEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00C4u; break;
        case 0x00C4u:
            vm->cpu.ip = 0x00C4u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x00D8u; break;
        case 0x00D8u:
            vm->cpu.ip = 0x00D8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            pc = 0x00FFu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00E0u; break;
        case 0x00E0u:
            vm->cpu.ip = 0x00E0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x00E3u; break;
        case 0x00E3u:
            vm->cpu.ip = 0x00E3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x00EAu; break;
        case 0x00EAu:
            vm->cpu.ip = 0x00EAu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x00EEu; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x00F5u; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x00F9u; break;
        case 0x00F9u:
            vm->cpu.ip = 0x00F9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x00FCu; break;
        case 0x00FCu:
            vm->cpu.ip = 0x00FCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x00FFu; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x0103u; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0104u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0108u; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x010Au; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x010Eu; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            st = pr_vm_call_far(vm, 0x0113u, 0x0AF8u, 0x08E1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0113u:
            vm->cpu.ip = 0x0113u;
            st = pr_vm_call_far(vm, 0x0118u, 0x0AF8u, 0x081Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x011Bu; break;
        case 0x011Bu:
            vm->cpu.ip = 0x011Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0122u; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0125u; break;
        case 0x0125u:
            vm->cpu.ip = 0x0125u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0153u : 0x012Du; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0130u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0131u; break;
        case 0x0131u:
            vm->cpu.ip = 0x0131u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0132u; break;
        case 0x0132u:
            vm->cpu.ip = 0x0132u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0136u; break;
        case 0x0136u:
            vm->cpu.ip = 0x0136u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0137u; break;
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            st = pr_vm_call_far(vm, 0x013Cu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x013Cu:
            vm->cpu.ip = 0x013Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0153u : 0x013Eu; break;
        case 0x013Eu:
            vm->cpu.ip = 0x013Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0141u; break;
        case 0x0141u:
            vm->cpu.ip = 0x0141u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0146u; break;
        case 0x0146u:
            vm->cpu.ip = 0x0146u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x014Eu; break;
        case 0x014Eu:
            vm->cpu.ip = 0x014Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            pc = 0x0125u; break;
        case 0x0153u:
            vm->cpu.ip = 0x0153u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0159u; break;
        case 0x0159u:
            vm->cpu.ip = 0x0159u;
            pc = pr_cc_e(&vm->cpu) ? 0x0183u : 0x015Bu; break;
        case 0x015Bu:
            vm->cpu.ip = 0x015Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF4u));
            pc = 0x015Fu; break;
        case 0x015Fu:
            vm->cpu.ip = 0x015Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0161u; break;
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            vm->cpu.di = (uint16_t)(0x000Du);
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0165u; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0166u; break;
        case 0x0166u:
            vm->cpu.ip = 0x0166u;
            st = pr_vm_call_far(vm, 0x016Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x016Bu:
            vm->cpu.ip = 0x016Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0170u; break;
        case 0x0170u:
            vm->cpu.ip = 0x0170u;
            st = pr_vm_call_far(vm, 0x0175u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0178u; break;
        case 0x0178u:
            vm->cpu.ip = 0x0178u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0179u; break;
        case 0x0179u:
            vm->cpu.ip = 0x0179u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x017Au; break;
        case 0x017Au:
            vm->cpu.ip = 0x017Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x017Du; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            st = pr_vm_call_far(vm, 0x0183u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            pc = 0x007Du; break;
        case 0x0186u:
            vm->cpu.ip = 0x0186u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF4u));
            pc = 0x018Au; break;
        case 0x018Au:
            vm->cpu.ip = 0x018Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x018Cu; break;
        case 0x018Cu:
            vm->cpu.ip = 0x018Cu;
            st = pr_vm_call_far(vm, 0x0191u, 0x0AF8u, 0x05C1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0191u:
            vm->cpu.ip = 0x0191u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0193u; break;
        case 0x0193u:
            vm->cpu.ip = 0x0193u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_0010(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006f_0010(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
