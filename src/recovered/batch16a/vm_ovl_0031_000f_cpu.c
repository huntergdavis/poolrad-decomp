#include "poolrad/batch16a_vm.h"

/* OVL_0031_000F: canonical_seg=0x0031 entry=0x000F reachable_end=0x0203 (500 code B, 500 bound B) */
pr_vm_status pr_vm_body_ovl_0031_000f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x000Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x000Fu:
            vm->cpu.ip = 0x000Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0010u; break;
        case 0x0010u:
            vm->cpu.ip = 0x0010u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0012u; break;
        case 0x0012u:
            vm->cpu.ip = 0x0012u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x0015u; break;
        case 0x0015u:
            vm->cpu.ip = 0x0015u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0018u; break;
        case 0x0018u:
            vm->cpu.ip = 0x0018u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x001Bu; break;
        case 0x001Bu:
            vm->cpu.ip = 0x001Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x001Cu; break;
        case 0x001Cu:
            vm->cpu.ip = 0x001Cu;
            st = pr_vm_call_near(vm, 0x001Fu, 0x0FC1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x001Fu:
            vm->cpu.ip = 0x001Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0022u; break;
        case 0x0022u:
            vm->cpu.ip = 0x0022u;
            st = pr_vm_call_far(vm, 0x0027u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0027u:
            vm->cpu.ip = 0x0027u;
            st = pr_vm_call_far(vm, 0x002Cu, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0035u; break;
        case 0x0035u:
            vm->cpu.ip = 0x0035u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0045u : 0x0037u; break;
        case 0x0037u:
            vm->cpu.ip = 0x0037u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x003Au; break;
        case 0x003Au:
            vm->cpu.ip = 0x003Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x003Du; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            st = pr_vm_call_far(vm, 0x0042u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0042u:
            vm->cpu.ip = 0x0042u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0045u; break;
        case 0x0045u:
            vm->cpu.ip = 0x0045u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u))));
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pc = pr_cc_e(&vm->cpu) ? 0x006Fu : 0x005Au; break;
        case 0x005Au:
            vm->cpu.ip = 0x005Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x005Eu; break;
        case 0x005Eu:
            vm->cpu.ip = 0x005Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x006Fu : 0x0060u; break;
        case 0x0060u:
            vm->cpu.ip = 0x0060u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0062u; break;
        case 0x0062u:
            vm->cpu.ip = 0x0062u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0063u; break;
        case 0x0063u:
            vm->cpu.ip = 0x0063u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0065u; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            st = pr_vm_call_far(vm, 0x006Bu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x006Bu:
            vm->cpu.ip = 0x006Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x006Du; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x00A6u : 0x006Fu; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0071u; break;
        case 0x0071u:
            vm->cpu.ip = 0x0071u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0072u; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0074u; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0075u; break;
        case 0x0075u:
            vm->cpu.ip = 0x0075u;
            st = pr_vm_call_far(vm, 0x007Au, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x007Du; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0098u : 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0086u; break;
        case 0x0086u:
            vm->cpu.ip = 0x0086u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0088u; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0089u; break;
        case 0x0089u:
            vm->cpu.ip = 0x0089u;
            st = pr_vm_call_far(vm, 0x008Eu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x0093u; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0096u; break;
        case 0x0096u:
            vm->cpu.ip = 0x0096u;
            pc = 0x00A6u; break;
        case 0x0098u:
            vm->cpu.ip = 0x0098u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x009Du; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            st = pr_vm_call_far(vm, 0x00A3u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00B9u; break;
        case 0x00B9u:
            vm->cpu.ip = 0x00B9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00C8u : 0x00BBu; break;
        case 0x00BBu:
            vm->cpu.ip = 0x00BBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x00BEu; break;
        case 0x00BEu:
            vm->cpu.ip = 0x00BEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00C2u; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            st = pr_vm_call_near(vm, 0x00C5u, 0x10D7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0106u : 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00DAu; break;
        case 0x00DAu:
            vm->cpu.ip = 0x00DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0106u : 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x00E9u; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00ECu; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00F5u; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00F6u; break;
        case 0x00F6u:
            vm->cpu.ip = 0x00F6u;
            st = pr_vm_call_far(vm, 0x00FBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x00FDu; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0101u; break;
        case 0x0101u:
            vm->cpu.ip = 0x0101u;
            st = pr_vm_call_far(vm, 0x0106u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0106u:
            vm->cpu.ip = 0x0106u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x010Au; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            pc = pr_cc_e(&vm->cpu) ? 0x010Fu : 0x010Cu; break;
        case 0x010Cu:
            vm->cpu.ip = 0x010Cu;
            pc = 0x01FDu; break;
        case 0x010Fu:
            vm->cpu.ip = 0x010Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0112u; break;
        case 0x0112u:
            vm->cpu.ip = 0x0112u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0116u; break;
        case 0x0116u:
            vm->cpu.ip = 0x0116u;
            st = pr_vm_call_near(vm, 0x0119u, 0x03E4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0119u:
            vm->cpu.ip = 0x0119u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x011Bu; break;
        case 0x011Bu:
            vm->cpu.ip = 0x011Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x012Eu : 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            st = pr_vm_call_far(vm, 0x0128u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            pc = 0x01FDu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0131u; break;
        case 0x0131u:
            vm->cpu.ip = 0x0131u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0136u; break;
        case 0x0136u:
            vm->cpu.ip = 0x0136u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x013Au; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            pc = pr_cc_be(&vm->cpu) ? 0x0169u : 0x013Cu; break;
        case 0x013Cu:
            vm->cpu.ip = 0x013Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x013Fu; break;
        case 0x013Fu:
            vm->cpu.ip = 0x013Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0147u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0148u; break;
        case 0x0148u:
            vm->cpu.ip = 0x0148u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x014Au; break;
        case 0x014Au:
            vm->cpu.ip = 0x014Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x014Du; break;
        case 0x014Du:
            vm->cpu.ip = 0x014Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x014Eu; break;
        case 0x014Eu:
            vm->cpu.ip = 0x014Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0153u; break;
        case 0x0153u:
            vm->cpu.ip = 0x0153u;
            st = pr_vm_call_far(vm, 0x0158u, 0x0096u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0158u:
            vm->cpu.ip = 0x0158u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x015Bu; break;
        case 0x015Bu:
            vm->cpu.ip = 0x015Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x015Eu; break;
        case 0x015Eu:
            vm->cpu.ip = 0x015Eu;
            st = pr_vm_call_far(vm, 0x0163u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0166u; break;
        case 0x0166u:
            vm->cpu.ip = 0x0166u;
            pc = 0x01FDu; break;
        case 0x0169u:
            vm->cpu.ip = 0x0169u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x016Cu; break;
        case 0x016Cu:
            vm->cpu.ip = 0x016Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0170u; break;
        case 0x0170u:
            vm->cpu.ip = 0x0170u;
            st = pr_vm_call_near(vm, 0x0173u, 0x0203u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0175u; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            pc = pr_cc_e(&vm->cpu) ? 0x0187u : 0x0177u; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x017Au; break;
        case 0x017Au:
            vm->cpu.ip = 0x017Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x017Du; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            st = pr_vm_call_far(vm, 0x0182u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0185u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            pc = 0x01FDu; break;
        case 0x0187u:
            vm->cpu.ip = 0x0187u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x018Au; break;
        case 0x018Au:
            vm->cpu.ip = 0x018Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x018Du; break;
        case 0x018Du:
            vm->cpu.ip = 0x018Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            st = pr_vm_call_near(vm, 0x0191u, 0x0545u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0191u:
            vm->cpu.ip = 0x0191u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0193u; break;
        case 0x0193u:
            vm->cpu.ip = 0x0193u;
            pc = pr_cc_e(&vm->cpu) ? 0x019Bu : 0x0195u; break;
        case 0x0195u:
            vm->cpu.ip = 0x0195u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pc = 0x01FDu; break;
        case 0x019Bu:
            vm->cpu.ip = 0x019Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01A1u; break;
        case 0x01A1u:
            vm->cpu.ip = 0x01A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01A2u; break;
        case 0x01A2u:
            vm->cpu.ip = 0x01A2u;
            st = pr_vm_call_near(vm, 0x01A5u, 0x13CAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01ABu; break;
        case 0x01ABu:
            vm->cpu.ip = 0x01ABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            st = pr_vm_call_near(vm, 0x01AFu, 0x0FC1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01AFu:
            vm->cpu.ip = 0x01AFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x01B6u; break;
        case 0x01B6u:
            vm->cpu.ip = 0x01B6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x01FDu : 0x01B8u; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C1u; break;
        case 0x01C1u:
            vm->cpu.ip = 0x01C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01C3u; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C4u; break;
        case 0x01C4u:
            vm->cpu.ip = 0x01C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01C6u; break;
        case 0x01C6u:
            vm->cpu.ip = 0x01C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            st = pr_vm_call_far(vm, 0x01CCu, 0x0068u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x01CEu; break;
        case 0x01CEu:
            vm->cpu.ip = 0x01CEu;
            pc = pr_cc_e(&vm->cpu) ? 0x01EEu : 0x01D0u; break;
        case 0x01D0u:
            vm->cpu.ip = 0x01D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01D3u; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x01D8u; break;
        case 0x01D8u:
            vm->cpu.ip = 0x01D8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x01DDu; break;
        case 0x01DDu:
            vm->cpu.ip = 0x01DDu;
            pc = pr_cc_le(&vm->cpu) ? 0x01EEu : 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01E6u; break;
        case 0x01E6u:
            vm->cpu.ip = 0x01E6u;
            st = pr_vm_call_near(vm, 0x01E9u, 0x0B3Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E9u:
            vm->cpu.ip = 0x01E9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01ECu; break;
        case 0x01ECu:
            vm->cpu.ip = 0x01ECu;
            pc = 0x01FBu; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01F4u; break;
        case 0x01F4u:
            vm->cpu.ip = 0x01F4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01F5u; break;
        case 0x01F5u:
            vm->cpu.ip = 0x01F5u;
            st = pr_vm_call_near(vm, 0x01F8u, 0x0F4Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01FBu; break;
        case 0x01FBu:
            vm->cpu.ip = 0x01FBu;
            pc = 0x01B2u; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0200u; break;
        case 0x0200u:
            vm->cpu.ip = 0x0200u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_000f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_000f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
