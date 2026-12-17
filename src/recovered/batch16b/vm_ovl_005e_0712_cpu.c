#include "poolrad/batch16b_vm.h"

/* OVL_005E_0712: canonical_seg=0x005E entry=0x0712 reachable_end=0x08B2 (416 code B, 416 bound B) */
pr_vm_status pr_vm_body_ovl_005e_0712(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0712u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0712u:
            vm->cpu.ip = 0x0712u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0713u; break;
        case 0x0713u:
            vm->cpu.ip = 0x0713u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x0718u; break;
        case 0x0718u:
            vm->cpu.ip = 0x0718u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x071Bu; break;
        case 0x071Bu:
            vm->cpu.ip = 0x071Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_shr8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x071Du; break;
        case 0x071Du:
            vm->cpu.ip = 0x071Du;
            pc = pr_cc_ae(&vm->cpu) ? 0x0725u : 0x071Fu; break;
        case 0x071Fu:
            vm->cpu.ip = 0x071Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x03u));
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            pc = 0x0729u; break;
        case 0x0725u:
            vm->cpu.ip = 0x0725u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x02u));
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x072Cu; break;
        case 0x072Cu:
            vm->cpu.ip = 0x072Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x0738u; break;
        case 0x0738u:
            vm->cpu.ip = 0x0738u;
            pc = pr_cc_be(&vm->cpu) ? 0x074Au : 0x073Au; break;
        case 0x073Au:
            vm->cpu.ip = 0x073Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x073Du; break;
        case 0x073Du:
            vm->cpu.ip = 0x073Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            pc = 0x08ACu; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x074Du; break;
        case 0x074Du:
            vm->cpu.ip = 0x074Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0755u; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0006u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x0759u; break;
        case 0x0759u:
            vm->cpu.ip = 0x0759u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x075Cu; break;
        case 0x075Cu:
            vm->cpu.ip = 0x075Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x075Fu; break;
        case 0x075Fu:
            vm->cpu.ip = 0x075Fu;
            st = pr_vm_call_far(vm, 0x0764u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0767u; break;
        case 0x0767u:
            vm->cpu.ip = 0x0767u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x076Cu; break;
        case 0x076Cu:
            vm->cpu.ip = 0x076Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x076Eu; break;
        case 0x076Eu:
            vm->cpu.ip = 0x076Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0770u; break;
        case 0x0770u:
            vm->cpu.ip = 0x0770u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u))));
            pc = 0x0776u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0784u; break;
        case 0x0784u:
            vm->cpu.ip = 0x0784u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F28u))));
            pc = 0x0788u; break;
        case 0x0788u:
            vm->cpu.ip = 0x0788u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x078Bu; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x078Eu; break;
        case 0x078Eu:
            vm->cpu.ip = 0x078Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            pr_vm_cbw(vm);
            pc = 0x0797u; break;
        case 0x0797u:
            vm->cpu.ip = 0x0797u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x079Cu; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            pr_vm_cbw(vm);
            pc = 0x079Du; break;
        case 0x079Du:
            vm->cpu.ip = 0x079Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x079Fu; break;
        case 0x079Fu:
            vm->cpu.ip = 0x079Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07A2u; break;
        case 0x07A2u:
            vm->cpu.ip = 0x07A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x07A5u; break;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x07A9u; break;
        case 0x07A9u:
            vm->cpu.ip = 0x07A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x07ADu; break;
        case 0x07ADu:
            vm->cpu.ip = 0x07ADu;
            pr_vm_cbw(vm);
            pc = 0x07AEu; break;
        case 0x07AEu:
            vm->cpu.ip = 0x07AEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x07B3u; break;
        case 0x07B3u:
            vm->cpu.ip = 0x07B3u;
            pr_vm_cbw(vm);
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07B9u; break;
        case 0x07B9u:
            vm->cpu.ip = 0x07B9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x07BDu; break;
        case 0x07BDu:
            vm->cpu.ip = 0x07BDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07C0u; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x07C6u; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            pc = pr_cc_e(&vm->cpu) ? 0x080Cu : 0x07C8u; break;
        case 0x07C8u:
            vm->cpu.ip = 0x07C8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x03u));
            pc = 0x07CCu; break;
        case 0x07CCu:
            vm->cpu.ip = 0x07CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x07D0u; break;
        case 0x07D0u:
            vm->cpu.ip = 0x07D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x07D4u; break;
        case 0x07D4u:
            vm->cpu.ip = 0x07D4u;
            pr_vm_cbw(vm);
            pc = 0x07D5u; break;
        case 0x07D5u:
            vm->cpu.ip = 0x07D5u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pr_vm_cbw(vm);
            pc = 0x07DBu; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07DDu; break;
        case 0x07DDu:
            vm->cpu.ip = 0x07DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x07E6u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            pr_vm_cbw(vm);
            pc = 0x07E7u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07E9u; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x07ECu; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            pr_vm_cbw(vm);
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07EFu; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07F0u; break;
        case 0x07F0u:
            vm->cpu.ip = 0x07F0u;
            st = pr_vm_call_far(vm, 0x07F5u, 0x03E0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x07F7u; break;
        case 0x07F7u:
            vm->cpu.ip = 0x07F7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x080Cu : 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x07FCu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07FDu; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0800u; break;
        case 0x0800u:
            vm->cpu.ip = 0x0800u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0801u; break;
        case 0x0801u:
            vm->cpu.ip = 0x0801u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0804u; break;
        case 0x0804u:
            vm->cpu.ip = 0x0804u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            st = pr_vm_call_far(vm, 0x080Cu, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0811u; break;
        case 0x0811u:
            vm->cpu.ip = 0x0811u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0812u; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0815u; break;
        case 0x0815u:
            vm->cpu.ip = 0x0815u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0816u; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            st = pr_vm_call_far(vm, 0x081Bu, 0x03E0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x081Bu:
            vm->cpu.ip = 0x081Bu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x081Eu; break;
        case 0x081Eu:
            vm->cpu.ip = 0x081Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0821u; break;
        case 0x0821u:
            vm->cpu.ip = 0x0821u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0825u; break;
        case 0x0825u:
            vm->cpu.ip = 0x0825u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0827u; break;
        case 0x0827u:
            vm->cpu.ip = 0x0827u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0829u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x082Du; break;
        case 0x082Du:
            vm->cpu.ip = 0x082Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0835u; break;
        case 0x0835u:
            vm->cpu.ip = 0x0835u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x083Bu; break;
        case 0x083Bu:
            vm->cpu.ip = 0x083Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F28u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            st = pr_vm_call_far(vm, 0x0844u, 0x03E0u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0848u; break;
        case 0x0848u:
            vm->cpu.ip = 0x0848u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x084Bu; break;
        case 0x084Bu:
            vm->cpu.ip = 0x084Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x084Cu; break;
        case 0x084Cu:
            vm->cpu.ip = 0x084Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x084Fu; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0853u; break;
        case 0x0853u:
            vm->cpu.ip = 0x0853u;
            st = pr_vm_call_far(vm, 0x0858u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0858u:
            vm->cpu.ip = 0x0858u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0860u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Fu), (uint8_t)(0x00u));
            pc = 0x0865u; break;
        case 0x0865u:
            vm->cpu.ip = 0x0865u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0868u; break;
        case 0x0868u:
            vm->cpu.ip = 0x0868u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x086Du; break;
        case 0x086Du:
            vm->cpu.ip = 0x086Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0012u), (uint8_t)(0x00u));
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2628u)));
            pc = 0x0876u; break;
        case 0x0876u:
            vm->cpu.ip = 0x0876u;
            st = pr_vm_call_far(vm, 0x087Bu, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x087Eu; break;
        case 0x087Eu:
            vm->cpu.ip = 0x087Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0881u; break;
        case 0x0881u:
            vm->cpu.ip = 0x0881u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            st = pr_vm_call_near(vm, 0x0885u, 0x0627u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0885u:
            vm->cpu.ip = 0x0885u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x089Fu : 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0893u; break;
        case 0x0893u:
            vm->cpu.ip = 0x0893u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0896u; break;
        case 0x0896u:
            vm->cpu.ip = 0x0896u;
            st = pr_vm_call_far(vm, 0x089Bu, 0x00BAu, 0x0B73u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x089Bu:
            vm->cpu.ip = 0x089Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            pc = pr_cc_e(&vm->cpu) ? 0x08ACu : 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x08ACu; break;
        case 0x08ACu:
            vm->cpu.ip = 0x08ACu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_0712(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_0712(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
