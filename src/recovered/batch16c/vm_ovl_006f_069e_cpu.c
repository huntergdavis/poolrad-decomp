#include "poolrad/batch16c_vm.h"

/* OVL_006F_069E: canonical_seg=0x006F entry=0x069E reachable_end=0x0AC4 (1062 code B, 1102 bound B) */
pr_vm_status pr_vm_body_ovl_006f_069e(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x069Eu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x03D2u));
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06A8u; break;
        case 0x06A8u:
            vm->cpu.ip = 0x06A8u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06AAu; break;
        case 0x06AAu:
            vm->cpu.ip = 0x06AAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x06ADu; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06AEu; break;
        case 0x06AEu:
            vm->cpu.ip = 0x06AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06AFu; break;
        case 0x06AFu:
            vm->cpu.ip = 0x06AFu;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B3u; break;
        case 0x06B3u:
            vm->cpu.ip = 0x06B3u;
            st = pr_vm_call_far(vm, 0x06B8u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pc = pr_cc_e(&vm->cpu) ? 0x06C1u : 0x06BEu; break;
        case 0x06BEu:
            vm->cpu.ip = 0x06BEu;
            pc = 0x07ECu; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF3Bu));
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06C6u; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06C7u; break;
        case 0x06C7u:
            vm->cpu.ip = 0x06C7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06C8u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            st = pr_vm_call_near(vm, 0x06CBu, 0x0010u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06CBu:
            vm->cpu.ip = 0x06CBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Bu)));
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Du)));
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF37u), (uint16_t)(vm->cpu.ax));
            pc = 0x06D7u; break;
        case 0x06D7u:
            vm->cpu.ip = 0x06D7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF39u), (uint16_t)(vm->cpu.dx));
            pc = 0x06DBu; break;
        case 0x06DBu:
            vm->cpu.ip = 0x06DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF37u)));
            pc = 0x06DFu; break;
        case 0x06DFu:
            vm->cpu.ip = 0x06DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF39u))));
            pc = 0x06E3u; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pc = pr_cc_e(&vm->cpu) ? 0x0709u : 0x06E5u; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF37u)));
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x06EDu; break;
        case 0x06EDu:
            vm->cpu.ip = 0x06EDu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu))));
            pc = 0x06F1u; break;
        case 0x06F1u:
            vm->cpu.ip = 0x06F1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0709u : 0x06F3u; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF37u)));
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x06FBu; break;
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x06FFu; break;
        case 0x06FFu:
            vm->cpu.ip = 0x06FFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF37u), (uint16_t)(vm->cpu.ax));
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF39u), (uint16_t)(vm->cpu.dx));
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pc = 0x06E5u; break;
        case 0x0709u:
            vm->cpu.ip = 0x0709u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x070Cu; break;
        case 0x070Cu:
            vm->cpu.ip = 0x070Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            st = pr_vm_call_far(vm, 0x0712u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0712u:
            vm->cpu.ip = 0x0712u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF33u), (uint16_t)(vm->cpu.ax));
            pc = 0x0716u; break;
        case 0x0716u:
            vm->cpu.ip = 0x0716u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF35u), (uint16_t)(vm->cpu.dx));
            pc = 0x071Au; break;
        case 0x071Au:
            vm->cpu.ip = 0x071Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF33u)));
            pc = 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x071Fu; break;
        case 0x071Fu:
            vm->cpu.ip = 0x071Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0720u; break;
        case 0x0720u:
            vm->cpu.ip = 0x0720u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0727u; break;
        case 0x0727u:
            vm->cpu.ip = 0x0727u;
            st = pr_vm_call_far(vm, 0x072Cu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x072Cu:
            vm->cpu.ip = 0x072Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0730u; break;
        case 0x0730u:
            vm->cpu.ip = 0x0730u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0731u; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF33u)));
            pc = 0x0735u; break;
        case 0x0735u:
            vm->cpu.ip = 0x0735u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0736u; break;
        case 0x0736u:
            vm->cpu.ip = 0x0736u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x073Au; break;
        case 0x073Au:
            vm->cpu.ip = 0x073Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            st = pr_vm_call_far(vm, 0x0740u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF37u)));
            pc = 0x0744u; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF39u))));
            pc = 0x0748u; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            pc = pr_cc_e(&vm->cpu) ? 0x0760u : 0x074Au; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF33u)));
            pc = 0x074Eu; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF35u)));
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF37u)));
            pc = 0x0756u; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x075Au; break;
        case 0x075Au:
            vm->cpu.ip = 0x075Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            pc = 0x0770u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF33u)));
            pc = 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF35u)));
            pc = 0x0768u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Bu), (uint16_t)(vm->cpu.ax));
            pc = 0x076Cu; break;
        case 0x076Cu:
            vm->cpu.ip = 0x076Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Du), (uint16_t)(vm->cpu.dx));
            pc = 0x0770u; break;
        case 0x0770u:
            vm->cpu.ip = 0x0770u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Du)));
            pc = 0x0774u; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Bu)));
            pc = 0x0778u; break;
        case 0x0778u:
            vm->cpu.ip = 0x0778u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            st = pr_vm_call_near(vm, 0x077Cu, 0x01B8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF3Bu));
            pc = 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0781u; break;
        case 0x0781u:
            vm->cpu.ip = 0x0781u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            st = pr_vm_call_far(vm, 0x0787u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0787u:
            vm->cpu.ip = 0x0787u;
            vm->cpu.di = (uint16_t)(0x0674u);
            pc = 0x078Au; break;
        case 0x078Au:
            vm->cpu.ip = 0x078Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x078Bu; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF49u));
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0791u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            st = pr_vm_call_far(vm, 0x079Bu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x079Bu:
            vm->cpu.ip = 0x079Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC2Fu));
            pc = 0x079Fu; break;
        case 0x079Fu:
            vm->cpu.ip = 0x079Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07A1u; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x07A5u; break;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07A6u; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            st = pr_vm_call_far(vm, 0x07ABu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD2Fu));
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE2Fu));
            pc = 0x07B5u; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x07BAu; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x07BBu; break;
        case 0x07BBu:
            vm->cpu.ip = 0x07BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07BCu; break;
        case 0x07BCu:
            vm->cpu.ip = 0x07BCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF2Fu));
            pc = 0x07C0u; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07C1u; break;
        case 0x07C1u:
            vm->cpu.ip = 0x07C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07C2u; break;
        case 0x07C2u:
            vm->cpu.ip = 0x07C2u;
            vm->cpu.di = (uint16_t)(0x0679u);
            pc = 0x07C5u; break;
        case 0x07C5u:
            vm->cpu.ip = 0x07C5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07C6u; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07C7u; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            st = pr_vm_call_far(vm, 0x07CCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07CCu:
            vm->cpu.ip = 0x07CCu;
            st = pr_vm_call_far(vm, 0x07D1u, 0x0802u, 0x0356u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07D1u:
            vm->cpu.ip = 0x07D1u;
            st = pr_vm_call_far(vm, 0x07D6u, 0x0802u, 0x0425u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07D6u:
            vm->cpu.ip = 0x07D6u;
            st = pr_vm_call_far(vm, 0x07DBu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x07DFu; break;
        case 0x07DFu:
            vm->cpu.ip = 0x07DFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07E1u; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x07E4u; break;
        case 0x07E4u:
            vm->cpu.ip = 0x07E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            st = pr_vm_call_far(vm, 0x07EAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            pc = 0x082Du; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            st = pr_vm_call_near(vm, 0x07F0u, 0x02AEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07F0u:
            vm->cpu.ip = 0x07F0u;
            vm->cpu.di = (uint16_t)(0x067Bu);
            pc = 0x07F3u; break;
        case 0x07F3u:
            vm->cpu.ip = 0x07F3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07F4u; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF49u));
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07FBu; break;
        case 0x07FBu:
            vm->cpu.ip = 0x07FBu;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x07FEu; break;
        case 0x07FEu:
            vm->cpu.ip = 0x07FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            st = pr_vm_call_far(vm, 0x0804u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0804u:
            vm->cpu.ip = 0x0804u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x080Au; break;
        case 0x080Au:
            vm->cpu.ip = 0x080Au;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x080Du; break;
        case 0x080Du:
            vm->cpu.ip = 0x080Du;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            st = pr_vm_call_far(vm, 0x0814u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0817u; break;
        case 0x0817u:
            vm->cpu.ip = 0x0817u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0818u; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            st = pr_vm_call_far(vm, 0x081Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x081Eu:
            vm->cpu.ip = 0x081Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x0822u; break;
        case 0x0822u:
            vm->cpu.ip = 0x0822u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0827u; break;
        case 0x0827u:
            vm->cpu.ip = 0x0827u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            st = pr_vm_call_far(vm, 0x082Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x082Du:
            vm->cpu.ip = 0x082Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0831u; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0832u; break;
        case 0x0832u:
            vm->cpu.ip = 0x0832u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x083Du; break;
        case 0x083Du:
            vm->cpu.ip = 0x083Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x083Eu; break;
        case 0x083Eu:
            vm->cpu.ip = 0x083Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            st = pr_vm_call_far(vm, 0x0844u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF49u));
            pc = 0x0848u; break;
        case 0x0848u:
            vm->cpu.ip = 0x0848u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x084Au; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            st = pr_vm_call_far(vm, 0x084Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            st = pr_vm_call_far(vm, 0x0854u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0854u:
            vm->cpu.ip = 0x0854u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0858u; break;
        case 0x0858u:
            vm->cpu.ip = 0x0858u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0859u; break;
        case 0x0859u:
            vm->cpu.ip = 0x0859u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x085Au; break;
        case 0x085Au:
            vm->cpu.ip = 0x085Au;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x085Eu; break;
        case 0x085Eu:
            vm->cpu.ip = 0x085Eu;
            st = pr_vm_call_far(vm, 0x0863u, 0x0AF8u, 0x1419u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0863u:
            vm->cpu.ip = 0x0863u;
            st = pr_vm_call_far(vm, 0x0868u, 0x0AF8u, 0x04A2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0868u:
            vm->cpu.ip = 0x0868u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF31u), (uint16_t)(vm->cpu.ax));
            pc = 0x086Cu; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF31u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0871u; break;
        case 0x0871u:
            vm->cpu.ip = 0x0871u;
            pc = pr_cc_e(&vm->cpu) ? 0x08A9u : 0x0873u; break;
        case 0x0873u:
            vm->cpu.ip = 0x0873u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0875u; break;
        case 0x0875u:
            vm->cpu.ip = 0x0875u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0876u; break;
        case 0x0876u:
            vm->cpu.ip = 0x0876u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD31u));
            pc = 0x087Au; break;
        case 0x087Au:
            vm->cpu.ip = 0x087Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x087Cu; break;
        case 0x087Cu:
            vm->cpu.ip = 0x087Cu;
            vm->cpu.di = (uint16_t)(0x0680u);
            pc = 0x087Fu; break;
        case 0x087Fu:
            vm->cpu.ip = 0x087Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0880u; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0881u; break;
        case 0x0881u:
            vm->cpu.ip = 0x0881u;
            st = pr_vm_call_far(vm, 0x0886u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x088Cu; break;
        case 0x088Cu:
            vm->cpu.ip = 0x088Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x537Bu))));
            pc = 0x088Fu; break;
        case 0x088Fu:
            vm->cpu.ip = 0x088Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            st = pr_vm_call_far(vm, 0x0895u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0895u:
            vm->cpu.ip = 0x0895u;
            st = pr_vm_call_far(vm, 0x089Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            vm->cpu.di = (uint16_t)(0x0692u);
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x089Eu; break;
        case 0x089Eu:
            vm->cpu.ip = 0x089Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            st = pr_vm_call_far(vm, 0x08A4u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08A4u:
            vm->cpu.ip = 0x08A4u;
            st = pr_vm_call_far(vm, 0x08A9u, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08A9u:
            vm->cpu.ip = 0x08A9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF31u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            pc = pr_cc_e(&vm->cpu) ? 0x08B3u : 0x08B0u; break;
        case 0x08B0u:
            vm->cpu.ip = 0x08B0u;
            pc = 0x082Du; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08B8u; break;
        case 0x08B8u:
            vm->cpu.ip = 0x08B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08B9u; break;
        case 0x08B9u:
            vm->cpu.ip = 0x08B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x08BCu; break;
        case 0x08BCu:
            vm->cpu.ip = 0x08BCu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08BEu; break;
        case 0x08BEu:
            vm->cpu.ip = 0x08BEu;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x08C1u; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08C2u; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x08C4u; break;
        case 0x08C4u:
            vm->cpu.ip = 0x08C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08C5u; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08C6u; break;
        case 0x08C6u:
            vm->cpu.ip = 0x08C6u;
            st = pr_vm_call_far(vm, 0x08CBu, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08CBu:
            vm->cpu.ip = 0x08CBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x08CFu; break;
        case 0x08CFu:
            vm->cpu.ip = 0x08CFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08D1u; break;
        case 0x08D1u:
            vm->cpu.ip = 0x08D1u;
            st = pr_vm_call_far(vm, 0x08D6u, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08DCu; break;
        case 0x08DCu:
            vm->cpu.ip = 0x08DCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x08E0u; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            st = pr_vm_call_far(vm, 0x08E7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E7u:
            vm->cpu.ip = 0x08E7u;
            vm->cpu.di = (uint16_t)(0x0694u);
            pc = 0x08EAu; break;
        case 0x08EAu:
            vm->cpu.ip = 0x08EAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08EBu; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            st = pr_vm_call_far(vm, 0x08F1u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            st = pr_vm_call_far(vm, 0x08F6u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x08F8u; break;
        case 0x08F8u:
            vm->cpu.ip = 0x08F8u;
            pc = pr_cc_e(&vm->cpu) ? 0x092Bu : 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x08FEu; break;
        case 0x08FEu:
            vm->cpu.ip = 0x08FEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0900u; break;
        case 0x0900u:
            vm->cpu.ip = 0x0900u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD31u));
            pc = 0x0904u; break;
        case 0x0904u:
            vm->cpu.ip = 0x0904u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0905u; break;
        case 0x0905u:
            vm->cpu.ip = 0x0905u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x090Cu; break;
        case 0x090Cu:
            vm->cpu.ip = 0x090Cu;
            st = pr_vm_call_far(vm, 0x0911u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0911u:
            vm->cpu.ip = 0x0911u;
            vm->cpu.di = (uint16_t)(0x0694u);
            pc = 0x0914u; break;
        case 0x0914u:
            vm->cpu.ip = 0x0914u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0915u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            st = pr_vm_call_far(vm, 0x091Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            st = pr_vm_call_far(vm, 0x0920u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0920u:
            vm->cpu.ip = 0x0920u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0924u; break;
        case 0x0924u:
            vm->cpu.ip = 0x0924u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0925u; break;
        case 0x0925u:
            vm->cpu.ip = 0x0925u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0926u; break;
        case 0x0926u:
            vm->cpu.ip = 0x0926u;
            st = pr_vm_call_far(vm, 0x092Bu, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x092Eu; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu))));
            pc = 0x0938u; break;
        case 0x0938u:
            vm->cpu.ip = 0x0938u;
            pc = pr_cc_ne(&vm->cpu) ? 0x093Du : 0x093Au; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            pc = 0x09CBu; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x0947u; break;
        case 0x0947u:
            vm->cpu.ip = 0x0947u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0949u; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x094Fu; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            st = pr_vm_call_far(vm, 0x0954u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            vm->cpu.di = (uint16_t)(0x0694u);
            pc = 0x0957u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0958u; break;
        case 0x0958u:
            vm->cpu.ip = 0x0958u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            st = pr_vm_call_far(vm, 0x095Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            st = pr_vm_call_far(vm, 0x0963u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0967u; break;
        case 0x0967u:
            vm->cpu.ip = 0x0967u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0969u; break;
        case 0x0969u:
            vm->cpu.ip = 0x0969u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x096Cu; break;
        case 0x096Cu:
            vm->cpu.ip = 0x096Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            st = pr_vm_call_far(vm, 0x0972u, 0x0AF8u, 0x1419u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0975u; break;
        case 0x0975u:
            vm->cpu.ip = 0x0975u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x097Fu; break;
        case 0x097Fu:
            vm->cpu.ip = 0x097Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF43u), (uint16_t)(vm->cpu.ax));
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF45u), (uint16_t)(vm->cpu.dx));
            pc = 0x0987u; break;
        case 0x0987u:
            vm->cpu.ip = 0x0987u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF43u)));
            pc = 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF45u))));
            pc = 0x098Fu; break;
        case 0x098Fu:
            vm->cpu.ip = 0x098Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x09C0u : 0x0991u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0995u; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0996u; break;
        case 0x0996u:
            vm->cpu.ip = 0x0996u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0997u; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF43u)));
            pc = 0x099Bu; break;
        case 0x099Bu:
            vm->cpu.ip = 0x099Bu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x099Cu; break;
        case 0x099Cu:
            vm->cpu.ip = 0x099Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x09A0u; break;
        case 0x09A0u:
            vm->cpu.ip = 0x09A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A1u; break;
        case 0x09A1u:
            vm->cpu.ip = 0x09A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x09A3u; break;
        case 0x09A3u:
            vm->cpu.ip = 0x09A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A4u; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            st = pr_vm_call_far(vm, 0x09AAu, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF43u)));
            pc = 0x09AEu; break;
        case 0x09AEu:
            vm->cpu.ip = 0x09AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x09B2u; break;
        case 0x09B2u:
            vm->cpu.ip = 0x09B2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x09B6u; break;
        case 0x09B6u:
            vm->cpu.ip = 0x09B6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF43u), (uint16_t)(vm->cpu.ax));
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF45u), (uint16_t)(vm->cpu.dx));
            pc = 0x09BEu; break;
        case 0x09BEu:
            vm->cpu.ip = 0x09BEu;
            pc = 0x0987u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09C6u; break;
        case 0x09C6u:
            vm->cpu.ip = 0x09C6u;
            st = pr_vm_call_far(vm, 0x09CBu, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09CBu:
            vm->cpu.ip = 0x09CBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x09CFu; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D0u; break;
        case 0x09D0u:
            vm->cpu.ip = 0x09D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D1u; break;
        case 0x09D1u:
            vm->cpu.ip = 0x09D1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x09D5u; break;
        case 0x09D5u:
            vm->cpu.ip = 0x09D5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D6u; break;
        case 0x09D6u:
            vm->cpu.ip = 0x09D6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            st = pr_vm_call_far(vm, 0x09DCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09DCu:
            vm->cpu.ip = 0x09DCu;
            vm->cpu.di = (uint16_t)(0x0699u);
            pc = 0x09DFu; break;
        case 0x09DFu:
            vm->cpu.ip = 0x09DFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09E0u; break;
        case 0x09E0u:
            vm->cpu.ip = 0x09E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            st = pr_vm_call_far(vm, 0x09E6u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09E6u:
            vm->cpu.ip = 0x09E6u;
            st = pr_vm_call_far(vm, 0x09EBu, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09EBu:
            vm->cpu.ip = 0x09EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x09EDu; break;
        case 0x09EDu:
            vm->cpu.ip = 0x09EDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A20u : 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x09F3u; break;
        case 0x09F3u:
            vm->cpu.ip = 0x09F3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09F5u; break;
        case 0x09F5u:
            vm->cpu.ip = 0x09F5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD31u));
            pc = 0x09F9u; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09FAu; break;
        case 0x09FAu:
            vm->cpu.ip = 0x09FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x09FFu; break;
        case 0x09FFu:
            vm->cpu.ip = 0x09FFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A00u; break;
        case 0x0A00u:
            vm->cpu.ip = 0x0A00u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            st = pr_vm_call_far(vm, 0x0A06u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            vm->cpu.di = (uint16_t)(0x0699u);
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A0Au; break;
        case 0x0A0Au:
            vm->cpu.ip = 0x0A0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A0Bu; break;
        case 0x0A0Bu:
            vm->cpu.ip = 0x0A0Bu;
            st = pr_vm_call_far(vm, 0x0A10u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            st = pr_vm_call_far(vm, 0x0A15u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A15u:
            vm->cpu.ip = 0x0A15u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0A19u; break;
        case 0x0A19u:
            vm->cpu.ip = 0x0A19u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A1Au; break;
        case 0x0A1Au:
            vm->cpu.ip = 0x0A1Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A1Bu; break;
        case 0x0A1Bu:
            vm->cpu.ip = 0x0A1Bu;
            st = pr_vm_call_far(vm, 0x0A20u, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0A27u; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u))));
            pc = 0x0A2Cu; break;
        case 0x0A2Cu:
            vm->cpu.ip = 0x0A2Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A31u : 0x0A2Eu; break;
        case 0x0A2Eu:
            vm->cpu.ip = 0x0A2Eu;
            pc = 0x0ABEu; break;
        case 0x0A31u:
            vm->cpu.ip = 0x0A31u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0A35u; break;
        case 0x0A35u:
            vm->cpu.ip = 0x0A35u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A36u; break;
        case 0x0A36u:
            vm->cpu.ip = 0x0A36u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A37u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A3Cu; break;
        case 0x0A3Cu:
            vm->cpu.ip = 0x0A3Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A3Du; break;
        case 0x0A3Du:
            vm->cpu.ip = 0x0A3Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Eu));
            pc = 0x0A41u; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A42u; break;
        case 0x0A42u:
            vm->cpu.ip = 0x0A42u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A43u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            st = pr_vm_call_far(vm, 0x0A48u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A48u:
            vm->cpu.ip = 0x0A48u;
            vm->cpu.di = (uint16_t)(0x0699u);
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A4Cu; break;
        case 0x0A4Cu:
            vm->cpu.ip = 0x0A4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A4Du; break;
        case 0x0A4Du:
            vm->cpu.ip = 0x0A4Du;
            st = pr_vm_call_far(vm, 0x0A52u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A52u:
            vm->cpu.ip = 0x0A52u;
            st = pr_vm_call_far(vm, 0x0A57u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A57u:
            vm->cpu.ip = 0x0A57u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0A5Bu; break;
        case 0x0A5Bu:
            vm->cpu.ip = 0x0A5Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A5Cu; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0A60u; break;
        case 0x0A60u:
            vm->cpu.ip = 0x0A60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            st = pr_vm_call_far(vm, 0x0A66u, 0x0AF8u, 0x1419u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A66u:
            vm->cpu.ip = 0x0A66u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A69u; break;
        case 0x0A69u:
            vm->cpu.ip = 0x0A69u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0A6Du; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0A72u; break;
        case 0x0A72u:
            vm->cpu.ip = 0x0A72u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x0A76u; break;
        case 0x0A76u:
            vm->cpu.ip = 0x0A76u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF41u), (uint16_t)(vm->cpu.dx));
            pc = 0x0A7Au; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Fu)));
            pc = 0x0A7Eu; break;
        case 0x0A7Eu:
            vm->cpu.ip = 0x0A7Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF41u))));
            pc = 0x0A82u; break;
        case 0x0A82u:
            vm->cpu.ip = 0x0A82u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AB3u : 0x0A84u; break;
        case 0x0A84u:
            vm->cpu.ip = 0x0A84u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0A88u; break;
        case 0x0A88u:
            vm->cpu.ip = 0x0A88u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A89u; break;
        case 0x0A89u:
            vm->cpu.ip = 0x0A89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A8Au; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Fu)));
            pc = 0x0A8Eu; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0A8Fu; break;
        case 0x0A8Fu:
            vm->cpu.ip = 0x0A8Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A90u; break;
        case 0x0A90u:
            vm->cpu.ip = 0x0A90u;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x0A93u; break;
        case 0x0A93u:
            vm->cpu.ip = 0x0A93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0A96u; break;
        case 0x0A96u:
            vm->cpu.ip = 0x0A96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A97u; break;
        case 0x0A97u:
            vm->cpu.ip = 0x0A97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A98u; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            st = pr_vm_call_far(vm, 0x0A9Du, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Du:
            vm->cpu.ip = 0x0A9Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Fu)));
            pc = 0x0AA1u; break;
        case 0x0AA1u:
            vm->cpu.ip = 0x0AA1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x0AA5u; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x0AA9u; break;
        case 0x0AA9u:
            vm->cpu.ip = 0x0AA9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF3Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x0AADu; break;
        case 0x0AADu:
            vm->cpu.ip = 0x0AADu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF41u), (uint16_t)(vm->cpu.dx));
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            pc = 0x0A7Au; break;
        case 0x0AB3u:
            vm->cpu.ip = 0x0AB3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AB9u; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            st = pr_vm_call_far(vm, 0x0ABEu, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ABEu:
            vm->cpu.ip = 0x0ABEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0AC0u; break;
        case 0x0AC0u:
            vm->cpu.ip = 0x0AC0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0AC1u; break;
        case 0x0AC1u:
            vm->cpu.ip = 0x0AC1u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_069e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006f_069e(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
