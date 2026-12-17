#include "poolrad/batch16b_vm.h"

/* OVL_005E_3389: canonical_seg=0x005E entry=0x3389 reachable_end=0x3538 (431 code B, 463 bound B) */
pr_vm_status pr_vm_body_ovl_005e_3389(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x3389u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x3389u:
            vm->cpu.ip = 0x3389u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x338Au; break;
        case 0x338Au:
            vm->cpu.ip = 0x338Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x338Cu; break;
        case 0x338Cu:
            vm->cpu.ip = 0x338Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x338Fu; break;
        case 0x338Fu:
            vm->cpu.ip = 0x338Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3393u; break;
        case 0x3393u:
            vm->cpu.ip = 0x3393u;
            pc = pr_cc_e(&vm->cpu) ? 0x33F3u : 0x3395u; break;
        case 0x3395u:
            vm->cpu.ip = 0x3395u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3398u; break;
        case 0x3398u:
            vm->cpu.ip = 0x3398u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x339Du; break;
        case 0x339Du:
            vm->cpu.ip = 0x339Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x339Fu; break;
        case 0x339Fu:
            vm->cpu.ip = 0x339Fu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x33A1u; break;
        case 0x33A1u:
            vm->cpu.ip = 0x33A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x33A3u; break;
        case 0x33A3u:
            vm->cpu.ip = 0x33A3u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x33A5u; break;
        case 0x33A5u:
            vm->cpu.ip = 0x33A5u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x33A8u; break;
        case 0x33A8u:
            vm->cpu.ip = 0x33A8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x33AAu; break;
        case 0x33AAu:
            vm->cpu.ip = 0x33AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x33AFu; break;
        case 0x33AFu:
            vm->cpu.ip = 0x33AFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x33B1u; break;
        case 0x33B1u:
            vm->cpu.ip = 0x33B1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x33B3u; break;
        case 0x33B3u:
            vm->cpu.ip = 0x33B3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x33B5u; break;
        case 0x33B5u:
            vm->cpu.ip = 0x33B5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x33B7u; break;
        case 0x33B7u:
            vm->cpu.ip = 0x33B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u))));
            pc = 0x33BBu; break;
        case 0x33BBu:
            vm->cpu.ip = 0x33BBu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x33BEu; break;
        case 0x33BEu:
            vm->cpu.ip = 0x33BEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF22u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x33C3u; break;
        case 0x33C3u:
            vm->cpu.ip = 0x33C3u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x33C6u; break;
        case 0x33C6u:
            vm->cpu.ip = 0x33C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x33CBu; break;
        case 0x33CBu:
            vm->cpu.ip = 0x33CBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x33CDu; break;
        case 0x33CDu:
            vm->cpu.ip = 0x33CDu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x33CFu; break;
        case 0x33CFu:
            vm->cpu.ip = 0x33CFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x33D1u; break;
        case 0x33D1u:
            vm->cpu.ip = 0x33D1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x33D3u; break;
        case 0x33D3u:
            vm->cpu.ip = 0x33D3u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x33D6u; break;
        case 0x33D6u:
            vm->cpu.ip = 0x33D6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x33D8u; break;
        case 0x33D8u:
            vm->cpu.ip = 0x33D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x33DDu; break;
        case 0x33DDu:
            vm->cpu.ip = 0x33DDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x33DFu; break;
        case 0x33DFu:
            vm->cpu.ip = 0x33DFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x33E1u; break;
        case 0x33E1u:
            vm->cpu.ip = 0x33E1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x33E3u; break;
        case 0x33E3u:
            vm->cpu.ip = 0x33E3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x33E5u; break;
        case 0x33E5u:
            vm->cpu.ip = 0x33E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F28u))));
            pc = 0x33E9u; break;
        case 0x33E9u:
            vm->cpu.ip = 0x33E9u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x33ECu; break;
        case 0x33ECu:
            vm->cpu.ip = 0x33ECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF21u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x33F1u; break;
        case 0x33F1u:
            vm->cpu.ip = 0x33F1u;
            pc = 0x340Au; break;
        case 0x33F3u:
            vm->cpu.ip = 0x33F3u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x33F6u; break;
        case 0x33F6u:
            vm->cpu.ip = 0x33F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF22u))));
            pc = 0x33FBu; break;
        case 0x33FBu:
            vm->cpu.ip = 0x33FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33FCu; break;
        case 0x33FCu:
            vm->cpu.ip = 0x33FCu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x33FFu; break;
        case 0x33FFu:
            vm->cpu.ip = 0x33FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF21u))));
            pc = 0x3404u; break;
        case 0x3404u:
            vm->cpu.ip = 0x3404u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3405u; break;
        case 0x3405u:
            vm->cpu.ip = 0x3405u;
            st = pr_vm_call_far(vm, 0x340Au, 0x03E0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x340Au:
            vm->cpu.ip = 0x340Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x340Du; break;
        case 0x340Du:
            vm->cpu.ip = 0x340Du;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3410u; break;
        case 0x3410u:
            vm->cpu.ip = 0x3410u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.di + 0xFF25u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x3415u; break;
        case 0x3415u:
            vm->cpu.ip = 0x3415u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3418u; break;
        case 0x3418u:
            vm->cpu.ip = 0x3418u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.di + 0xFF25u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x341Eu; break;
        case 0x341Eu:
            vm->cpu.ip = 0x341Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3430u : 0x3420u; break;
        case 0x3420u:
            vm->cpu.ip = 0x3420u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3423u; break;
        case 0x3423u:
            vm->cpu.ip = 0x3423u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF26u))));
            pc = 0x3428u; break;
        case 0x3428u:
            vm->cpu.ip = 0x3428u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x342Bu; break;
        case 0x342Bu:
            vm->cpu.ip = 0x342Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3430u; break;
        case 0x3430u:
            vm->cpu.ip = 0x3430u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3433u; break;
        case 0x3433u:
            vm->cpu.ip = 0x3433u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x3438u; break;
        case 0x3438u:
            vm->cpu.ip = 0x3438u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x343Bu; break;
        case 0x343Bu:
            vm->cpu.ip = 0x343Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF26u)));
            pc = 0x3440u; break;
        case 0x3440u:
            vm->cpu.ip = 0x3440u;
            pc = pr_cc_be(&vm->cpu) ? 0x344Bu : 0x3442u; break;
        case 0x3442u:
            vm->cpu.ip = 0x3442u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3445u; break;
        case 0x3445u:
            vm->cpu.ip = 0x3445u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u), (uint8_t)(0x01u));
            pc = 0x344Bu; break;
        case 0x344Bu:
            vm->cpu.ip = 0x344Bu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x344Eu; break;
        case 0x344Eu:
            vm->cpu.ip = 0x344Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x3453u; break;
        case 0x3453u:
            vm->cpu.ip = 0x3453u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3455u; break;
        case 0x3455u:
            vm->cpu.ip = 0x3455u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x3457u; break;
        case 0x3457u:
            vm->cpu.ip = 0x3457u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x3459u; break;
        case 0x3459u:
            vm->cpu.ip = 0x3459u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x345Bu; break;
        case 0x345Bu:
            vm->cpu.ip = 0x345Bu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x345Eu; break;
        case 0x345Eu:
            vm->cpu.ip = 0x345Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x3460u; break;
        case 0x3460u:
            vm->cpu.ip = 0x3460u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x3465u; break;
        case 0x3465u:
            vm->cpu.ip = 0x3465u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3467u; break;
        case 0x3467u:
            vm->cpu.ip = 0x3467u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x3469u; break;
        case 0x3469u:
            vm->cpu.ip = 0x3469u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x346Bu; break;
        case 0x346Bu:
            vm->cpu.ip = 0x346Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x346Du; break;
        case 0x346Du:
            vm->cpu.ip = 0x346Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x3471u; break;
        case 0x3471u:
            vm->cpu.ip = 0x3471u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x3475u; break;
        case 0x3475u:
            vm->cpu.ip = 0x3475u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x3478u; break;
        case 0x3478u:
            vm->cpu.ip = 0x3478u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x347Bu; break;
        case 0x347Bu:
            vm->cpu.ip = 0x347Bu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x347Eu; break;
        case 0x347Eu:
            vm->cpu.ip = 0x347Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x3483u; break;
        case 0x3483u:
            vm->cpu.ip = 0x3483u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3485u; break;
        case 0x3485u:
            vm->cpu.ip = 0x3485u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x3487u; break;
        case 0x3487u:
            vm->cpu.ip = 0x3487u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x3489u; break;
        case 0x3489u:
            vm->cpu.ip = 0x3489u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x348Bu; break;
        case 0x348Bu:
            vm->cpu.ip = 0x348Bu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x348Eu; break;
        case 0x348Eu:
            vm->cpu.ip = 0x348Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x3490u; break;
        case 0x3490u:
            vm->cpu.ip = 0x3490u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x3495u; break;
        case 0x3495u:
            vm->cpu.ip = 0x3495u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3497u; break;
        case 0x3497u:
            vm->cpu.ip = 0x3497u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x3499u; break;
        case 0x3499u:
            vm->cpu.ip = 0x3499u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x349Bu; break;
        case 0x349Bu:
            vm->cpu.ip = 0x349Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x349Du; break;
        case 0x349Du:
            vm->cpu.ip = 0x349Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u))));
            pc = 0x34A1u; break;
        case 0x34A1u:
            vm->cpu.ip = 0x34A1u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34A4u; break;
        case 0x34A4u:
            vm->cpu.ip = 0x34A4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF20u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x34A9u; break;
        case 0x34A9u:
            vm->cpu.ip = 0x34A9u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34ACu; break;
        case 0x34ACu:
            vm->cpu.ip = 0x34ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x34B1u; break;
        case 0x34B1u:
            vm->cpu.ip = 0x34B1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x34B3u; break;
        case 0x34B3u:
            vm->cpu.ip = 0x34B3u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x34B5u; break;
        case 0x34B5u:
            vm->cpu.ip = 0x34B5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x34B7u; break;
        case 0x34B7u:
            vm->cpu.ip = 0x34B7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x34B9u; break;
        case 0x34B9u:
            vm->cpu.ip = 0x34B9u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34BCu; break;
        case 0x34BCu:
            vm->cpu.ip = 0x34BCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x34BEu; break;
        case 0x34BEu:
            vm->cpu.ip = 0x34BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF25u))));
            pc = 0x34C3u; break;
        case 0x34C3u:
            vm->cpu.ip = 0x34C3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x34C5u; break;
        case 0x34C5u:
            vm->cpu.ip = 0x34C5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x34C7u; break;
        case 0x34C7u:
            vm->cpu.ip = 0x34C7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x34C9u; break;
        case 0x34C9u:
            vm->cpu.ip = 0x34C9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x34CBu; break;
        case 0x34CBu:
            vm->cpu.ip = 0x34CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F28u))));
            pc = 0x34CFu; break;
        case 0x34CFu:
            vm->cpu.ip = 0x34CFu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34D2u; break;
        case 0x34D2u:
            vm->cpu.ip = 0x34D2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF1Fu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x34D7u; break;
        case 0x34D7u:
            vm->cpu.ip = 0x34D7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x34DBu; break;
        case 0x34DBu:
            vm->cpu.ip = 0x34DBu;
            pc = pr_cc_e(&vm->cpu) ? 0x352Cu : 0x34DDu; break;
        case 0x34DDu:
            vm->cpu.ip = 0x34DDu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34E0u; break;
        case 0x34E0u:
            vm->cpu.ip = 0x34E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF22u))));
            pc = 0x34E5u; break;
        case 0x34E5u:
            vm->cpu.ip = 0x34E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x34E6u; break;
        case 0x34E6u:
            vm->cpu.ip = 0x34E6u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34E9u; break;
        case 0x34E9u:
            vm->cpu.ip = 0x34E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF21u))));
            pc = 0x34EEu; break;
        case 0x34EEu:
            vm->cpu.ip = 0x34EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x34EFu; break;
        case 0x34EFu:
            vm->cpu.ip = 0x34EFu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34F2u; break;
        case 0x34F2u:
            vm->cpu.ip = 0x34F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF20u))));
            pc = 0x34F7u; break;
        case 0x34F7u:
            vm->cpu.ip = 0x34F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x34F8u; break;
        case 0x34F8u:
            vm->cpu.ip = 0x34F8u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x34FBu; break;
        case 0x34FBu:
            vm->cpu.ip = 0x34FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF1Fu))));
            pc = 0x3500u; break;
        case 0x3500u:
            vm->cpu.ip = 0x3500u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3501u; break;
        case 0x3501u:
            vm->cpu.ip = 0x3501u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3503u; break;
        case 0x3503u:
            vm->cpu.ip = 0x3503u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3504u; break;
        case 0x3504u:
            vm->cpu.ip = 0x3504u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3506u; break;
        case 0x3506u:
            vm->cpu.ip = 0x3506u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3507u; break;
        case 0x3507u:
            vm->cpu.ip = 0x3507u;
            st = pr_vm_call_far(vm, 0x350Cu, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x350Cu:
            vm->cpu.ip = 0x350Cu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x350Fu; break;
        case 0x350Fu:
            vm->cpu.ip = 0x350Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF20u))));
            pc = 0x3514u; break;
        case 0x3514u:
            vm->cpu.ip = 0x3514u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3517u; break;
        case 0x3517u:
            vm->cpu.ip = 0x3517u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF22u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x351Cu; break;
        case 0x351Cu:
            vm->cpu.ip = 0x351Cu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x351Fu; break;
        case 0x351Fu:
            vm->cpu.ip = 0x351Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF1Fu))));
            pc = 0x3524u; break;
        case 0x3524u:
            vm->cpu.ip = 0x3524u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3527u; break;
        case 0x3527u:
            vm->cpu.ip = 0x3527u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0xFF21u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x352Cu; break;
        case 0x352Cu:
            vm->cpu.ip = 0x352Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x352Fu; break;
        case 0x352Fu:
            vm->cpu.ip = 0x352Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x3532u; break;
        case 0x3532u:
            vm->cpu.ip = 0x3532u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3534u; break;
        case 0x3534u:
            vm->cpu.ip = 0x3534u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3535u; break;
        case 0x3535u:
            vm->cpu.ip = 0x3535u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_3389(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_3389(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
