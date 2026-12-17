#include "poolrad/batch16c_vm.h"

/* OVL_0075_02A4: canonical_seg=0x0075 entry=0x02A4 reachable_end=0x06B3 (1039 code B, 1039 bound B) */
pr_vm_status pr_vm_body_ovl_0075_02a4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02A4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02A5u; break;
        case 0x02A5u:
            vm->cpu.ip = 0x02A5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0100u));
            pc = 0x02ABu; break;
        case 0x02ABu:
            vm->cpu.ip = 0x02ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x02AEu; break;
        case 0x02AEu:
            vm->cpu.ip = 0x02AEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x02B2u; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x02B3u; break;
        case 0x02B3u:
            vm->cpu.ip = 0x02B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x02B6u; break;
        case 0x02B6u:
            vm->cpu.ip = 0x02B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B7u; break;
        case 0x02B7u:
            vm->cpu.ip = 0x02B7u;
            vm->cpu.di = (uint16_t)(0x4713u);
            pc = 0x02BAu; break;
        case 0x02BAu:
            vm->cpu.ip = 0x02BAu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02BBu; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02BCu; break;
        case 0x02BCu:
            vm->cpu.ip = 0x02BCu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x02BFu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C0u; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            st = pr_vm_call_far(vm, 0x02C5u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49F3u))));
            pc = 0x02C8u; break;
        case 0x02C8u:
            vm->cpu.ip = 0x02C8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4712u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x02CBu; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x07u));
            pc = 0x02D0u; break;
        case 0x02D0u:
            vm->cpu.ip = 0x02D0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x470Eu), (uint16_t)(vm->cpu.ax));
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4710u), (uint16_t)(vm->cpu.ax));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02DBu; break;
        case 0x02DBu:
            vm->cpu.ip = 0x02DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x02DDu; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x02E0u; break;
        case 0x02E0u:
            vm->cpu.ip = 0x02E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02E1u; break;
        case 0x02E1u:
            vm->cpu.ip = 0x02E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x02E3u; break;
        case 0x02E3u:
            vm->cpu.ip = 0x02E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            st = pr_vm_call_far(vm, 0x02E9u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x02EEu; break;
        case 0x02EEu:
            vm->cpu.ip = 0x02EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02EFu; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            vm->cpu.di = (uint16_t)(0x0114u);
            pc = 0x02FAu; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02FBu; break;
        case 0x02FBu:
            vm->cpu.ip = 0x02FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02FCu; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            st = pr_vm_call_far(vm, 0x0301u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0301u:
            vm->cpu.ip = 0x0301u;
            st = pr_vm_call_far(vm, 0x0306u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0308u; break;
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x030Eu; break;
        case 0x030Eu:
            vm->cpu.ip = 0x030Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x0312u; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            vm->cpu.di = (uint16_t)(0x0138u);
            pc = 0x0317u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0318u; break;
        case 0x0318u:
            vm->cpu.ip = 0x0318u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0319u; break;
        case 0x0319u:
            vm->cpu.ip = 0x0319u;
            st = pr_vm_call_far(vm, 0x031Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            st = pr_vm_call_far(vm, 0x0323u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0329u; break;
        case 0x0329u:
            vm->cpu.ip = 0x0329u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x032Cu; break;
        case 0x032Cu:
            vm->cpu.ip = 0x032Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x032Fu; break;
        case 0x032Fu:
            vm->cpu.ip = 0x032Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0330u; break;
        case 0x0330u:
            vm->cpu.ip = 0x0330u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            vm->cpu.di = (uint16_t)(0x015Du);
            pc = 0x0334u; break;
        case 0x0334u:
            vm->cpu.ip = 0x0334u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0335u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0336u; break;
        case 0x0336u:
            vm->cpu.ip = 0x0336u;
            st = pr_vm_call_far(vm, 0x033Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x033Bu:
            vm->cpu.ip = 0x033Bu;
            st = pr_vm_call_far(vm, 0x0340u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0340u:
            vm->cpu.ip = 0x0340u;
            st = pr_vm_call_far(vm, 0x0345u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0349u; break;
        case 0x0349u:
            vm->cpu.ip = 0x0349u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x034Bu; break;
        case 0x034Bu:
            vm->cpu.ip = 0x034Bu;
            vm->cpu.di = (uint16_t)(0x0175u);
            pc = 0x034Eu; break;
        case 0x034Eu:
            vm->cpu.ip = 0x034Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x034Fu; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0350u; break;
        case 0x0350u:
            vm->cpu.ip = 0x0350u;
            st = pr_vm_call_far(vm, 0x0355u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0355u:
            vm->cpu.ip = 0x0355u;
            vm->cpu.di = (uint16_t)(0x4713u);
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x035Au; break;
        case 0x035Au:
            vm->cpu.ip = 0x035Au;
            st = pr_vm_call_far(vm, 0x035Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x035Fu:
            vm->cpu.ip = 0x035Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0362u; break;
        case 0x0362u:
            vm->cpu.ip = 0x0362u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0364u; break;
        case 0x0364u:
            vm->cpu.ip = 0x0364u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0365u; break;
        case 0x0365u:
            vm->cpu.ip = 0x0365u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0368u; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            vm->cpu.di = (uint16_t)(0x470Eu);
            pc = 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            st = pr_vm_call_far(vm, 0x0372u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0374u; break;
        case 0x0374u:
            vm->cpu.ip = 0x0374u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0375u; break;
        case 0x0375u:
            vm->cpu.ip = 0x0375u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0377u; break;
        case 0x0377u:
            vm->cpu.ip = 0x0377u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x037Au; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x037Eu; break;
        case 0x037Eu:
            vm->cpu.ip = 0x037Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4710u)));
            pc = 0x0382u; break;
        case 0x0382u:
            vm->cpu.ip = 0x0382u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x470Eu)));
            pc = 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x038Au; break;
        case 0x038Au:
            vm->cpu.ip = 0x038Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            st = pr_vm_call_far(vm, 0x0393u, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0396u; break;
        case 0x0396u:
            vm->cpu.ip = 0x0396u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0397u; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x039Bu; break;
        case 0x039Bu:
            vm->cpu.ip = 0x039Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49E2u))));
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x03A5u; break;
        case 0x03A5u:
            vm->cpu.ip = 0x03A5u;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x03ACu; break;
        case 0x03ACu:
            vm->cpu.ip = 0x03ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x03AEu; break;
        case 0x03AEu:
            vm->cpu.ip = 0x03AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x03B2u; break;
        case 0x03B2u:
            vm->cpu.ip = 0x03B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x03B4u; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03B5u; break;
        case 0x03B5u:
            vm->cpu.ip = 0x03B5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03B6u; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            st = pr_vm_call_near(vm, 0x03B9u, 0x0006u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03B9u:
            vm->cpu.ip = 0x03B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03BFu; break;
        case 0x03BFu:
            vm->cpu.ip = 0x03BFu;
            vm->cpu.di = (uint16_t)(0x0175u);
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03C3u; break;
        case 0x03C3u:
            vm->cpu.ip = 0x03C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            st = pr_vm_call_far(vm, 0x03C9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03C9u:
            vm->cpu.ip = 0x03C9u;
            vm->cpu.di = (uint16_t)(0x4713u);
            pc = 0x03CCu; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03CEu; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            st = pr_vm_call_far(vm, 0x03D3u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03D3u:
            vm->cpu.ip = 0x03D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x03D5u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03D8u; break;
        case 0x03D8u:
            vm->cpu.ip = 0x03D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03DCu; break;
        case 0x03DCu:
            vm->cpu.ip = 0x03DCu;
            vm->cpu.di = (uint16_t)(0x470Eu);
            pc = 0x03DFu; break;
        case 0x03DFu:
            vm->cpu.ip = 0x03DFu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x03E0u; break;
        case 0x03E0u:
            vm->cpu.ip = 0x03E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            st = pr_vm_call_far(vm, 0x03E6u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03E9u; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03ECu; break;
        case 0x03ECu:
            vm->cpu.ip = 0x03ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03EEu; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03EFu; break;
        case 0x03EFu:
            vm->cpu.ip = 0x03EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F2u; break;
        case 0x03F2u:
            vm->cpu.ip = 0x03F2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4710u)));
            pc = 0x03F6u; break;
        case 0x03F6u:
            vm->cpu.ip = 0x03F6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x470Eu)));
            pc = 0x03FAu; break;
        case 0x03FAu:
            vm->cpu.ip = 0x03FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x03FEu; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x0402u; break;
        case 0x0402u:
            vm->cpu.ip = 0x0402u;
            st = pr_vm_call_far(vm, 0x0407u, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0407u:
            vm->cpu.ip = 0x0407u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x067Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0001u); }
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            pc = pr_cc_be(&vm->cpu) ? 0x0462u : 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0418u; break;
        case 0x0418u:
            vm->cpu.ip = 0x0418u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            vm->cpu.di = (uint16_t)(0x0175u);
            pc = 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            st = pr_vm_call_far(vm, 0x0423u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0423u:
            vm->cpu.ip = 0x0423u;
            vm->cpu.di = (uint16_t)(0x4713u);
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0427u; break;
        case 0x0427u:
            vm->cpu.ip = 0x0427u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0428u; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            st = pr_vm_call_far(vm, 0x042Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x042Du:
            vm->cpu.ip = 0x042Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0432u; break;
        case 0x0432u:
            vm->cpu.ip = 0x0432u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0435u; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            vm->cpu.di = (uint16_t)(0x470Eu);
            pc = 0x0439u; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x043Bu; break;
        case 0x043Bu:
            vm->cpu.ip = 0x043Bu;
            st = pr_vm_call_far(vm, 0x0440u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0442u; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            vm->cpu.ax = (uint16_t)(0x000Bu);
            pc = 0x0446u; break;
        case 0x0446u:
            vm->cpu.ip = 0x0446u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Au; break;
        case 0x044Au:
            vm->cpu.ip = 0x044Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4710u)));
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x470Eu)));
            pc = 0x0455u; break;
        case 0x0455u:
            vm->cpu.ip = 0x0455u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0459u; break;
        case 0x0459u:
            vm->cpu.ip = 0x0459u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            st = pr_vm_call_far(vm, 0x0462u, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0466u; break;
        case 0x0466u:
            vm->cpu.ip = 0x0466u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x067Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u); }
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x04BEu : 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0472u; break;
        case 0x0472u:
            vm->cpu.ip = 0x0472u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            vm->cpu.di = (uint16_t)(0x0175u);
            pc = 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0478u; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0479u; break;
        case 0x0479u:
            vm->cpu.ip = 0x0479u;
            st = pr_vm_call_far(vm, 0x047Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x047Eu:
            vm->cpu.ip = 0x047Eu;
            vm->cpu.di = (uint16_t)(0x4713u);
            pc = 0x0481u; break;
        case 0x0481u:
            vm->cpu.ip = 0x0481u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0482u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            st = pr_vm_call_far(vm, 0x0488u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x048Au; break;
        case 0x048Au:
            vm->cpu.ip = 0x048Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x048Bu; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x048Eu; break;
        case 0x048Eu:
            vm->cpu.ip = 0x048Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0490u; break;
        case 0x0490u:
            vm->cpu.ip = 0x0490u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0491u; break;
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            vm->cpu.di = (uint16_t)(0x470Eu);
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0495u; break;
        case 0x0495u:
            vm->cpu.ip = 0x0495u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0496u; break;
        case 0x0496u:
            vm->cpu.ip = 0x0496u;
            st = pr_vm_call_far(vm, 0x049Bu, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x049Bu:
            vm->cpu.ip = 0x049Bu;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A3u; break;
        case 0x04A3u:
            vm->cpu.ip = 0x04A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A6u; break;
        case 0x04A6u:
            vm->cpu.ip = 0x04A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A9u; break;
        case 0x04A9u:
            vm->cpu.ip = 0x04A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4710u)));
            pc = 0x04ADu; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x470Eu)));
            pc = 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            st = pr_vm_call_far(vm, 0x04BEu, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x067Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0003u); }
            pc = 0x04C8u; break;
        case 0x04C8u:
            vm->cpu.ip = 0x04C8u;
            pc = pr_cc_be(&vm->cpu) ? 0x0519u : 0x04CAu; break;
        case 0x04CAu:
            vm->cpu.ip = 0x04CAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x04CEu; break;
        case 0x04CEu:
            vm->cpu.ip = 0x04CEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D0u; break;
        case 0x04D0u:
            vm->cpu.ip = 0x04D0u;
            vm->cpu.di = (uint16_t)(0x0175u);
            pc = 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            st = pr_vm_call_far(vm, 0x04DAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            vm->cpu.di = (uint16_t)(0x4713u);
            pc = 0x04DDu; break;
        case 0x04DDu:
            vm->cpu.ip = 0x04DDu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04DEu; break;
        case 0x04DEu:
            vm->cpu.ip = 0x04DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            st = pr_vm_call_far(vm, 0x04E4u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04EAu; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04ECu; break;
        case 0x04ECu:
            vm->cpu.ip = 0x04ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04EDu; break;
        case 0x04EDu:
            vm->cpu.ip = 0x04EDu;
            vm->cpu.di = (uint16_t)(0x470Eu);
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04F1u; break;
        case 0x04F1u:
            vm->cpu.ip = 0x04F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            st = pr_vm_call_far(vm, 0x04F7u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04F7u:
            vm->cpu.ip = 0x04F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x04F9u; break;
        case 0x04F9u:
            vm->cpu.ip = 0x04F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x04FDu; break;
        case 0x04FDu:
            vm->cpu.ip = 0x04FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0501u; break;
        case 0x0501u:
            vm->cpu.ip = 0x0501u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4710u)));
            pc = 0x0508u; break;
        case 0x0508u:
            vm->cpu.ip = 0x0508u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x470Eu)));
            pc = 0x050Cu; break;
        case 0x050Cu:
            vm->cpu.ip = 0x050Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0510u; break;
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            st = pr_vm_call_far(vm, 0x0519u, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x051Bu; break;
        case 0x051Bu:
            vm->cpu.ip = 0x051Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x051Eu; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0521u; break;
        case 0x0521u:
            vm->cpu.ip = 0x0521u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0524u; break;
        case 0x0524u:
            vm->cpu.ip = 0x0524u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0525u; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            st = pr_vm_call_far(vm, 0x052Au, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x052Au:
            vm->cpu.ip = 0x052Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x052Cu; break;
        case 0x052Cu:
            vm->cpu.ip = 0x052Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x052Du; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x052Fu; break;
        case 0x052Fu:
            vm->cpu.ip = 0x052Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0532u; break;
        case 0x0532u:
            vm->cpu.ip = 0x0532u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x0536u; break;
        case 0x0536u:
            vm->cpu.ip = 0x0536u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0537u; break;
        case 0x0537u:
            vm->cpu.ip = 0x0537u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0538u; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            vm->cpu.di = (uint16_t)(0x017Bu);
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x053Cu; break;
        case 0x053Cu:
            vm->cpu.ip = 0x053Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x053Du; break;
        case 0x053Du:
            vm->cpu.ip = 0x053Du;
            st = pr_vm_call_far(vm, 0x0542u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0542u:
            vm->cpu.ip = 0x0542u;
            st = pr_vm_call_far(vm, 0x0547u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0547u:
            vm->cpu.ip = 0x0547u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0549u; break;
        case 0x0549u:
            vm->cpu.ip = 0x0549u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x054Au; break;
        case 0x054Au:
            vm->cpu.ip = 0x054Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x054Cu; break;
        case 0x054Cu:
            vm->cpu.ip = 0x054Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0550u; break;
        case 0x0550u:
            vm->cpu.ip = 0x0550u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0554u; break;
        case 0x0554u:
            vm->cpu.ip = 0x0554u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0555u; break;
        case 0x0555u:
            vm->cpu.ip = 0x0555u;
            vm->cpu.di = (uint16_t)(0x019Fu);
            pc = 0x0558u; break;
        case 0x0558u:
            vm->cpu.ip = 0x0558u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x055Au; break;
        case 0x055Au:
            vm->cpu.ip = 0x055Au;
            st = pr_vm_call_far(vm, 0x055Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            st = pr_vm_call_far(vm, 0x0564u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0566u; break;
        case 0x0566u:
            vm->cpu.ip = 0x0566u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x056Du; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD9u));
            pc = 0x0570u; break;
        case 0x0570u:
            vm->cpu.ip = 0x0570u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0572u; break;
        case 0x0572u:
            vm->cpu.ip = 0x0572u;
            vm->cpu.di = (uint16_t)(0x01C4u);
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0577u; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            st = pr_vm_call_far(vm, 0x057Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x057Cu:
            vm->cpu.ip = 0x057Cu;
            st = pr_vm_call_far(vm, 0x0581u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0583u; break;
        case 0x0583u:
            vm->cpu.ip = 0x0583u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0584u; break;
        case 0x0584u:
            vm->cpu.ip = 0x0584u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Au; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE0u));
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x058Eu; break;
        case 0x058Eu:
            vm->cpu.ip = 0x058Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            vm->cpu.di = (uint16_t)(0x01EBu);
            pc = 0x0592u; break;
        case 0x0592u:
            vm->cpu.ip = 0x0592u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0594u; break;
        case 0x0594u:
            vm->cpu.ip = 0x0594u;
            st = pr_vm_call_far(vm, 0x0599u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            st = pr_vm_call_far(vm, 0x059Eu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x059Eu:
            vm->cpu.ip = 0x059Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05A0u; break;
        case 0x05A0u:
            vm->cpu.ip = 0x05A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x05A6u; break;
        case 0x05A6u:
            vm->cpu.ip = 0x05A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x05AAu; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05ACu; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            vm->cpu.di = (uint16_t)(0x020Bu);
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05B0u; break;
        case 0x05B0u:
            vm->cpu.ip = 0x05B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05B1u; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            st = pr_vm_call_far(vm, 0x05B6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B6u:
            vm->cpu.ip = 0x05B6u;
            st = pr_vm_call_far(vm, 0x05BBu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05BEu; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x05C3u; break;
        case 0x05C3u:
            vm->cpu.ip = 0x05C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05C9u; break;
        case 0x05C9u:
            vm->cpu.ip = 0x05C9u;
            vm->cpu.di = (uint16_t)(0x0230u);
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05CEu; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            st = pr_vm_call_far(vm, 0x05D3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05D3u:
            vm->cpu.ip = 0x05D3u;
            st = pr_vm_call_far(vm, 0x05D8u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05D8u:
            vm->cpu.ip = 0x05D8u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x05DBu; break;
        case 0x05DBu:
            vm->cpu.ip = 0x05DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x05DFu; break;
        case 0x05DFu:
            vm->cpu.ip = 0x05DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E3u; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49E2u))));
            pc = 0x05E6u; break;
        case 0x05E6u:
            vm->cpu.ip = 0x05E6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05E8u; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05EAu; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x05EFu; break;
        case 0x05EFu:
            vm->cpu.ip = 0x05EFu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x05F9u; break;
        case 0x05F9u:
            vm->cpu.ip = 0x05F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            st = pr_vm_call_near(vm, 0x05FEu, 0x0006u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0601u; break;
        case 0x0601u:
            vm->cpu.ip = 0x0601u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0607u; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0609u; break;
        case 0x0609u:
            vm->cpu.ip = 0x0609u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            st = pr_vm_call_far(vm, 0x060Fu, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0611u; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0612u; break;
        case 0x0612u:
            vm->cpu.ip = 0x0612u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0614u; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0617u; break;
        case 0x0617u:
            vm->cpu.ip = 0x0617u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD9u));
            pc = 0x061Bu; break;
        case 0x061Bu:
            vm->cpu.ip = 0x061Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x061Du; break;
        case 0x061Du:
            vm->cpu.ip = 0x061Du;
            vm->cpu.di = (uint16_t)(0x0239u);
            pc = 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0621u; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            st = pr_vm_call_far(vm, 0x0627u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            st = pr_vm_call_far(vm, 0x062Cu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x062Cu:
            vm->cpu.ip = 0x062Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x062Eu; break;
        case 0x062Eu:
            vm->cpu.ip = 0x062Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x0631u; break;
        case 0x0631u:
            vm->cpu.ip = 0x0631u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0634u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0635u; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD8u));
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0639u; break;
        case 0x0639u:
            vm->cpu.ip = 0x0639u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            vm->cpu.di = (uint16_t)(0x0260u);
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            st = pr_vm_call_far(vm, 0x0644u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            st = pr_vm_call_far(vm, 0x0649u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x064Cu; break;
        case 0x064Cu:
            vm->cpu.ip = 0x064Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0651u; break;
        case 0x0651u:
            vm->cpu.ip = 0x0651u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0657u; break;
        case 0x0657u:
            vm->cpu.ip = 0x0657u;
            vm->cpu.di = (uint16_t)(0x0288u);
            pc = 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x065Bu; break;
        case 0x065Bu:
            vm->cpu.ip = 0x065Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x065Cu; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            st = pr_vm_call_far(vm, 0x0661u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            st = pr_vm_call_far(vm, 0x0666u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0666u:
            vm->cpu.ip = 0x0666u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0668u; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x066Eu; break;
        case 0x066Eu:
            vm->cpu.ip = 0x066Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0674u; break;
        case 0x0674u:
            vm->cpu.ip = 0x0674u;
            vm->cpu.di = (uint16_t)(0x029Bu);
            pc = 0x0677u; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0678u; break;
        case 0x0678u:
            vm->cpu.ip = 0x0678u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0679u; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            st = pr_vm_call_far(vm, 0x067Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x067Eu:
            vm->cpu.ip = 0x067Eu;
            st = pr_vm_call_far(vm, 0x0683u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0683u:
            vm->cpu.ip = 0x0683u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0687u; break;
        case 0x0687u:
            vm->cpu.ip = 0x0687u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x068Au; break;
        case 0x068Au:
            vm->cpu.ip = 0x068Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x068Du; break;
        case 0x068Du:
            vm->cpu.ip = 0x068Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0690u; break;
        case 0x0690u:
            vm->cpu.ip = 0x0690u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0692u; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            st = pr_vm_call_near(vm, 0x0695u, 0x0006u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0695u:
            vm->cpu.ip = 0x0695u;
            st = pr_vm_call_far(vm, 0x069Au, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x069Au:
            vm->cpu.ip = 0x069Au;
            st = pr_vm_call_far(vm, 0x069Fu, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            st = pr_vm_call_far(vm, 0x06A4u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4712u))));
            pc = 0x06A7u; break;
        case 0x06A7u:
            vm->cpu.ip = 0x06A7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x06AAu; break;
        case 0x06AAu:
            vm->cpu.ip = 0x06AAu;
            st = pr_vm_call_far(vm, 0x06AFu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06AFu:
            vm->cpu.ip = 0x06AFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0075_02a4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0075u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0075_02a4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
