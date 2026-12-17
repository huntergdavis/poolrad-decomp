#include "poolrad/batch16c_vm.h"

/* OVL_0075_06B3: canonical_seg=0x0075 entry=0x06B3 reachable_end=0x08F6 (579 code B, 579 bound B) */
pr_vm_status pr_vm_body_ovl_0075_06b3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x06B3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x06B3u:
            vm->cpu.ip = 0x06B3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x06B4u; break;
        case 0x06B4u:
            vm->cpu.ip = 0x06B4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x06B9u; break;
        case 0x06B9u:
            vm->cpu.ip = 0x06B9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06C2u : 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            pc = 0x07ECu; break;
        case 0x06C2u:
            vm->cpu.ip = 0x06C2u;
            vm->cpu.ax = (uint16_t)(0x0011u);
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C6u; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            vm->cpu.ax = (uint16_t)(0x000Fu);
            pc = 0x06C9u; break;
        case 0x06C9u:
            vm->cpu.ip = 0x06C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            st = pr_vm_call_far(vm, 0x06CFu, 0x03CDu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            st = pr_vm_call_far(vm, 0x06D4u, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pc = 0x06DDu; break;
        case 0x06DAu:
            vm->cpu.ip = 0x06DAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x06E1u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            pc = 0x06E6u; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06EBu; break;
        case 0x06EBu:
            vm->cpu.ip = 0x06EBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x06EDu; break;
        case 0x06EDu:
            vm->cpu.ip = 0x06EDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x0900u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pc = pr_cc_be(&vm->cpu) ? 0x0720u : 0x06F4u; break;
        case 0x06F4u:
            vm->cpu.ip = 0x06F4u;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x06F8u; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06F9u; break;
        case 0x06F9u:
            vm->cpu.ip = 0x06F9u;
            vm->cpu.di = (uint16_t)(0x092Du);
            pc = 0x06FCu; break;
        case 0x06FCu:
            vm->cpu.ip = 0x06FCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0701u; break;
        case 0x0701u:
            vm->cpu.ip = 0x0701u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0900u))));
            pc = 0x0709u; break;
        case 0x0709u:
            vm->cpu.ip = 0x0709u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0710u; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0711u; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E58u)));
            pc = 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E56u)));
            pc = 0x0719u; break;
        case 0x0719u:
            vm->cpu.ip = 0x0719u;
            st = pr_vm_call_far(vm, 0x071Eu, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            pc = 0x0748u; break;
        case 0x0720u:
            vm->cpu.ip = 0x0720u;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0725u; break;
        case 0x0725u:
            vm->cpu.ip = 0x0725u;
            vm->cpu.di = (uint16_t)(0x092Du);
            pc = 0x0728u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x072Au; break;
        case 0x072Au:
            vm->cpu.ip = 0x072Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0731u; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0900u))));
            pc = 0x0735u; break;
        case 0x0735u:
            vm->cpu.ip = 0x0735u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0738u; break;
        case 0x0738u:
            vm->cpu.ip = 0x0738u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x073Au; break;
        case 0x073Au:
            vm->cpu.ip = 0x073Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E54u)));
            pc = 0x073Fu; break;
        case 0x073Fu:
            vm->cpu.ip = 0x073Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E52u)));
            pc = 0x0743u; break;
        case 0x0743u:
            vm->cpu.ip = 0x0743u;
            st = pr_vm_call_far(vm, 0x0748u, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Au); }
            pc = 0x074Cu; break;
        case 0x074Cu:
            vm->cpu.ip = 0x074Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06E3u : 0x074Eu; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            pc = 0x0757u; break;
        case 0x0754u:
            vm->cpu.ip = 0x0754u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0757u; break;
        case 0x0757u:
            vm->cpu.ip = 0x0757u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x075Au; break;
        case 0x075Au:
            vm->cpu.ip = 0x075Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x075Cu; break;
        case 0x075Cu:
            vm->cpu.ip = 0x075Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x090Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0763u; break;
        case 0x0763u:
            vm->cpu.ip = 0x0763u;
            pc = pr_cc_be(&vm->cpu) ? 0x0791u : 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x0768u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0769u; break;
        case 0x0769u:
            vm->cpu.ip = 0x0769u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            vm->cpu.di = (uint16_t)(0x093Du);
            pc = 0x076Du; break;
        case 0x076Du:
            vm->cpu.ip = 0x076Du;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x076Eu; break;
        case 0x076Eu:
            vm->cpu.ip = 0x076Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0774u; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0776u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x090Bu))));
            pc = 0x077Au; break;
        case 0x077Au:
            vm->cpu.ip = 0x077Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x077Fu; break;
        case 0x077Fu:
            vm->cpu.ip = 0x077Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0781u; break;
        case 0x0781u:
            vm->cpu.ip = 0x0781u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E58u)));
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E56u)));
            pc = 0x078Au; break;
        case 0x078Au:
            vm->cpu.ip = 0x078Au;
            st = pr_vm_call_far(vm, 0x078Fu, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x078Fu:
            vm->cpu.ip = 0x078Fu;
            pc = 0x07B9u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x0794u; break;
        case 0x0794u:
            vm->cpu.ip = 0x0794u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            vm->cpu.di = (uint16_t)(0x093Du);
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x079Au; break;
        case 0x079Au:
            vm->cpu.ip = 0x079Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x079Bu; break;
        case 0x079Bu:
            vm->cpu.ip = 0x079Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x079Eu; break;
        case 0x079Eu:
            vm->cpu.ip = 0x079Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x07A2u; break;
        case 0x07A2u:
            vm->cpu.ip = 0x07A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x090Bu))));
            pc = 0x07A6u; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07A8u; break;
        case 0x07A8u:
            vm->cpu.ip = 0x07A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07A9u; break;
        case 0x07A9u:
            vm->cpu.ip = 0x07A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07ABu; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07ACu; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E54u)));
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E52u)));
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            st = pr_vm_call_far(vm, 0x07B9u, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07B9u:
            vm->cpu.ip = 0x07B9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x07BDu; break;
        case 0x07BDu:
            vm->cpu.ip = 0x07BDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0754u : 0x07BFu; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x07C2u; break;
        case 0x07C2u:
            vm->cpu.ip = 0x07C2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07C4u; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x07C6u; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x07C8u; break;
        case 0x07C8u:
            vm->cpu.ip = 0x07C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x094Du)));
            pc = 0x07CCu; break;
        case 0x07CCu:
            vm->cpu.ip = 0x07CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x07CFu; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07D1u; break;
        case 0x07D1u:
            vm->cpu.ip = 0x07D1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x07D5u; break;
        case 0x07D5u:
            vm->cpu.ip = 0x07D5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x095Fu)));
            pc = 0x07D9u; break;
        case 0x07D9u:
            vm->cpu.ip = 0x07D9u;
            st = pr_vm_call_far(vm, 0x07DEu, 0x03CDu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            st = pr_vm_call_far(vm, 0x07E3u, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x07E7u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            pc = pr_cc_e(&vm->cpu) ? 0x07ECu : 0x07E9u; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            pc = 0x06DAu; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x07F0u; break;
        case 0x07F0u:
            vm->cpu.ip = 0x07F0u;
            pc = 0x07F5u; break;
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x07F8u; break;
        case 0x07F8u:
            vm->cpu.ip = 0x07F8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x07FCu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x0900u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0801u; break;
        case 0x0801u:
            vm->cpu.ip = 0x0801u;
            pc = pr_cc_be(&vm->cpu) ? 0x082Fu : 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            vm->cpu.di = (uint16_t)(0x092Du);
            pc = 0x080Bu; break;
        case 0x080Bu:
            vm->cpu.ip = 0x080Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x080Du; break;
        case 0x080Du:
            vm->cpu.ip = 0x080Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0810u; break;
        case 0x0810u:
            vm->cpu.ip = 0x0810u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0812u; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0814u; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0900u))));
            pc = 0x0818u; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x081Du; break;
        case 0x081Du:
            vm->cpu.ip = 0x081Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E58u)));
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E56u)));
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            st = pr_vm_call_far(vm, 0x082Du, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x082Du:
            vm->cpu.ip = 0x082Du;
            pc = 0x0857u; break;
        case 0x082Fu:
            vm->cpu.ip = 0x082Fu;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x0832u; break;
        case 0x0832u:
            vm->cpu.ip = 0x0832u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0834u; break;
        case 0x0834u:
            vm->cpu.ip = 0x0834u;
            vm->cpu.di = (uint16_t)(0x092Du);
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x083Cu; break;
        case 0x083Cu:
            vm->cpu.ip = 0x083Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x083Eu; break;
        case 0x083Eu:
            vm->cpu.ip = 0x083Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0840u; break;
        case 0x0840u:
            vm->cpu.ip = 0x0840u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0900u))));
            pc = 0x0844u; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x084Au; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E54u)));
            pc = 0x084Eu; break;
        case 0x084Eu:
            vm->cpu.ip = 0x084Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E52u)));
            pc = 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            st = pr_vm_call_far(vm, 0x0857u, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0857u:
            vm->cpu.ip = 0x0857u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Au); }
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x07F2u : 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0861u; break;
        case 0x0861u:
            vm->cpu.ip = 0x0861u;
            pc = 0x0866u; break;
        case 0x0863u:
            vm->cpu.ip = 0x0863u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0866u; break;
        case 0x0866u:
            vm->cpu.ip = 0x0866u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0869u; break;
        case 0x0869u:
            vm->cpu.ip = 0x0869u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x086Bu; break;
        case 0x086Bu:
            vm->cpu.ip = 0x086Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x086Du; break;
        case 0x086Du:
            vm->cpu.ip = 0x086Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x090Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pc = pr_cc_be(&vm->cpu) ? 0x08A0u : 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x0877u; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0878u; break;
        case 0x0878u:
            vm->cpu.ip = 0x0878u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0879u; break;
        case 0x0879u:
            vm->cpu.ip = 0x0879u;
            vm->cpu.di = (uint16_t)(0x093Du);
            pc = 0x087Cu; break;
        case 0x087Cu:
            vm->cpu.ip = 0x087Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x087Du; break;
        case 0x087Du:
            vm->cpu.ip = 0x087Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x087Eu; break;
        case 0x087Eu:
            vm->cpu.ip = 0x087Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0881u; break;
        case 0x0881u:
            vm->cpu.ip = 0x0881u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0883u; break;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0885u; break;
        case 0x0885u:
            vm->cpu.ip = 0x0885u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x090Bu))));
            pc = 0x0889u; break;
        case 0x0889u:
            vm->cpu.ip = 0x0889u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x088Du; break;
        case 0x088Du:
            vm->cpu.ip = 0x088Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0891u; break;
        case 0x0891u:
            vm->cpu.ip = 0x0891u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E58u)));
            pc = 0x0895u; break;
        case 0x0895u:
            vm->cpu.ip = 0x0895u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E56u)));
            pc = 0x0899u; break;
        case 0x0899u:
            vm->cpu.ip = 0x0899u;
            st = pr_vm_call_far(vm, 0x089Eu, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x089Eu:
            vm->cpu.ip = 0x089Eu;
            pc = 0x08C8u; break;
        case 0x08A0u:
            vm->cpu.ip = 0x08A0u;
            vm->cpu.di = (uint16_t)(0x091Du);
            pc = 0x08A3u; break;
        case 0x08A3u:
            vm->cpu.ip = 0x08A3u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x08A4u; break;
        case 0x08A4u:
            vm->cpu.ip = 0x08A4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08A5u; break;
        case 0x08A5u:
            vm->cpu.ip = 0x08A5u;
            vm->cpu.di = (uint16_t)(0x093Du);
            pc = 0x08A8u; break;
        case 0x08A8u:
            vm->cpu.ip = 0x08A8u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x08A9u; break;
        case 0x08A9u:
            vm->cpu.ip = 0x08A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08AAu; break;
        case 0x08AAu:
            vm->cpu.ip = 0x08AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x08ADu; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x08B1u; break;
        case 0x08B1u:
            vm->cpu.ip = 0x08B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x090Bu))));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B8u; break;
        case 0x08B8u:
            vm->cpu.ip = 0x08B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08BAu; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E54u)));
            pc = 0x08BFu; break;
        case 0x08BFu:
            vm->cpu.ip = 0x08BFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E52u)));
            pc = 0x08C3u; break;
        case 0x08C3u:
            vm->cpu.ip = 0x08C3u;
            st = pr_vm_call_far(vm, 0x08C8u, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x08CCu; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0863u : 0x08CEu; break;
        case 0x08CEu:
            vm->cpu.ip = 0x08CEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x08D2u; break;
        case 0x08D2u:
            vm->cpu.ip = 0x08D2u;
            pc = pr_cc_e(&vm->cpu) ? 0x08F0u : 0x08D4u; break;
        case 0x08D4u:
            vm->cpu.ip = 0x08D4u;
            vm->cpu.ax = (uint16_t)(0x0017u);
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D8u; break;
        case 0x08D8u:
            vm->cpu.ip = 0x08D8u;
            vm->cpu.ax = (uint16_t)(0x0019u);
            pc = 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DCu; break;
        case 0x08DCu:
            vm->cpu.ip = 0x08DCu;
            st = pr_vm_call_far(vm, 0x08E1u, 0x03CDu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            st = pr_vm_call_far(vm, 0x08E6u, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E6u:
            vm->cpu.ip = 0x08E6u;
            st = pr_vm_call_far(vm, 0x08EBu, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            st = pr_vm_call_far(vm, 0x08F0u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x08F2u; break;
        case 0x08F2u:
            vm->cpu.ip = 0x08F2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x08F3u; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0075_06b3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0075_06b3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
