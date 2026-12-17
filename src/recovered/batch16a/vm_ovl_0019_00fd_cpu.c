#include "poolrad/batch16a_vm.h"

/* OVL_0019_00FD: canonical_seg=0x0019 entry=0x00FD reachable_end=0x0359 (604 code B, 604 bound B) */
pr_vm_status pr_vm_body_ovl_0019_00fd(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x00FDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0142u));
            pc = 0x0104u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x01u));
            pc = 0x0108u; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            st = pr_vm_call_far(vm, 0x0116u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0116u:
            vm->cpu.ip = 0x0116u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0119u; break;
        case 0x0119u:
            vm->cpu.ip = 0x0119u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x011Bu; break;
        case 0x011Bu:
            vm->cpu.ip = 0x011Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x011Eu; break;
        case 0x011Eu:
            vm->cpu.ip = 0x011Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0121u; break;
        case 0x0121u:
            vm->cpu.ip = 0x0121u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0122u; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0124u; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0125u; break;
        case 0x0125u:
            vm->cpu.ip = 0x0125u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0127u; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x012Au; break;
        case 0x012Au:
            vm->cpu.ip = 0x012Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x012Fu; break;
        case 0x012Fu:
            vm->cpu.ip = 0x012Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0130u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x0133u; break;
        case 0x0133u:
            vm->cpu.ip = 0x0133u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0134u; break;
        case 0x0134u:
            vm->cpu.ip = 0x0134u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            st = pr_vm_call_far(vm, 0x013Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            st = pr_vm_call_far(vm, 0x013Fu, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x013Fu:
            vm->cpu.ip = 0x013Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0141u; break;
        case 0x0141u:
            vm->cpu.ip = 0x0141u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0142u; break;
        case 0x0142u:
            vm->cpu.ip = 0x0142u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0144u; break;
        case 0x0144u:
            vm->cpu.ip = 0x0144u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0145u; break;
        case 0x0145u:
            vm->cpu.ip = 0x0145u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0147u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0148u; break;
        case 0x0148u:
            vm->cpu.ip = 0x0148u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAFu));
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x014Cu; break;
        case 0x014Cu:
            vm->cpu.ip = 0x014Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x014Du; break;
        case 0x014Du:
            vm->cpu.ip = 0x014Du;
            vm->cpu.di = (uint16_t)(0x0001u);
            pc = 0x0150u; break;
        case 0x0150u:
            vm->cpu.ip = 0x0150u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            st = pr_vm_call_far(vm, 0x0157u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0157u:
            vm->cpu.ip = 0x0157u;
            st = pr_vm_call_far(vm, 0x015Cu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x015Cu:
            vm->cpu.ip = 0x015Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x015Eu; break;
        case 0x015Eu:
            vm->cpu.ip = 0x015Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x015Fu; break;
        case 0x015Fu:
            vm->cpu.ip = 0x015Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0161u; break;
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0162u; break;
        case 0x0162u:
            vm->cpu.ip = 0x0162u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0165u; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC6u));
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0169u; break;
        case 0x0169u:
            vm->cpu.ip = 0x0169u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x016Au; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            vm->cpu.di = (uint16_t)(0x0027u);
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            st = pr_vm_call_far(vm, 0x0174u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0174u:
            vm->cpu.ip = 0x0174u;
            st = pr_vm_call_far(vm, 0x0179u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0179u:
            vm->cpu.ip = 0x0179u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x017Bu; break;
        case 0x017Bu:
            vm->cpu.ip = 0x017Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x017Cu; break;
        case 0x017Cu:
            vm->cpu.ip = 0x017Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x017Fu; break;
        case 0x017Fu:
            vm->cpu.ip = 0x017Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0182u; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB1u));
            pc = 0x0185u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0186u; break;
        case 0x0186u:
            vm->cpu.ip = 0x0186u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0187u; break;
        case 0x0187u:
            vm->cpu.ip = 0x0187u;
            vm->cpu.di = (uint16_t)(0x0036u);
            pc = 0x018Au; break;
        case 0x018Au:
            vm->cpu.ip = 0x018Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x018Cu; break;
        case 0x018Cu:
            vm->cpu.ip = 0x018Cu;
            st = pr_vm_call_far(vm, 0x0191u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0191u:
            vm->cpu.ip = 0x0191u;
            st = pr_vm_call_far(vm, 0x0196u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0196u:
            vm->cpu.ip = 0x0196u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0198u; break;
        case 0x0198u:
            vm->cpu.ip = 0x0198u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x019Bu; break;
        case 0x019Bu:
            vm->cpu.ip = 0x019Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Cu; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01A1u; break;
        case 0x01A1u:
            vm->cpu.ip = 0x01A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A2u; break;
        case 0x01A2u:
            vm->cpu.ip = 0x01A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01A7u; break;
        case 0x01A7u:
            vm->cpu.ip = 0x01A7u;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x01AAu; break;
        case 0x01AAu:
            vm->cpu.ip = 0x01AAu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0040u));
            pc = 0x01B7u; break;
        case 0x01B7u:
            vm->cpu.ip = 0x01B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B8u; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01BAu; break;
        case 0x01BAu:
            vm->cpu.ip = 0x01BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            st = pr_vm_call_far(vm, 0x01C0u, 0x0709u, 0x01DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x01C2u; break;
        case 0x01C2u:
            vm->cpu.ip = 0x01C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C3u; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x01C5u; break;
        case 0x01C5u:
            vm->cpu.ip = 0x01C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C6u; break;
        case 0x01C6u:
            vm->cpu.ip = 0x01C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x01C8u; break;
        case 0x01C8u:
            vm->cpu.ip = 0x01C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C9u; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01CBu; break;
        case 0x01CBu:
            vm->cpu.ip = 0x01CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01D1u; break;
        case 0x01D1u:
            vm->cpu.ip = 0x01D1u;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x01D4u; break;
        case 0x01D4u:
            vm->cpu.ip = 0x01D4u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x01D6u; break;
        case 0x01D6u:
            vm->cpu.ip = 0x01D6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01D8u; break;
        case 0x01D8u:
            vm->cpu.ip = 0x01D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x000Au))));
            pc = 0x01DCu; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0040u));
            pc = 0x01E1u; break;
        case 0x01E1u:
            vm->cpu.ip = 0x01E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x01E4u; break;
        case 0x01E4u:
            vm->cpu.ip = 0x01E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            st = pr_vm_call_far(vm, 0x01EAu, 0x0709u, 0x01DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01EAu:
            vm->cpu.ip = 0x01EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01ECu; break;
        case 0x01ECu:
            vm->cpu.ip = 0x01ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x01EFu; break;
        case 0x01EFu:
            vm->cpu.ip = 0x01EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F0u; break;
        case 0x01F0u:
            vm->cpu.ip = 0x01F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x01F2u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F3u; break;
        case 0x01F3u:
            vm->cpu.ip = 0x01F3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB3u));
            pc = 0x01F6u; break;
        case 0x01F6u:
            vm->cpu.ip = 0x01F6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01F7u; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01F8u; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            vm->cpu.di = (uint16_t)(0x005Au);
            pc = 0x01FBu; break;
        case 0x01FBu:
            vm->cpu.ip = 0x01FBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            st = pr_vm_call_far(vm, 0x0202u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0202u:
            vm->cpu.ip = 0x0202u;
            st = pr_vm_call_far(vm, 0x0207u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0213u; break;
        case 0x0213u:
            vm->cpu.ip = 0x0213u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x021Du; break;
        case 0x021Du:
            vm->cpu.ip = 0x021Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x021Fu; break;
        case 0x021Fu:
            vm->cpu.ip = 0x021Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x000Bu))));
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0040u));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x022Bu; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x022Cu; break;
        case 0x022Cu:
            vm->cpu.ip = 0x022Cu;
            st = pr_vm_call_far(vm, 0x0231u, 0x0709u, 0x01DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0231u:
            vm->cpu.ip = 0x0231u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0242u; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            pc = pr_cc_e(&vm->cpu) ? 0x026Eu : 0x0244u; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x0246u; break;
        case 0x0246u:
            vm->cpu.ip = 0x0246u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0247u; break;
        case 0x0247u:
            vm->cpu.ip = 0x0247u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x024Du; break;
        case 0x024Du:
            vm->cpu.ip = 0x024Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0255u; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x0258u; break;
        case 0x0258u:
            vm->cpu.ip = 0x0258u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x000Cu))));
            pc = 0x0260u; break;
        case 0x0260u:
            vm->cpu.ip = 0x0260u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0040u));
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0266u; break;
        case 0x0266u:
            vm->cpu.ip = 0x0266u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            st = pr_vm_call_far(vm, 0x026Eu, 0x0709u, 0x01DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x026Eu:
            vm->cpu.ip = 0x026Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0270u; break;
        case 0x0270u:
            vm->cpu.ip = 0x0270u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0274u; break;
        case 0x0274u:
            vm->cpu.ip = 0x0274u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0276u; break;
        case 0x0276u:
            vm->cpu.ip = 0x0276u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x027Au; break;
        case 0x027Au:
            vm->cpu.ip = 0x027Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x027Cu; break;
        case 0x027Cu:
            vm->cpu.ip = 0x027Cu;
            vm->cpu.di = (uint16_t)(0x007Cu);
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0280u; break;
        case 0x0280u:
            vm->cpu.ip = 0x0280u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0281u; break;
        case 0x0281u:
            vm->cpu.ip = 0x0281u;
            st = pr_vm_call_far(vm, 0x0286u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0286u:
            vm->cpu.ip = 0x0286u;
            st = pr_vm_call_far(vm, 0x028Bu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x028Bu:
            vm->cpu.ip = 0x028Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x028Du; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x028Eu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0290u; break;
        case 0x0290u:
            vm->cpu.ip = 0x0290u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x0293u; break;
        case 0x0293u:
            vm->cpu.ip = 0x0293u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0294u; break;
        case 0x0294u:
            vm->cpu.ip = 0x0294u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x0298u; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0299u; break;
        case 0x0299u:
            vm->cpu.ip = 0x0299u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x029Au; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            vm->cpu.di = (uint16_t)(0x00A3u);
            pc = 0x029Du; break;
        case 0x029Du:
            vm->cpu.ip = 0x029Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x029Fu; break;
        case 0x029Fu:
            vm->cpu.ip = 0x029Fu;
            st = pr_vm_call_far(vm, 0x02A4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02A9u; break;
        case 0x02A9u:
            vm->cpu.ip = 0x02A9u;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x02AEu; break;
        case 0x02AEu:
            vm->cpu.ip = 0x02AEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x000Du));
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02B6u; break;
        case 0x02B6u:
            vm->cpu.ip = 0x02B6u;
            st = pr_vm_call_far(vm, 0x02BBu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            st = pr_vm_call_far(vm, 0x02C0u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C3u; break;
        case 0x02C3u:
            vm->cpu.ip = 0x02C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x02C5u; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C6u; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x02C8u; break;
        case 0x02C8u:
            vm->cpu.ip = 0x02C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C9u; break;
        case 0x02C9u:
            vm->cpu.ip = 0x02C9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB0u));
            pc = 0x02CCu; break;
        case 0x02CCu:
            vm->cpu.ip = 0x02CCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02CDu; break;
        case 0x02CDu:
            vm->cpu.ip = 0x02CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            vm->cpu.di = (uint16_t)(0x00A9u);
            pc = 0x02D1u; break;
        case 0x02D1u:
            vm->cpu.ip = 0x02D1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02D3u; break;
        case 0x02D3u:
            vm->cpu.ip = 0x02D3u;
            st = pr_vm_call_far(vm, 0x02D8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            st = pr_vm_call_far(vm, 0x02DDu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            st = pr_vm_call_far(vm, 0x02E2u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBFu));
            pc = 0x02E6u; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02E7u; break;
        case 0x02E7u:
            vm->cpu.ip = 0x02E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02E8u; break;
        case 0x02E8u:
            vm->cpu.ip = 0x02E8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBFu));
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02EDu; break;
        case 0x02EDu:
            vm->cpu.ip = 0x02EDu;
            vm->cpu.di = (uint16_t)(0x00CEu);
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            st = pr_vm_call_far(vm, 0x02F7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x02F9u; break;
        case 0x02F9u:
            vm->cpu.ip = 0x02F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02FAu; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x02FCu; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02FDu; break;
        case 0x02FDu:
            vm->cpu.ip = 0x02FDu;
            st = pr_vm_call_far(vm, 0x0302u, 0x0709u, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0302u:
            vm->cpu.ip = 0x0302u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0305u; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0307u; break;
        case 0x0307u:
            vm->cpu.ip = 0x0307u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x030Au; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            st = pr_vm_call_far(vm, 0x0310u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0310u:
            vm->cpu.ip = 0x0310u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0318u; break;
        case 0x0318u:
            vm->cpu.ip = 0x0318u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x031Au; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            vm->cpu.dx = (uint16_t)(0x0015u);
            pc = 0x031Du; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0321u; break;
        case 0x0321u:
            vm->cpu.ip = 0x0321u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0002u));
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0327u; break;
        case 0x0327u:
            vm->cpu.ip = 0x0327u;
            st = pr_vm_call_far(vm, 0x032Cu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x032Cu:
            vm->cpu.ip = 0x032Cu;
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            pc = 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            pc = 0x0355u; break;
        case 0x0355u:
            vm->cpu.ip = 0x0355u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0357u; break;
        case 0x0357u:
            vm->cpu.ip = 0x0357u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0019_00fd(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0019u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0019_00fd(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
