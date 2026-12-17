#include "poolrad/batch16d_vm.h"

/* OVL_03B9_00A2: canonical_seg=0x03B9 entry=0x00A2 reachable_end=0x048F (1005 code B, 1005 bound B) */
pr_vm_status pr_vm_body_ovl_03b9_00a2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x00A2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x00A2u:
            vm->cpu.ip = 0x00A2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x00A3u; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x00A5u; break;
        case 0x00A5u:
            vm->cpu.ip = 0x00A5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0128u));
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x00ADu; break;
        case 0x00ADu:
            vm->cpu.ip = 0x00ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00AEu; break;
        case 0x00AEu:
            vm->cpu.ip = 0x00AEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x00B6u; break;
        case 0x00B6u:
            vm->cpu.ip = 0x00B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00B7u; break;
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            st = pr_vm_call_far(vm, 0x00BCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x00BFu; break;
        case 0x00BFu:
            vm->cpu.ip = 0x00BFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            vm->cpu.di = (uint16_t)(0x6B0Au);
            pc = 0x00C4u; break;
        case 0x00C4u:
            vm->cpu.ip = 0x00C4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x00C5u; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            st = pr_vm_call_far(vm, 0x00CBu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x00D9u : 0x00CDu; break;
        case 0x00CDu:
            vm->cpu.ip = 0x00CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B1Cu)));
            pc = 0x00D4u; break;
        case 0x00D4u:
            vm->cpu.ip = 0x00D4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00D9u : 0x00D6u; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            pc = 0x0489u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00DCu; break;
        case 0x00DCu:
            vm->cpu.ip = 0x00DCu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x00DDu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00DEu; break;
        case 0x00DEu:
            vm->cpu.ip = 0x00DEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            st = pr_vm_call_near(vm, 0x00E2u, 0x048Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00E7u; break;
        case 0x00E7u:
            vm->cpu.ip = 0x00E7u;
            vm->cpu.di = (uint16_t)(0x6B0Au);
            pc = 0x00EAu; break;
        case 0x00EAu:
            vm->cpu.ip = 0x00EAu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00ECu; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            vm->cpu.ax = (uint16_t)(0x0008u);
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
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B1Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00FFu; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            vm->cpu.di = (uint16_t)(0x0093u);
            pc = 0x0103u; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0104u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            st = pr_vm_call_far(vm, 0x010Au, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0121u : 0x010Cu; break;
        case 0x010Cu:
            vm->cpu.ip = 0x010Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x010Fu; break;
        case 0x010Fu:
            vm->cpu.ip = 0x010Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            vm->cpu.di = (uint16_t)(0x0097u);
            pc = 0x0114u; break;
        case 0x0114u:
            vm->cpu.ip = 0x0114u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0116u; break;
        case 0x0116u:
            vm->cpu.ip = 0x0116u;
            st = pr_vm_call_far(vm, 0x011Bu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x011Bu:
            vm->cpu.ip = 0x011Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0121u : 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            pc = 0x0123u; break;
        case 0x0121u:
            vm->cpu.ip = 0x0121u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0126u; break;
        case 0x0126u:
            vm->cpu.ip = 0x0126u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x0129u; break;
        case 0x0129u:
            vm->cpu.ip = 0x0129u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x012Du; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Fu; break;
        case 0x012Fu:
            vm->cpu.ip = 0x012Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0131u; break;
        case 0x0131u:
            vm->cpu.ip = 0x0131u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0132u; break;
        case 0x0132u:
            vm->cpu.ip = 0x0132u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0136u; break;
        case 0x0136u:
            vm->cpu.ip = 0x0136u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0137u; break;
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x013Au; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x013Bu; break;
        case 0x013Bu:
            vm->cpu.ip = 0x013Bu;
            st = pr_vm_call_far(vm, 0x0140u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDDu));
            pc = 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0145u; break;
        case 0x0145u:
            vm->cpu.ip = 0x0145u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0146u; break;
        case 0x0146u:
            vm->cpu.ip = 0x0146u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x014Au; break;
        case 0x014Au:
            vm->cpu.ip = 0x014Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            st = pr_vm_call_far(vm, 0x0150u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0150u:
            vm->cpu.ip = 0x0150u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x0153u; break;
        case 0x0153u:
            vm->cpu.ip = 0x0153u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0154u; break;
        case 0x0154u:
            vm->cpu.ip = 0x0154u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0155u; break;
        case 0x0155u:
            vm->cpu.ip = 0x0155u;
            st = pr_vm_call_far(vm, 0x015Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x015Au:
            vm->cpu.ip = 0x015Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED8u));
            pc = 0x015Eu; break;
        case 0x015Eu:
            vm->cpu.ip = 0x015Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x015Fu; break;
        case 0x015Fu:
            vm->cpu.ip = 0x015Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            vm->cpu.di = (uint16_t)(0x009Du);
            pc = 0x0163u; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0165u; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            st = pr_vm_call_far(vm, 0x016Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x0171u; break;
        case 0x0171u:
            vm->cpu.ip = 0x0171u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0172u; break;
        case 0x0172u:
            vm->cpu.ip = 0x0172u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0173u; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x0176u; break;
        case 0x0176u:
            vm->cpu.ip = 0x0176u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0177u; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0178u; break;
        case 0x0178u:
            vm->cpu.ip = 0x0178u;
            st = pr_vm_call_far(vm, 0x017Du, 0x0802u, 0x0716u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0186u : 0x0183u; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            pc = 0x0489u; break;
        case 0x0186u:
            vm->cpu.ip = 0x0186u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0188u; break;
        case 0x0188u:
            vm->cpu.ip = 0x0188u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu), (uint8_t)(0x00u));
            pc = 0x018Fu; break;
        case 0x018Fu:
            vm->cpu.ip = 0x018Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0192u; break;
        case 0x0192u:
            vm->cpu.ip = 0x0192u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x0195u; break;
        case 0x0195u:
            vm->cpu.ip = 0x0195u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.es));
            pc = 0x0198u; break;
        case 0x0198u:
            vm->cpu.ip = 0x0198u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x019Bu; break;
        case 0x019Bu:
            vm->cpu.ip = 0x019Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x01A0u; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x01A3u; break;
        case 0x01A3u:
            vm->cpu.ip = 0x01A3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x01A6u; break;
        case 0x01A6u:
            vm->cpu.ip = 0x01A6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01A9u; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            vm->cpu.di = (uint16_t)(0x0093u);
            pc = 0x01B1u; break;
        case 0x01B1u:
            vm->cpu.ip = 0x01B1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01B3u; break;
        case 0x01B3u:
            vm->cpu.ip = 0x01B3u;
            st = pr_vm_call_far(vm, 0x01B8u, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x01D0u : 0x01BAu; break;
        case 0x01BAu:
            vm->cpu.ip = 0x01BAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x01D0u : 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x01C3u; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            pc = pr_cc_be(&vm->cpu) ? 0x01D0u : 0x01C9u; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x04u));
            pc = 0x01D0u; break;
        case 0x01D0u:
            vm->cpu.ip = 0x01D0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x01D3u; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x01D6u; break;
        case 0x01D6u:
            vm->cpu.ip = 0x01D6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x01u));
            pc = 0x01DBu; break;
        case 0x01DBu:
            vm->cpu.ip = 0x01DBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint8_t)(0x00u));
            pc = 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01E8u; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01EAu; break;
        case 0x01EAu:
            vm->cpu.ip = 0x01EAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD8u)));
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pc = pr_cc_be(&vm->cpu) ? 0x01F2u : 0x01EFu; break;
        case 0x01EFu:
            vm->cpu.ip = 0x01EFu;
            pc = 0x0451u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01F5u; break;
        case 0x01F5u:
            vm->cpu.ip = 0x01F5u;
            pc = 0x01FAu; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0200u; break;
        case 0x0200u:
            vm->cpu.ip = 0x0200u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0202u; break;
        case 0x0202u:
            vm->cpu.ip = 0x0202u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0203u; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0204u; break;
        case 0x0204u:
            vm->cpu.ip = 0x0204u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x020Bu; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0xFFFAu));
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x021Cu; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            st = pr_vm_call_far(vm, 0x0221u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0221u:
            vm->cpu.ip = 0x0221u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0004u))); }
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x022Bu; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x022Du; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x022Eu; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x022Fu; break;
        case 0x022Fu:
            vm->cpu.ip = 0x022Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x0232u; break;
        case 0x0232u:
            vm->cpu.ip = 0x0232u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0233u; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x0237u; break;
        case 0x0237u:
            vm->cpu.ip = 0x0237u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            st = pr_vm_call_far(vm, 0x023Du, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u))); }
            pc = 0x0241u; break;
        case 0x0241u:
            vm->cpu.ip = 0x0241u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0244u; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0247u; break;
        case 0x0247u:
            vm->cpu.ip = 0x0247u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x024Bu; break;
        case 0x024Bu:
            vm->cpu.ip = 0x024Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            st = pr_vm_call_far(vm, 0x0259u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u))); }
            pc = 0x025Du; break;
        case 0x025Du:
            vm->cpu.ip = 0x025Du;
            st = pr_vm_call_far(vm, 0x0262u, 0x0AF8u, 0x02B8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            pr_vm_cmp16(vm, vm->cpu.dx, 0x0000u);
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pc = pr_cc_g(&vm->cpu) ? 0x0274u : 0x0267u; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            pc = pr_cc_ge(&vm->cpu) ? 0x026Cu : 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            pc = 0x0446u; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0F3Cu);
            pc = 0x026Fu; break;
        case 0x026Fu:
            vm->cpu.ip = 0x026Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0274u : 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            pc = 0x0446u; break;
        case 0x0274u:
            vm->cpu.ip = 0x0274u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x027Au; break;
        case 0x027Au:
            vm->cpu.ip = 0x027Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x027Du; break;
        case 0x027Du:
            vm->cpu.ip = 0x027Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0280u; break;
        case 0x0280u:
            vm->cpu.ip = 0x0280u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0284u; break;
        case 0x0284u:
            vm->cpu.ip = 0x0284u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0287u; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0289u; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x028Bu; break;
        case 0x028Bu:
            vm->cpu.ip = 0x028Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x028Du; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0290u; break;
        case 0x0290u:
            vm->cpu.ip = 0x0290u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0292u; break;
        case 0x0292u:
            vm->cpu.ip = 0x0292u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0xFFFEu));
            pc = 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0297u; break;
        case 0x0297u:
            vm->cpu.ip = 0x0297u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0298u; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            st = pr_vm_call_far(vm, 0x029Du, 0x0464u, 0x248Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x029Du:
            vm->cpu.ip = 0x029Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x02A0u; break;
        case 0x02A0u:
            vm->cpu.ip = 0x02A0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02A2u; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x02A4u; break;
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x02A6u; break;
        case 0x02A6u:
            vm->cpu.ip = 0x02A6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x02A9u; break;
        case 0x02A9u:
            vm->cpu.ip = 0x02A9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x02ABu; break;
        case 0x02ABu:
            vm->cpu.ip = 0x02ABu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0xFFFEu)));
            pc = 0x02AFu; break;
        case 0x02AFu:
            vm->cpu.ip = 0x02AFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint16_t)(vm->cpu.di));
            pc = 0x02B2u; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint16_t)(vm->cpu.es));
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x02B8u; break;
        case 0x02B8u:
            vm->cpu.ip = 0x02B8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x02BBu; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x02BEu; break;
        case 0x02BEu:
            vm->cpu.ip = 0x02BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02BFu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u)));
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0004u));
            pc = 0x02C6u; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x02C7u; break;
        case 0x02C7u:
            vm->cpu.ip = 0x02C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02C8u; break;
        case 0x02C8u:
            vm->cpu.ip = 0x02C8u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x02CBu; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02CCu; break;
        case 0x02CCu:
            vm->cpu.ip = 0x02CCu;
            st = pr_vm_call_far(vm, 0x02D1u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D1u:
            vm->cpu.ip = 0x02D1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u))); }
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x02DBu; break;
        case 0x02DBu:
            vm->cpu.ip = 0x02DBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x02DDu; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u)));
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0006u));
            pc = 0x02E6u; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x02E7u; break;
        case 0x02E7u:
            vm->cpu.ip = 0x02E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02E8u; break;
        case 0x02E8u:
            vm->cpu.ip = 0x02E8u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            st = pr_vm_call_far(vm, 0x02F1u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0003u))); }
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x02F8u; break;
        case 0x02F8u:
            vm->cpu.ip = 0x02F8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x02FBu; break;
        case 0x02FBu:
            vm->cpu.ip = 0x02FBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x02FDu; break;
        case 0x02FDu:
            vm->cpu.ip = 0x02FDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x02FEu; break;
        case 0x02FEu:
            vm->cpu.ip = 0x02FEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02FFu; break;
        case 0x02FFu:
            vm->cpu.ip = 0x02FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u)));
            pc = 0x0302u; break;
        case 0x0302u:
            vm->cpu.ip = 0x0302u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0009u));
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0307u; break;
        case 0x0307u:
            vm->cpu.ip = 0x0307u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0308u; break;
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            st = pr_vm_call_far(vm, 0x0311u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0008u))); }
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x031Au; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x033Au : 0x031Cu; break;
        case 0x031Cu:
            vm->cpu.ip = 0x031Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0321u; break;
        case 0x0321u:
            vm->cpu.ip = 0x0321u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x032Au; break;
        case 0x032Au:
            vm->cpu.ip = 0x032Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0xFFFEu)));
            pc = 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x0332u; break;
        case 0x0332u:
            vm->cpu.ip = 0x0332u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0334u; break;
        case 0x0334u:
            vm->cpu.ip = 0x0334u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0335u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            pc = 0x0354u; break;
        case 0x033Au:
            vm->cpu.ip = 0x033Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x033Fu; break;
        case 0x033Fu:
            vm->cpu.ip = 0x033Fu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0341u; break;
        case 0x0341u:
            vm->cpu.ip = 0x0341u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0343u; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0346u; break;
        case 0x0346u:
            vm->cpu.ip = 0x0346u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0348u; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0xFFFEu)));
            pc = 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x0350u; break;
        case 0x0350u:
            vm->cpu.ip = 0x0350u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0354u; break;
        case 0x0354u:
            vm->cpu.ip = 0x0354u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pc = pr_cc_ne(&vm->cpu) ? 0x035Du : 0x035Au; break;
        case 0x035Au:
            vm->cpu.ip = 0x035Au;
            pc = 0x03DBu; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0392u : 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x0366u; break;
        case 0x0366u:
            vm->cpu.ip = 0x0366u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0368u; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            st = pr_vm_call_far(vm, 0x036Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0370u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0373u; break;
        case 0x0373u:
            vm->cpu.ip = 0x0373u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0379u; break;
        case 0x0379u:
            vm->cpu.ip = 0x0379u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x037Cu; break;
        case 0x037Cu:
            vm->cpu.ip = 0x037Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u)));
            pc = 0x0380u; break;
        case 0x0380u:
            vm->cpu.ip = 0x0380u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0381u; break;
        case 0x0381u:
            vm->cpu.ip = 0x0381u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0382u; break;
        case 0x0382u:
            vm->cpu.ip = 0x0382u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0387u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            st = pr_vm_call_far(vm, 0x038Cu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x038Cu:
            vm->cpu.ip = 0x038Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu), (uint8_t)(0x01u));
            pc = 0x0390u; break;
        case 0x0390u:
            vm->cpu.ip = 0x0390u;
            pc = 0x03DBu; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0395u; break;
        case 0x0395u:
            vm->cpu.ip = 0x0395u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x0398u; break;
        case 0x0398u:
            vm->cpu.ip = 0x0398u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint16_t)(vm->cpu.ax));
            pc = 0x039Bu; break;
        case 0x039Bu:
            vm->cpu.ip = 0x039Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u)));
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            pc = pr_cc_a(&vm->cpu) ? 0x03DBu : 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u), (uint16_t)(vm->cpu.ax));
            pc = 0x03A6u; break;
        case 0x03A6u:
            vm->cpu.ip = 0x03A6u;
            pc = 0x03ABu; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x03ABu; break;
        case 0x03ABu:
            vm->cpu.ip = 0x03ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x03AEu; break;
        case 0x03AEu:
            vm->cpu.ip = 0x03AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x03B1u; break;
        case 0x03B1u:
            vm->cpu.ip = 0x03B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u)));
            pc = 0x03B4u; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x03B6u; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x03B9u; break;
        case 0x03B9u:
            vm->cpu.ip = 0x03B9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x03BCu; break;
        case 0x03BCu:
            vm->cpu.ip = 0x03BCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x03BFu; break;
        case 0x03BFu:
            vm->cpu.ip = 0x03BFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu))));
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x03CBu; break;
        case 0x03CBu:
            vm->cpu.ip = 0x03CBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x03CEu; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x03D3u; break;
        case 0x03D3u:
            vm->cpu.ip = 0x03D3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u)));
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03A8u : 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x03E4u; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x03E7u; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03EAu; break;
        case 0x03EAu:
            vm->cpu.ip = 0x03EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x03EEu; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x03F2u; break;
        case 0x03F2u:
            vm->cpu.ip = 0x03F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x03F7u; break;
        case 0x03F7u:
            vm->cpu.ip = 0x03F7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x03FCu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0xFFFEu)));
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            st = pr_vm_call_far(vm, 0x0405u, 0x0464u, 0x02A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0408u; break;
        case 0x0408u:
            vm->cpu.ip = 0x0408u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x040Au; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x043Fu : 0x040Eu; break;
        case 0x040Eu:
            vm->cpu.ip = 0x040Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            pc = pr_cc_e(&vm->cpu) ? 0x043Fu : 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            vm->cpu.di = (uint16_t)(0x0C6Cu);
            pc = 0x0418u; break;
        case 0x0418u:
            vm->cpu.ip = 0x0418u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x041Au; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            vm->cpu.di = (uint16_t)(0x0C7Cu);
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0424u; break;
        case 0x0424u:
            vm->cpu.ip = 0x0424u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0425u; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0428u; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x042Au; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x042Cu; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0431u; break;
        case 0x0431u:
            vm->cpu.ip = 0x0431u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0xFFFEu)));
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            st = pr_vm_call_far(vm, 0x043Fu, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x043Fu:
            vm->cpu.ip = 0x043Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x0442u; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0446u; break;
        case 0x0446u:
            vm->cpu.ip = 0x0446u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD8u)));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0451u : 0x044Eu; break;
        case 0x044Eu:
            vm->cpu.ip = 0x044Eu;
            pc = 0x01F7u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu))));
            pc = 0x0454u; break;
        case 0x0454u:
            vm->cpu.ip = 0x0454u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x045Au; break;
        case 0x045Au:
            vm->cpu.ip = 0x045Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x045Eu; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0476u : 0x0460u; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pc = pr_cc_e(&vm->cpu) ? 0x0476u : 0x0466u; break;
        case 0x0466u:
            vm->cpu.ip = 0x0466u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u)));
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u)));
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            st = pr_vm_call_far(vm, 0x0476u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0476u:
            vm->cpu.ip = 0x0476u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x0479u; break;
        case 0x0479u:
            vm->cpu.ip = 0x0479u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x047Cu; break;
        case 0x047Cu:
            vm->cpu.ip = 0x047Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            st = pr_vm_call_far(vm, 0x0484u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0484u:
            vm->cpu.ip = 0x0484u;
            st = pr_vm_call_far(vm, 0x0489u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x048Bu; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b9_00a2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B9u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b9_00a2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
