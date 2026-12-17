#include "poolrad/batch15a_vm.h"

/* RES_03F1_0137: canonical_seg=0x03F1 entry=0x0137 reachable_end=0x02E8 (433 code B, 433 bound B) */
pr_vm_status pr_vm_body_res_03f1_0137(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0137u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0138u; break;
        case 0x0138u:
            vm->cpu.ip = 0x0138u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x013Au; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x013Du; break;
        case 0x013Du:
            vm->cpu.ip = 0x013Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x0140u; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0142u; break;
        case 0x0142u:
            vm->cpu.ip = 0x0142u;
            pc = pr_cc_e(&vm->cpu) ? 0x0147u : 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            pc = 0x01D7u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x014Au; break;
        case 0x014Au:
            vm->cpu.ip = 0x014Au;
            pr_vm_cbw(vm);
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
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0155u; break;
        case 0x0155u:
            vm->cpu.ip = 0x0155u;
            pr_vm_cbw(vm);
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0158u; break;
        case 0x0158u:
            vm->cpu.ip = 0x0158u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x015Au; break;
        case 0x015Au:
            vm->cpu.ip = 0x015Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x015Du; break;
        case 0x015Du:
            vm->cpu.ip = 0x015Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0163u; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            pr_vm_cbw(vm);
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0166u; break;
        case 0x0166u:
            vm->cpu.ip = 0x0166u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0169u; break;
        case 0x0169u:
            vm->cpu.ip = 0x0169u;
            pr_vm_cbw(vm);
            pc = 0x016Au; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x016Cu; break;
        case 0x016Cu:
            vm->cpu.ip = 0x016Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0172u; break;
        case 0x0172u:
            vm->cpu.ip = 0x0172u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0175u; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0178u; break;
        case 0x0178u:
            vm->cpu.ip = 0x0178u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x017Bu; break;
        case 0x017Bu:
            vm->cpu.ip = 0x017Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x01D4u : 0x0180u; break;
        case 0x0180u:
            vm->cpu.ip = 0x0180u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0183u; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            pc = 0x0188u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0188u; break;
        case 0x0188u:
            vm->cpu.ip = 0x0188u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_vm_cbw(vm);
            pc = 0x018Cu; break;
        case 0x018Cu:
            vm->cpu.ip = 0x018Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x0193u; break;
        case 0x0193u:
            vm->cpu.ip = 0x0193u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0196u; break;
        case 0x0196u:
            vm->cpu.ip = 0x0196u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0198u; break;
        case 0x0198u:
            vm->cpu.ip = 0x0198u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x019Au; break;
        case 0x019Au:
            vm->cpu.ip = 0x019Au;
            vm->cpu.ax = (uint16_t)(0xB800u);
            pc = 0x019Du; break;
        case 0x019Du:
            vm->cpu.ip = 0x019Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x01A2u; break;
        case 0x01A2u:
            vm->cpu.ip = 0x01A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            st = pr_vm_call_far(vm, 0x01AAu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01AAu:
            vm->cpu.ip = 0x01AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            pr_vm_cbw(vm);
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x01B0u; break;
        case 0x01B0u:
            vm->cpu.ip = 0x01B0u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x01B8u; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01BAu; break;
        case 0x01BAu:
            vm->cpu.ip = 0x01BAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x01BCu; break;
        case 0x01BCu:
            vm->cpu.ip = 0x01BCu;
            vm->cpu.ax = (uint16_t)(0xBA00u);
            pc = 0x01BFu; break;
        case 0x01BFu:
            vm->cpu.ip = 0x01BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01C1u; break;
        case 0x01C1u:
            vm->cpu.ip = 0x01C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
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
            st = pr_vm_call_far(vm, 0x01CCu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0185u : 0x01D4u; break;
        case 0x01D4u:
            vm->cpu.ip = 0x01D4u;
            pc = 0x02E2u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x01D9u; break;
        case 0x01D9u:
            vm->cpu.ip = 0x01D9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0214u : 0x01DBu; break;
        case 0x01DBu:
            vm->cpu.ip = 0x01DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E3u; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x01E6u; break;
        case 0x01E6u:
            vm->cpu.ip = 0x01E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E7u; break;
        case 0x01E7u:
            vm->cpu.ip = 0x01E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x01EAu; break;
        case 0x01EAu:
            vm->cpu.ip = 0x01EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01EBu; break;
        case 0x01EBu:
            vm->cpu.ip = 0x01EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01EEu; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01F0u; break;
        case 0x01F0u:
            vm->cpu.ip = 0x01F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            st = pr_vm_call_far(vm, 0x01F6u, 0x0709u, 0x00B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F6u:
            vm->cpu.ip = 0x01F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x01F9u; break;
        case 0x01F9u:
            vm->cpu.ip = 0x01F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FEu; break;
        case 0x01FEu:
            vm->cpu.ip = 0x01FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0202u; break;
        case 0x0202u:
            vm->cpu.ip = 0x0202u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0205u; break;
        case 0x0205u:
            vm->cpu.ip = 0x0205u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0208u; break;
        case 0x0208u:
            vm->cpu.ip = 0x0208u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x020Bu; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            st = pr_vm_call_far(vm, 0x0211u, 0x0709u, 0x00B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            pc = 0x02E2u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            pc = pr_cc_e(&vm->cpu) ? 0x021Bu : 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pc = 0x02E2u; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x021Eu; break;
        case 0x021Eu:
            vm->cpu.ip = 0x021Eu;
            pr_vm_cbw(vm);
            pc = 0x021Fu; break;
        case 0x021Fu:
            vm->cpu.ip = 0x021Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0221u; break;
        case 0x0221u:
            vm->cpu.ip = 0x0221u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0224u; break;
        case 0x0224u:
            vm->cpu.ip = 0x0224u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0227u; break;
        case 0x0227u:
            vm->cpu.ip = 0x0227u;
            pr_vm_cbw(vm);
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x022Au; break;
        case 0x022Au:
            vm->cpu.ip = 0x022Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x022Bu; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x022Eu; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0231u; break;
        case 0x0231u:
            vm->cpu.ip = 0x0231u;
            pr_vm_cbw(vm);
            pc = 0x0232u; break;
        case 0x0232u:
            vm->cpu.ip = 0x0232u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x023Cu; break;
        case 0x023Cu:
            vm->cpu.ip = 0x023Cu;
            pr_vm_cbw(vm);
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x023Fu; break;
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0242u; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            pr_vm_cbw(vm);
            pc = 0x0243u; break;
        case 0x0243u:
            vm->cpu.ip = 0x0243u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0246u; break;
        case 0x0246u:
            vm->cpu.ip = 0x0246u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0248u; break;
        case 0x0248u:
            vm->cpu.ip = 0x0248u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x024Du; break;
        case 0x024Du:
            vm->cpu.ip = 0x024Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0256u; break;
        case 0x0256u:
            vm->cpu.ip = 0x0256u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0259u; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            pc = pr_cc_be(&vm->cpu) ? 0x025Eu : 0x025Bu; break;
        case 0x025Bu:
            vm->cpu.ip = 0x025Bu;
            pc = 0x02E2u; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            pc = 0x0266u; break;
        case 0x0263u:
            vm->cpu.ip = 0x0263u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0266u; break;
        case 0x0266u:
            vm->cpu.ip = 0x0266u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x026Cu; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x026Fu; break;
        case 0x026Fu:
            vm->cpu.ip = 0x026Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            vm->cpu.ax = (uint16_t)(0xB800u);
            pc = 0x0276u; break;
        case 0x0276u:
            vm->cpu.ip = 0x0276u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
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
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0286u; break;
        case 0x0286u:
            vm->cpu.ip = 0x0286u;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x0289u; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x028Cu; break;
        case 0x028Cu:
            vm->cpu.ip = 0x028Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x028Eu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0290u; break;
        case 0x0290u:
            vm->cpu.ip = 0x0290u;
            vm->cpu.ax = (uint16_t)(0xBA00u);
            pc = 0x0293u; break;
        case 0x0293u:
            vm->cpu.ip = 0x0293u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0294u; break;
        case 0x0294u:
            vm->cpu.ip = 0x0294u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0295u; break;
        case 0x0295u:
            vm->cpu.ip = 0x0295u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0298u; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x029Au; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x029Bu; break;
        case 0x029Bu:
            vm->cpu.ip = 0x029Bu;
            st = pr_vm_call_far(vm, 0x02A0u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02A0u:
            vm->cpu.ip = 0x02A0u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x02A3u; break;
        case 0x02A3u:
            vm->cpu.ip = 0x02A3u;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x02A6u; break;
        case 0x02A6u:
            vm->cpu.ip = 0x02A6u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x02A9u; break;
        case 0x02A9u:
            vm->cpu.ip = 0x02A9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02ABu; break;
        case 0x02ABu:
            vm->cpu.ip = 0x02ABu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x02ADu; break;
        case 0x02ADu:
            vm->cpu.ip = 0x02ADu;
            vm->cpu.ax = (uint16_t)(0xBC00u);
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B1u; break;
        case 0x02B1u:
            vm->cpu.ip = 0x02B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02B2u; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02B7u; break;
        case 0x02B7u:
            vm->cpu.ip = 0x02B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B8u; break;
        case 0x02B8u:
            vm->cpu.ip = 0x02B8u;
            st = pr_vm_call_far(vm, 0x02BDu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x02C0u; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x02C3u; break;
        case 0x02C3u:
            vm->cpu.ip = 0x02C3u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x02C6u; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02C8u; break;
        case 0x02C8u:
            vm->cpu.ip = 0x02C8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x02CAu; break;
        case 0x02CAu:
            vm->cpu.ip = 0x02CAu;
            vm->cpu.ax = (uint16_t)(0xBE00u);
            pc = 0x02CDu; break;
        case 0x02CDu:
            vm->cpu.ip = 0x02CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02D4u; break;
        case 0x02D4u:
            vm->cpu.ip = 0x02D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            st = pr_vm_call_far(vm, 0x02DAu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x02DDu; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x02E0u; break;
        case 0x02E0u:
            vm->cpu.ip = 0x02E0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0263u : 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x02E5u; break;
        case 0x02E5u:
            vm->cpu.ip = 0x02E5u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_03f1_0137(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03F1u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_03f1_0137(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
