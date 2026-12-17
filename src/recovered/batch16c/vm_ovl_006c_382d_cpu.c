#include "poolrad/batch16c_vm.h"

/* OVL_006C_382D: canonical_seg=0x006C entry=0x382D reachable_end=0x3F31 (1796 code B, 1796 bound B) */
pr_vm_status pr_vm_body_ovl_006c_382d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x382Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x382Du:
            vm->cpu.ip = 0x382Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x382Eu; break;
        case 0x382Eu:
            vm->cpu.ip = 0x382Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x3830u; break;
        case 0x3830u:
            vm->cpu.ip = 0x3830u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0120u));
            pc = 0x3834u; break;
        case 0x3834u:
            vm->cpu.ip = 0x3834u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3836u; break;
        case 0x3836u:
            vm->cpu.ip = 0x3836u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3837u; break;
        case 0x3837u:
            vm->cpu.ip = 0x3837u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3839u; break;
        case 0x3839u:
            vm->cpu.ip = 0x3839u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x383Au; break;
        case 0x383Au:
            vm->cpu.ip = 0x383Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x383Cu; break;
        case 0x383Cu:
            vm->cpu.ip = 0x383Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x383Du; break;
        case 0x383Du:
            vm->cpu.ip = 0x383Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x383Fu; break;
        case 0x383Fu:
            vm->cpu.ip = 0x383Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3840u; break;
        case 0x3840u:
            vm->cpu.ip = 0x3840u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3842u; break;
        case 0x3842u:
            vm->cpu.ip = 0x3842u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3843u; break;
        case 0x3843u:
            vm->cpu.ip = 0x3843u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3845u; break;
        case 0x3845u:
            vm->cpu.ip = 0x3845u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3846u; break;
        case 0x3846u:
            vm->cpu.ip = 0x3846u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x3849u; break;
        case 0x3849u:
            vm->cpu.ip = 0x3849u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x384Au; break;
        case 0x384Au:
            vm->cpu.ip = 0x384Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x384Bu; break;
        case 0x384Bu:
            vm->cpu.ip = 0x384Bu;
            vm->cpu.di = (uint16_t)(0x37C8u);
            pc = 0x384Eu; break;
        case 0x384Eu:
            vm->cpu.ip = 0x384Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x384Fu; break;
        case 0x384Fu:
            vm->cpu.ip = 0x384Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3850u; break;
        case 0x3850u:
            vm->cpu.ip = 0x3850u;
            st = pr_vm_call_far(vm, 0x3855u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3855u:
            vm->cpu.ip = 0x3855u;
            st = pr_vm_call_far(vm, 0x385Au, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x385Au:
            vm->cpu.ip = 0x385Au;
            st = pr_vm_call_far(vm, 0x385Fu, 0x03E0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x385Fu:
            vm->cpu.ip = 0x385Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3861u; break;
        case 0x3861u:
            vm->cpu.ip = 0x3861u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3862u; break;
        case 0x3862u:
            vm->cpu.ip = 0x3862u;
            st = pr_vm_call_far(vm, 0x3867u, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3867u:
            vm->cpu.ip = 0x3867u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x386Bu; break;
        case 0x386Bu:
            vm->cpu.ip = 0x386Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(vm->cpu.di));
            pc = 0x386Eu; break;
        case 0x386Eu:
            vm->cpu.ip = 0x386Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint16_t)(vm->cpu.es));
            pc = 0x3871u; break;
        case 0x3871u:
            vm->cpu.ip = 0x3871u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x3875u; break;
        case 0x3875u:
            vm->cpu.ip = 0x3875u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3878u; break;
        case 0x3878u:
            vm->cpu.ip = 0x3878u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x00C1u));
            pc = 0x387Cu; break;
        case 0x387Cu:
            vm->cpu.ip = 0x387Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x387Du; break;
        case 0x387Du:
            vm->cpu.ip = 0x387Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x387Eu; break;
        case 0x387Eu:
            vm->cpu.ip = 0x387Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x3881u; break;
        case 0x3881u:
            vm->cpu.ip = 0x3881u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3882u; break;
        case 0x3882u:
            vm->cpu.ip = 0x3882u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3883u; break;
        case 0x3883u:
            vm->cpu.ip = 0x3883u;
            vm->cpu.ax = (uint16_t)(0x0006u);
            pc = 0x3886u; break;
        case 0x3886u:
            vm->cpu.ip = 0x3886u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3887u; break;
        case 0x3887u:
            vm->cpu.ip = 0x3887u;
            st = pr_vm_call_far(vm, 0x388Cu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x388Cu:
            vm->cpu.ip = 0x388Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x388Fu; break;
        case 0x388Fu:
            vm->cpu.ip = 0x388Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x3894u; break;
        case 0x3894u:
            vm->cpu.ip = 0x3894u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3897u; break;
        case 0x3897u:
            vm->cpu.ip = 0x3897u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x389Au; break;
        case 0x389Au:
            vm->cpu.ip = 0x389Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu), (uint8_t)(0x0Cu));
            pc = 0x38A0u; break;
        case 0x38A0u:
            vm->cpu.ip = 0x38A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x38A2u; break;
        case 0x38A2u:
            vm->cpu.ip = 0x38A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38A3u; break;
        case 0x38A3u:
            vm->cpu.ip = 0x38A3u;
            st = pr_vm_call_far(vm, 0x38A8u, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x38A8u:
            vm->cpu.ip = 0x38A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x38ABu; break;
        case 0x38ABu:
            vm->cpu.ip = 0x38ABu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x38AEu; break;
        case 0x38AEu:
            vm->cpu.ip = 0x38AEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x38B3u; break;
        case 0x38B3u:
            vm->cpu.ip = 0x38B3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x38B6u; break;
        case 0x38B6u:
            vm->cpu.ip = 0x38B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BDu))));
            pc = 0x38BBu; break;
        case 0x38BBu:
            vm->cpu.ip = 0x38BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x38BEu; break;
        case 0x38BEu:
            vm->cpu.ip = 0x38BEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x38C1u; break;
        case 0x38C1u:
            vm->cpu.ip = 0x38C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BEu))));
            pc = 0x38C6u; break;
        case 0x38C6u:
            vm->cpu.ip = 0x38C6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x38C9u; break;
        case 0x38C9u:
            vm->cpu.ip = 0x38C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x38CCu; break;
        case 0x38CCu:
            vm->cpu.ip = 0x38CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x38D1u; break;
        case 0x38D1u:
            vm->cpu.ip = 0x38D1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x38D4u; break;
        case 0x38D4u:
            vm->cpu.ip = 0x38D4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x38D7u; break;
        case 0x38D7u:
            vm->cpu.ip = 0x38D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x38DCu; break;
        case 0x38DCu:
            vm->cpu.ip = 0x38DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38DDu; break;
        case 0x38DDu:
            vm->cpu.ip = 0x38DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x38DFu; break;
        case 0x38DFu:
            vm->cpu.ip = 0x38DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38E0u; break;
        case 0x38E0u:
            vm->cpu.ip = 0x38E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x38E2u; break;
        case 0x38E2u:
            vm->cpu.ip = 0x38E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38E3u; break;
        case 0x38E3u:
            vm->cpu.ip = 0x38E3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x38E4u; break;
        case 0x38E4u:
            vm->cpu.ip = 0x38E4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x38E5u; break;
        case 0x38E5u:
            vm->cpu.ip = 0x38E5u;
            st = pr_vm_call_near(vm, 0x38E8u, 0x35BEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x38E8u:
            vm->cpu.ip = 0x38E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x38EAu; break;
        case 0x38EAu:
            vm->cpu.ip = 0x38EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38EBu; break;
        case 0x38EBu:
            vm->cpu.ip = 0x38EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x38EDu; break;
        case 0x38EDu:
            vm->cpu.ip = 0x38EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38EEu; break;
        case 0x38EEu:
            vm->cpu.ip = 0x38EEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x38EFu; break;
        case 0x38EFu:
            vm->cpu.ip = 0x38EFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x38F0u; break;
        case 0x38F0u:
            vm->cpu.ip = 0x38F0u;
            st = pr_vm_call_near(vm, 0x38F3u, 0x34DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x38F3u:
            vm->cpu.ip = 0x38F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x38F5u; break;
        case 0x38F5u:
            vm->cpu.ip = 0x38F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38F6u; break;
        case 0x38F6u:
            vm->cpu.ip = 0x38F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x38F8u; break;
        case 0x38F8u:
            vm->cpu.ip = 0x38F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38F9u; break;
        case 0x38F9u:
            vm->cpu.ip = 0x38F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x38FBu; break;
        case 0x38FBu:
            vm->cpu.ip = 0x38FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x38FCu; break;
        case 0x38FCu:
            vm->cpu.ip = 0x38FCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x38FFu; break;
        case 0x38FFu:
            vm->cpu.ip = 0x38FFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3900u; break;
        case 0x3900u:
            vm->cpu.ip = 0x3900u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3901u; break;
        case 0x3901u:
            vm->cpu.ip = 0x3901u;
            vm->cpu.di = (uint16_t)(0x37C9u);
            pc = 0x3904u; break;
        case 0x3904u:
            vm->cpu.ip = 0x3904u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3905u; break;
        case 0x3905u:
            vm->cpu.ip = 0x3905u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3906u; break;
        case 0x3906u:
            vm->cpu.ip = 0x3906u;
            st = pr_vm_call_far(vm, 0x390Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x390Bu:
            vm->cpu.ip = 0x390Bu;
            st = pr_vm_call_far(vm, 0x3910u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3910u:
            vm->cpu.ip = 0x3910u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x3912u; break;
        case 0x3912u:
            vm->cpu.ip = 0x3912u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3913u; break;
        case 0x3913u:
            vm->cpu.ip = 0x3913u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3915u; break;
        case 0x3915u:
            vm->cpu.ip = 0x3915u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3916u; break;
        case 0x3916u:
            vm->cpu.ip = 0x3916u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x3918u; break;
        case 0x3918u:
            vm->cpu.ip = 0x3918u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3919u; break;
        case 0x3919u:
            vm->cpu.ip = 0x3919u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x391Cu; break;
        case 0x391Cu:
            vm->cpu.ip = 0x391Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x391Du; break;
        case 0x391Du:
            vm->cpu.ip = 0x391Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x391Eu; break;
        case 0x391Eu:
            vm->cpu.ip = 0x391Eu;
            vm->cpu.di = (uint16_t)(0x37CDu);
            pc = 0x3921u; break;
        case 0x3921u:
            vm->cpu.ip = 0x3921u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3922u; break;
        case 0x3922u:
            vm->cpu.ip = 0x3922u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3923u; break;
        case 0x3923u:
            vm->cpu.ip = 0x3923u;
            st = pr_vm_call_far(vm, 0x3928u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3928u:
            vm->cpu.ip = 0x3928u;
            st = pr_vm_call_far(vm, 0x392Du, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x392Du:
            vm->cpu.ip = 0x392Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x392Fu; break;
        case 0x392Fu:
            vm->cpu.ip = 0x392Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3930u; break;
        case 0x3930u:
            vm->cpu.ip = 0x3930u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x3932u; break;
        case 0x3932u:
            vm->cpu.ip = 0x3932u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3933u; break;
        case 0x3933u:
            vm->cpu.ip = 0x3933u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x3935u; break;
        case 0x3935u:
            vm->cpu.ip = 0x3935u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3936u; break;
        case 0x3936u:
            vm->cpu.ip = 0x3936u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x3939u; break;
        case 0x3939u:
            vm->cpu.ip = 0x3939u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x393Au; break;
        case 0x393Au:
            vm->cpu.ip = 0x393Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x393Bu; break;
        case 0x393Bu:
            vm->cpu.ip = 0x393Bu;
            vm->cpu.di = (uint16_t)(0x37DCu);
            pc = 0x393Eu; break;
        case 0x393Eu:
            vm->cpu.ip = 0x393Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x393Fu; break;
        case 0x393Fu:
            vm->cpu.ip = 0x393Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3940u; break;
        case 0x3940u:
            vm->cpu.ip = 0x3940u;
            st = pr_vm_call_far(vm, 0x3945u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3945u:
            vm->cpu.ip = 0x3945u;
            st = pr_vm_call_far(vm, 0x394Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x394Au:
            vm->cpu.ip = 0x394Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x394Cu; break;
        case 0x394Cu:
            vm->cpu.ip = 0x394Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x394Du; break;
        case 0x394Du:
            vm->cpu.ip = 0x394Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x10u));
            pc = 0x394Fu; break;
        case 0x394Fu:
            vm->cpu.ip = 0x394Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3950u; break;
        case 0x3950u:
            vm->cpu.ip = 0x3950u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x3952u; break;
        case 0x3952u:
            vm->cpu.ip = 0x3952u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3953u; break;
        case 0x3953u:
            vm->cpu.ip = 0x3953u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x3956u; break;
        case 0x3956u:
            vm->cpu.ip = 0x3956u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3957u; break;
        case 0x3957u:
            vm->cpu.ip = 0x3957u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3958u; break;
        case 0x3958u:
            vm->cpu.ip = 0x3958u;
            vm->cpu.di = (uint16_t)(0x37CDu);
            pc = 0x395Bu; break;
        case 0x395Bu:
            vm->cpu.ip = 0x395Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x395Cu; break;
        case 0x395Cu:
            vm->cpu.ip = 0x395Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x395Du; break;
        case 0x395Du:
            vm->cpu.ip = 0x395Du;
            st = pr_vm_call_far(vm, 0x3962u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3962u:
            vm->cpu.ip = 0x3962u;
            st = pr_vm_call_far(vm, 0x3967u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3967u:
            vm->cpu.ip = 0x3967u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3969u; break;
        case 0x3969u:
            vm->cpu.ip = 0x3969u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x396Au; break;
        case 0x396Au:
            vm->cpu.ip = 0x396Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x396Cu; break;
        case 0x396Cu:
            vm->cpu.ip = 0x396Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x396Du; break;
        case 0x396Du:
            vm->cpu.ip = 0x396Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x396Eu; break;
        case 0x396Eu:
            vm->cpu.ip = 0x396Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x396Fu; break;
        case 0x396Fu:
            vm->cpu.ip = 0x396Fu;
            st = pr_vm_call_near(vm, 0x3972u, 0x34DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3972u:
            vm->cpu.ip = 0x3972u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x00u));
            pc = 0x3976u; break;
        case 0x3976u:
            vm->cpu.ip = 0x3976u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x397Au; break;
        case 0x397Au:
            vm->cpu.ip = 0x397Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x39AFu : 0x397Cu; break;
        case 0x397Cu:
            vm->cpu.ip = 0x397Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x397Fu; break;
        case 0x397Fu:
            vm->cpu.ip = 0x397Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x3985u; break;
        case 0x3985u:
            vm->cpu.ip = 0x3985u;
            pc = pr_cc_ne(&vm->cpu) ? 0x399Cu : 0x3987u; break;
        case 0x3987u:
            vm->cpu.ip = 0x3987u;
            vm->cpu.di = (uint16_t)(0x37E0u);
            pc = 0x398Au; break;
        case 0x398Au:
            vm->cpu.ip = 0x398Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x398Bu; break;
        case 0x398Bu:
            vm->cpu.ip = 0x398Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x398Cu; break;
        case 0x398Cu:
            vm->cpu.ip = 0x398Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x398Fu; break;
        case 0x398Fu:
            vm->cpu.ip = 0x398Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3990u; break;
        case 0x3990u:
            vm->cpu.ip = 0x3990u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3991u; break;
        case 0x3991u:
            vm->cpu.ip = 0x3991u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x3994u; break;
        case 0x3994u:
            vm->cpu.ip = 0x3994u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3995u; break;
        case 0x3995u:
            vm->cpu.ip = 0x3995u;
            st = pr_vm_call_far(vm, 0x399Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x399Au:
            vm->cpu.ip = 0x399Au;
            pc = 0x39AFu; break;
        case 0x399Cu:
            vm->cpu.ip = 0x399Cu;
            vm->cpu.di = (uint16_t)(0x37E6u);
            pc = 0x399Fu; break;
        case 0x399Fu:
            vm->cpu.ip = 0x399Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x39A0u; break;
        case 0x39A0u:
            vm->cpu.ip = 0x39A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39A1u; break;
        case 0x39A1u:
            vm->cpu.ip = 0x39A1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x39A4u; break;
        case 0x39A4u:
            vm->cpu.ip = 0x39A4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x39A5u; break;
        case 0x39A5u:
            vm->cpu.ip = 0x39A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39A6u; break;
        case 0x39A6u:
            vm->cpu.ip = 0x39A6u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x39A9u; break;
        case 0x39A9u:
            vm->cpu.ip = 0x39A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x39AAu; break;
        case 0x39AAu:
            vm->cpu.ip = 0x39AAu;
            st = pr_vm_call_far(vm, 0x39AFu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x39AFu:
            vm->cpu.ip = 0x39AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE0u));
            pc = 0x39B2u; break;
        case 0x39B2u:
            vm->cpu.ip = 0x39B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x39B3u; break;
        case 0x39B3u:
            vm->cpu.ip = 0x39B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39B4u; break;
        case 0x39B4u:
            vm->cpu.ip = 0x39B4u;
            vm->cpu.di = (uint16_t)(0x37C8u);
            pc = 0x39B7u; break;
        case 0x39B7u:
            vm->cpu.ip = 0x39B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x39B8u; break;
        case 0x39B8u:
            vm->cpu.ip = 0x39B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39B9u; break;
        case 0x39B9u:
            vm->cpu.ip = 0x39B9u;
            st = pr_vm_call_far(vm, 0x39BEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x39BEu:
            vm->cpu.ip = 0x39BEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE0u));
            pc = 0x39C2u; break;
        case 0x39C2u:
            vm->cpu.ip = 0x39C2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x39C3u; break;
        case 0x39C3u:
            vm->cpu.ip = 0x39C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39C4u; break;
        case 0x39C4u:
            vm->cpu.ip = 0x39C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x39C7u; break;
        case 0x39C7u:
            vm->cpu.ip = 0x39C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x39C8u; break;
        case 0x39C8u:
            vm->cpu.ip = 0x39C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39C9u; break;
        case 0x39C9u:
            vm->cpu.ip = 0x39C9u;
            st = pr_vm_call_far(vm, 0x39CEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x39CEu:
            vm->cpu.ip = 0x39CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x39D1u; break;
        case 0x39D1u:
            vm->cpu.ip = 0x39D1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x39D3u; break;
        case 0x39D3u:
            vm->cpu.ip = 0x39D3u;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x39D6u; break;
        case 0x39D6u:
            vm->cpu.ip = 0x39D6u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x39D8u; break;
        case 0x39D8u:
            vm->cpu.ip = 0x39D8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x39DAu; break;
        case 0x39DAu:
            vm->cpu.ip = 0x39DAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x07BFu));
            pc = 0x39DEu; break;
        case 0x39DEu:
            vm->cpu.ip = 0x39DEu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x39DFu; break;
        case 0x39DFu:
            vm->cpu.ip = 0x39DFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39E0u; break;
        case 0x39E0u:
            vm->cpu.ip = 0x39E0u;
            st = pr_vm_call_far(vm, 0x39E5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x39E5u:
            vm->cpu.ip = 0x39E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x39E7u; break;
        case 0x39E7u:
            vm->cpu.ip = 0x39E7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x39E8u; break;
        case 0x39E8u:
            vm->cpu.ip = 0x39E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x39EAu; break;
        case 0x39EAu:
            vm->cpu.ip = 0x39EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x39EBu; break;
        case 0x39EBu:
            vm->cpu.ip = 0x39EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x39EDu; break;
        case 0x39EDu:
            vm->cpu.ip = 0x39EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x39EEu; break;
        case 0x39EEu:
            vm->cpu.ip = 0x39EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x39F0u; break;
        case 0x39F0u:
            vm->cpu.ip = 0x39F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x39F1u; break;
        case 0x39F1u:
            vm->cpu.ip = 0x39F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x39F3u; break;
        case 0x39F3u:
            vm->cpu.ip = 0x39F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x39F4u; break;
        case 0x39F4u:
            vm->cpu.ip = 0x39F4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x39F7u; break;
        case 0x39F7u:
            vm->cpu.ip = 0x39F7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x39F8u; break;
        case 0x39F8u:
            vm->cpu.ip = 0x39F8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x39F9u; break;
        case 0x39F9u:
            vm->cpu.ip = 0x39F9u;
            st = pr_vm_call_far(vm, 0x39FEu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x39FEu:
            vm->cpu.ip = 0x39FEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3A01u; break;
        case 0x3A01u:
            vm->cpu.ip = 0x3A01u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3A05u; break;
        case 0x3A05u:
            vm->cpu.ip = 0x3A05u;
            pc = pr_cc_e(&vm->cpu) ? 0x3A0Au : 0x3A07u; break;
        case 0x3A07u:
            vm->cpu.ip = 0x3A07u;
            pc = 0x3E27u; break;
        case 0x3A0Au:
            vm->cpu.ip = 0x3A0Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x3A0Du; break;
        case 0x3A0Du:
            vm->cpu.ip = 0x3A0Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x3A0Fu; break;
        case 0x3A0Fu:
            vm->cpu.ip = 0x3A0Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x3A14u : 0x3A11u; break;
        case 0x3A11u:
            vm->cpu.ip = 0x3A11u;
            pc = 0x3A9Eu; break;
        case 0x3A14u:
            vm->cpu.ip = 0x3A14u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x01u));
            pc = 0x3A18u; break;
        case 0x3A18u:
            vm->cpu.ip = 0x3A18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3A1Bu; break;
        case 0x3A1Bu:
            vm->cpu.ip = 0x3A1Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x3A1Du; break;
        case 0x3A1Du:
            vm->cpu.ip = 0x3A1Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x3A25u : 0x3A1Fu; break;
        case 0x3A1Fu:
            vm->cpu.ip = 0x3A1Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x02u));
            pc = 0x3A23u; break;
        case 0x3A23u:
            vm->cpu.ip = 0x3A23u;
            pc = 0x3A9Bu; break;
        case 0x3A25u:
            vm->cpu.ip = 0x3A25u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x31u);
            pc = 0x3A27u; break;
        case 0x3A27u:
            vm->cpu.ip = 0x3A27u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3A5Cu : 0x3A29u; break;
        case 0x3A29u:
            vm->cpu.ip = 0x3A29u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x03u));
            pc = 0x3A2Du; break;
        case 0x3A2Du:
            vm->cpu.ip = 0x3A2Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x3A31u; break;
        case 0x3A31u:
            vm->cpu.ip = 0x3A31u;
            vm->cpu.di = (uint16_t)(0x083Au);
            pc = 0x3A34u; break;
        case 0x3A34u:
            vm->cpu.ip = 0x3A34u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x3A35u; break;
        case 0x3A35u:
            vm->cpu.ip = 0x3A35u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A36u; break;
        case 0x3A36u:
            vm->cpu.ip = 0x3A36u;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x3A39u; break;
        case 0x3A39u:
            vm->cpu.ip = 0x3A39u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A3Au; break;
        case 0x3A3Au:
            vm->cpu.ip = 0x3A3Au;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x3A3Du; break;
        case 0x3A3Du:
            vm->cpu.ip = 0x3A3Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A3Eu; break;
        case 0x3A3Eu:
            vm->cpu.ip = 0x3A3Eu;
            st = pr_vm_call_far(vm, 0x3A43u, 0x0AF8u, 0x0CBCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A43u:
            vm->cpu.ip = 0x3A43u;
            vm->cpu.di = (uint16_t)(0x37ECu);
            pc = 0x3A46u; break;
        case 0x3A46u:
            vm->cpu.ip = 0x3A46u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3A47u; break;
        case 0x3A47u:
            vm->cpu.ip = 0x3A47u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A48u; break;
        case 0x3A48u:
            vm->cpu.ip = 0x3A48u;
            vm->cpu.di = (uint16_t)(0x083Au);
            pc = 0x3A4Bu; break;
        case 0x3A4Bu:
            vm->cpu.ip = 0x3A4Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x3A4Cu; break;
        case 0x3A4Cu:
            vm->cpu.ip = 0x3A4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A4Du; break;
        case 0x3A4Du:
            vm->cpu.ip = 0x3A4Du;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x3A50u; break;
        case 0x3A50u:
            vm->cpu.ip = 0x3A50u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A51u; break;
        case 0x3A51u:
            vm->cpu.ip = 0x3A51u;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x3A54u; break;
        case 0x3A54u:
            vm->cpu.ip = 0x3A54u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A55u; break;
        case 0x3A55u:
            vm->cpu.ip = 0x3A55u;
            st = pr_vm_call_far(vm, 0x3A5Au, 0x0AF8u, 0x0C68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A5Au:
            vm->cpu.ip = 0x3A5Au;
            pc = 0x3A9Bu; break;
        case 0x3A5Cu:
            vm->cpu.ip = 0x3A5Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x3A5Eu; break;
        case 0x3A5Eu:
            vm->cpu.ip = 0x3A5Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3A93u : 0x3A60u; break;
        case 0x3A60u:
            vm->cpu.ip = 0x3A60u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x03u));
            pc = 0x3A64u; break;
        case 0x3A64u:
            vm->cpu.ip = 0x3A64u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x01u));
            pc = 0x3A68u; break;
        case 0x3A68u:
            vm->cpu.ip = 0x3A68u;
            vm->cpu.di = (uint16_t)(0x083Au);
            pc = 0x3A6Bu; break;
        case 0x3A6Bu:
            vm->cpu.ip = 0x3A6Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x3A6Cu; break;
        case 0x3A6Cu:
            vm->cpu.ip = 0x3A6Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A6Du; break;
        case 0x3A6Du:
            vm->cpu.ip = 0x3A6Du;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x3A70u; break;
        case 0x3A70u:
            vm->cpu.ip = 0x3A70u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A71u; break;
        case 0x3A71u:
            vm->cpu.ip = 0x3A71u;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x3A74u; break;
        case 0x3A74u:
            vm->cpu.ip = 0x3A74u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A75u; break;
        case 0x3A75u:
            vm->cpu.ip = 0x3A75u;
            st = pr_vm_call_far(vm, 0x3A7Au, 0x0AF8u, 0x0CBCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A7Au:
            vm->cpu.ip = 0x3A7Au;
            vm->cpu.di = (uint16_t)(0x37F1u);
            pc = 0x3A7Du; break;
        case 0x3A7Du:
            vm->cpu.ip = 0x3A7Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3A7Eu; break;
        case 0x3A7Eu:
            vm->cpu.ip = 0x3A7Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A7Fu; break;
        case 0x3A7Fu:
            vm->cpu.ip = 0x3A7Fu;
            vm->cpu.di = (uint16_t)(0x083Au);
            pc = 0x3A82u; break;
        case 0x3A82u:
            vm->cpu.ip = 0x3A82u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x3A83u; break;
        case 0x3A83u:
            vm->cpu.ip = 0x3A83u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A84u; break;
        case 0x3A84u:
            vm->cpu.ip = 0x3A84u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x3A87u; break;
        case 0x3A87u:
            vm->cpu.ip = 0x3A87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A88u; break;
        case 0x3A88u:
            vm->cpu.ip = 0x3A88u;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x3A8Bu; break;
        case 0x3A8Bu:
            vm->cpu.ip = 0x3A8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A8Cu; break;
        case 0x3A8Cu:
            vm->cpu.ip = 0x3A8Cu;
            st = pr_vm_call_far(vm, 0x3A91u, 0x0AF8u, 0x0C68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A91u:
            vm->cpu.ip = 0x3A91u;
            pc = 0x3A9Bu; break;
        case 0x3A93u:
            vm->cpu.ip = 0x3A93u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x3A95u; break;
        case 0x3A95u:
            vm->cpu.ip = 0x3A95u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3A9Bu : 0x3A97u; break;
        case 0x3A97u:
            vm->cpu.ip = 0x3A97u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x04u));
            pc = 0x3A9Bu; break;
        case 0x3A9Bu:
            vm->cpu.ip = 0x3A9Bu;
            pc = 0x3E27u; break;
        case 0x3A9Eu:
            vm->cpu.ip = 0x3A9Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x3AA0u; break;
        case 0x3AA0u:
            vm->cpu.ip = 0x3AA0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3AC9u : 0x3AA2u; break;
        case 0x3AA2u:
            vm->cpu.ip = 0x3AA2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x02u));
            pc = 0x3AA6u; break;
        case 0x3AA6u:
            vm->cpu.ip = 0x3AA6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3AA9u; break;
        case 0x3AA9u:
            vm->cpu.ip = 0x3AA9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3AAAu; break;
        case 0x3AAAu:
            vm->cpu.ip = 0x3AAAu;
            vm->cpu.di = (uint16_t)(0x37F6u);
            pc = 0x3AADu; break;
        case 0x3AADu:
            vm->cpu.ip = 0x3AADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3AAEu; break;
        case 0x3AAEu:
            vm->cpu.ip = 0x3AAEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3AAFu; break;
        case 0x3AAFu:
            vm->cpu.ip = 0x3AAFu;
            st = pr_vm_call_far(vm, 0x3AB4u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3AB4u:
            vm->cpu.ip = 0x3AB4u;
            pc = pr_cc_e(&vm->cpu) ? 0x3ABCu : 0x3AB6u; break;
        case 0x3AB6u:
            vm->cpu.ip = 0x3AB6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x3ABAu; break;
        case 0x3ABAu:
            vm->cpu.ip = 0x3ABAu;
            pc = 0x3AC6u; break;
        case 0x3ABCu:
            vm->cpu.ip = 0x3ABCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3ABFu; break;
        case 0x3ABFu:
            vm->cpu.ip = 0x3ABFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3AC2u; break;
        case 0x3AC2u:
            vm->cpu.ip = 0x3AC2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x05u));
            pc = 0x3AC6u; break;
        case 0x3AC6u:
            vm->cpu.ip = 0x3AC6u;
            pc = 0x3E27u; break;
        case 0x3AC9u:
            vm->cpu.ip = 0x3AC9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x3ACBu; break;
        case 0x3ACBu:
            vm->cpu.ip = 0x3ACBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B3Bu : 0x3ACDu; break;
        case 0x3ACDu:
            vm->cpu.ip = 0x3ACDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x03u));
            pc = 0x3AD1u; break;
        case 0x3AD1u:
            vm->cpu.ip = 0x3AD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3AD4u; break;
        case 0x3AD4u:
            vm->cpu.ip = 0x3AD4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x57u);
            pc = 0x3AD6u; break;
        case 0x3AD6u:
            vm->cpu.ip = 0x3AD6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3ADEu : 0x3AD8u; break;
        case 0x3AD8u:
            vm->cpu.ip = 0x3AD8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x06u));
            pc = 0x3ADCu; break;
        case 0x3ADCu:
            vm->cpu.ip = 0x3ADCu;
            pc = 0x3B1Eu; break;
        case 0x3ADEu:
            vm->cpu.ip = 0x3ADEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x3AE0u; break;
        case 0x3AE0u:
            vm->cpu.ip = 0x3AE0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3AE8u : 0x3AE2u; break;
        case 0x3AE2u:
            vm->cpu.ip = 0x3AE2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x01u));
            pc = 0x3AE6u; break;
        case 0x3AE6u:
            vm->cpu.ip = 0x3AE6u;
            pc = 0x3B1Eu; break;
        case 0x3AE8u:
            vm->cpu.ip = 0x3AE8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x3AEAu; break;
        case 0x3AEAu:
            vm->cpu.ip = 0x3AEAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3AF2u : 0x3AECu; break;
        case 0x3AECu:
            vm->cpu.ip = 0x3AECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x04u));
            pc = 0x3AF0u; break;
        case 0x3AF0u:
            vm->cpu.ip = 0x3AF0u;
            pc = 0x3B1Eu; break;
        case 0x3AF2u:
            vm->cpu.ip = 0x3AF2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x46u);
            pc = 0x3AF4u; break;
        case 0x3AF4u:
            vm->cpu.ip = 0x3AF4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3AFCu : 0x3AF6u; break;
        case 0x3AF6u:
            vm->cpu.ip = 0x3AF6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x04u));
            pc = 0x3AFAu; break;
        case 0x3AFAu:
            vm->cpu.ip = 0x3AFAu;
            pc = 0x3B1Eu; break;
        case 0x3AFCu:
            vm->cpu.ip = 0x3AFCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x3AFEu; break;
        case 0x3AFEu:
            vm->cpu.ip = 0x3AFEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B06u : 0x3B00u; break;
        case 0x3B00u:
            vm->cpu.ip = 0x3B00u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x05u));
            pc = 0x3B04u; break;
        case 0x3B04u:
            vm->cpu.ip = 0x3B04u;
            pc = 0x3B1Eu; break;
        case 0x3B06u:
            vm->cpu.ip = 0x3B06u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x3B08u; break;
        case 0x3B08u:
            vm->cpu.ip = 0x3B08u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B10u : 0x3B0Au; break;
        case 0x3B0Au:
            vm->cpu.ip = 0x3B0Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x02u));
            pc = 0x3B0Eu; break;
        case 0x3B0Eu:
            vm->cpu.ip = 0x3B0Eu;
            pc = 0x3B1Eu; break;
        case 0x3B10u:
            vm->cpu.ip = 0x3B10u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Cu);
            pc = 0x3B12u; break;
        case 0x3B12u:
            vm->cpu.ip = 0x3B12u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B1Au : 0x3B14u; break;
        case 0x3B14u:
            vm->cpu.ip = 0x3B14u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x03u));
            pc = 0x3B18u; break;
        case 0x3B18u:
            vm->cpu.ip = 0x3B18u;
            pc = 0x3B1Eu; break;
        case 0x3B1Au:
            vm->cpu.ip = 0x3B1Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x01u));
            pc = 0x3B1Eu; break;
        case 0x3B1Eu:
            vm->cpu.ip = 0x3B1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3B21u; break;
        case 0x3B21u:
            vm->cpu.ip = 0x3B21u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3B22u; break;
        case 0x3B22u:
            vm->cpu.ip = 0x3B22u;
            vm->cpu.di = (uint16_t)(0x37F6u);
            pc = 0x3B25u; break;
        case 0x3B25u:
            vm->cpu.ip = 0x3B25u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3B26u; break;
        case 0x3B26u:
            vm->cpu.ip = 0x3B26u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3B27u; break;
        case 0x3B27u:
            vm->cpu.ip = 0x3B27u;
            st = pr_vm_call_far(vm, 0x3B2Cu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3B2Cu:
            vm->cpu.ip = 0x3B2Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x3B34u : 0x3B2Eu; break;
        case 0x3B2Eu:
            vm->cpu.ip = 0x3B2Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x3B32u; break;
        case 0x3B32u:
            vm->cpu.ip = 0x3B32u;
            pc = 0x3B38u; break;
        case 0x3B34u:
            vm->cpu.ip = 0x3B34u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x05u));
            pc = 0x3B38u; break;
        case 0x3B38u:
            vm->cpu.ip = 0x3B38u;
            pc = 0x3E27u; break;
        case 0x3B3Bu:
            vm->cpu.ip = 0x3B3Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x3B3Du; break;
        case 0x3B3Du:
            vm->cpu.ip = 0x3B3Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x3BAFu : 0x3B3Fu; break;
        case 0x3B3Fu:
            vm->cpu.ip = 0x3B3Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3B42u; break;
        case 0x3B42u:
            vm->cpu.ip = 0x3B42u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Cu);
            pc = 0x3B44u; break;
        case 0x3B44u:
            vm->cpu.ip = 0x3B44u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B59u : 0x3B46u; break;
        case 0x3B46u:
            vm->cpu.ip = 0x3B46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3B49u; break;
        case 0x3B49u:
            vm->cpu.ip = 0x3B49u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x02u));
            pc = 0x3B4Fu; break;
        case 0x3B4Fu:
            vm->cpu.ip = 0x3B4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3B51u; break;
        case 0x3B51u:
            vm->cpu.ip = 0x3B51u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3B52u; break;
        case 0x3B52u:
            vm->cpu.ip = 0x3B52u;
            st = pr_vm_call_far(vm, 0x3B57u, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3B57u:
            vm->cpu.ip = 0x3B57u;
            pc = 0x3BA4u; break;
        case 0x3B59u:
            vm->cpu.ip = 0x3B59u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x3B5Bu; break;
        case 0x3B5Bu:
            vm->cpu.ip = 0x3B5Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B70u : 0x3B5Du; break;
        case 0x3B5Du:
            vm->cpu.ip = 0x3B5Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3B60u; break;
        case 0x3B60u:
            vm->cpu.ip = 0x3B60u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x01u));
            pc = 0x3B66u; break;
        case 0x3B66u:
            vm->cpu.ip = 0x3B66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3B68u; break;
        case 0x3B68u:
            vm->cpu.ip = 0x3B68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3B69u; break;
        case 0x3B69u:
            vm->cpu.ip = 0x3B69u;
            st = pr_vm_call_far(vm, 0x3B6Eu, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3B6Eu:
            vm->cpu.ip = 0x3B6Eu;
            pc = 0x3BA4u; break;
        case 0x3B70u:
            vm->cpu.ip = 0x3B70u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x3B72u; break;
        case 0x3B72u:
            vm->cpu.ip = 0x3B72u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B89u : 0x3B74u; break;
        case 0x3B74u:
            vm->cpu.ip = 0x3B74u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3B77u; break;
        case 0x3B77u:
            vm->cpu.ip = 0x3B77u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x3B7Cu; break;
        case 0x3B7Cu:
            vm->cpu.ip = 0x3B7Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3B7Fu; break;
        case 0x3B7Fu:
            vm->cpu.ip = 0x3B7Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x3B83u; break;
        case 0x3B83u:
            vm->cpu.ip = 0x3B83u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3B87u; break;
        case 0x3B87u:
            vm->cpu.ip = 0x3B87u;
            pc = 0x3BA4u; break;
        case 0x3B89u:
            vm->cpu.ip = 0x3B89u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x3B8Bu; break;
        case 0x3B8Bu:
            vm->cpu.ip = 0x3B8Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x3B91u : 0x3B8Du; break;
        case 0x3B8Du:
            vm->cpu.ip = 0x3B8Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x3B8Fu; break;
        case 0x3B8Fu:
            vm->cpu.ip = 0x3B8Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3BA4u : 0x3B91u; break;
        case 0x3B91u:
            vm->cpu.ip = 0x3B91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x3B94u; break;
        case 0x3B94u:
            vm->cpu.ip = 0x3B94u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3B97u; break;
        case 0x3B97u:
            vm->cpu.ip = 0x3B97u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3B9Cu; break;
        case 0x3B9Cu:
            vm->cpu.ip = 0x3B9Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x01u));
            pc = 0x3BA0u; break;
        case 0x3BA0u:
            vm->cpu.ip = 0x3BA0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3BA4u; break;
        case 0x3BA4u:
            vm->cpu.ip = 0x3BA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3BA6u; break;
        case 0x3BA6u:
            vm->cpu.ip = 0x3BA6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3BA7u; break;
        case 0x3BA7u:
            vm->cpu.ip = 0x3BA7u;
            st = pr_vm_call_far(vm, 0x3BACu, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3BACu:
            vm->cpu.ip = 0x3BACu;
            pc = 0x3E27u; break;
        case 0x3BAFu:
            vm->cpu.ip = 0x3BAFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x3BB1u; break;
        case 0x3BB1u:
            vm->cpu.ip = 0x3BB1u;
            pc = pr_cc_e(&vm->cpu) ? 0x3BB6u : 0x3BB3u; break;
        case 0x3BB3u:
            vm->cpu.ip = 0x3BB3u;
            pc = 0x3E27u; break;
        case 0x3BB6u:
            vm->cpu.ip = 0x3BB6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x3BB9u; break;
        case 0x3BB9u:
            vm->cpu.ip = 0x3BB9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x3BBBu; break;
        case 0x3BBBu:
            vm->cpu.ip = 0x3BBBu;
            pc = pr_cc_e(&vm->cpu) ? 0x3BC0u : 0x3BBDu; break;
        case 0x3BBDu:
            vm->cpu.ip = 0x3BBDu;
            pc = 0x3D01u; break;
        case 0x3BC0u:
            vm->cpu.ip = 0x3BC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x3BC3u; break;
        case 0x3BC3u:
            vm->cpu.ip = 0x3BC3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x3BC5u; break;
        case 0x3BC5u:
            vm->cpu.ip = 0x3BC5u;
            pc = pr_cc_e(&vm->cpu) ? 0x3BCAu : 0x3BC7u; break;
        case 0x3BC7u:
            vm->cpu.ip = 0x3BC7u;
            pc = 0x3C62u; break;
        case 0x3BCAu:
            vm->cpu.ip = 0x3BCAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3BCDu; break;
        case 0x3BCDu:
            vm->cpu.ip = 0x3BCDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x3BCFu; break;
        case 0x3BCFu:
            vm->cpu.ip = 0x3BCFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3BF1u : 0x3BD1u; break;
        case 0x3BD1u:
            vm->cpu.ip = 0x3BD1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3BD4u; break;
        case 0x3BD4u:
            vm->cpu.ip = 0x3BD4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3BDAu; break;
        case 0x3BDAu:
            vm->cpu.ip = 0x3BDAu;
            pc = pr_cc_be(&vm->cpu) ? 0x3BE6u : 0x3BDCu; break;
        case 0x3BDCu:
            vm->cpu.ip = 0x3BDCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3BDFu; break;
        case 0x3BDFu:
            vm->cpu.ip = 0x3BDFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3BE4u; break;
        case 0x3BE4u:
            vm->cpu.ip = 0x3BE4u;
            pc = 0x3BEFu; break;
        case 0x3BE6u:
            vm->cpu.ip = 0x3BE6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3BE9u; break;
        case 0x3BE9u:
            vm->cpu.ip = 0x3BE9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BDu), (uint8_t)(0x0Du));
            pc = 0x3BEFu; break;
        case 0x3BEFu:
            vm->cpu.ip = 0x3BEFu;
            pc = 0x3C57u; break;
        case 0x3BF1u:
            vm->cpu.ip = 0x3BF1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x3BF3u; break;
        case 0x3BF3u:
            vm->cpu.ip = 0x3BF3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3C15u : 0x3BF5u; break;
        case 0x3BF5u:
            vm->cpu.ip = 0x3BF5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3BF8u; break;
        case 0x3BF8u:
            vm->cpu.ip = 0x3BF8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x3BFEu; break;
        case 0x3BFEu:
            vm->cpu.ip = 0x3BFEu;
            pc = pr_cc_ae(&vm->cpu) ? 0x3C0Au : 0x3C00u; break;
        case 0x3C00u:
            vm->cpu.ip = 0x3C00u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3C03u; break;
        case 0x3C03u:
            vm->cpu.ip = 0x3C03u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3C08u; break;
        case 0x3C08u:
            vm->cpu.ip = 0x3C08u;
            pc = 0x3C13u; break;
        case 0x3C0Au:
            vm->cpu.ip = 0x3C0Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3C0Du; break;
        case 0x3C0Du:
            vm->cpu.ip = 0x3C0Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BDu), (uint8_t)(0x00u));
            pc = 0x3C13u; break;
        case 0x3C13u:
            vm->cpu.ip = 0x3C13u;
            pc = 0x3C57u; break;
        case 0x3C15u:
            vm->cpu.ip = 0x3C15u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x3C17u; break;
        case 0x3C17u:
            vm->cpu.ip = 0x3C17u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3C3Au : 0x3C19u; break;
        case 0x3C19u:
            vm->cpu.ip = 0x3C19u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x3C1Du; break;
        case 0x3C1Du:
            vm->cpu.ip = 0x3C1Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint16_t)(vm->cpu.di));
            pc = 0x3C20u; break;
        case 0x3C20u:
            vm->cpu.ip = 0x3C20u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint16_t)(vm->cpu.es));
            pc = 0x3C23u; break;
        case 0x3C23u:
            vm->cpu.ip = 0x3C23u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x3C26u; break;
        case 0x3C26u:
            vm->cpu.ip = 0x3C26u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BDu))));
            pc = 0x3C2Bu; break;
        case 0x3C2Bu:
            vm->cpu.ip = 0x3C2Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3C2Eu; break;
        case 0x3C2Eu:
            vm->cpu.ip = 0x3C2Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x3C31u; break;
        case 0x3C31u:
            vm->cpu.ip = 0x3C31u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3C34u; break;
        case 0x3C34u:
            vm->cpu.ip = 0x3C34u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3C38u; break;
        case 0x3C38u:
            vm->cpu.ip = 0x3C38u;
            pc = 0x3C57u; break;
        case 0x3C3Au:
            vm->cpu.ip = 0x3C3Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x3C3Cu; break;
        case 0x3C3Cu:
            vm->cpu.ip = 0x3C3Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x3C42u : 0x3C3Eu; break;
        case 0x3C3Eu:
            vm->cpu.ip = 0x3C3Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x3C40u; break;
        case 0x3C40u:
            vm->cpu.ip = 0x3C40u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3C57u : 0x3C42u; break;
        case 0x3C42u:
            vm->cpu.ip = 0x3C42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x3C45u; break;
        case 0x3C45u:
            vm->cpu.ip = 0x3C45u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3C48u; break;
        case 0x3C48u:
            vm->cpu.ip = 0x3C48u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3C4Du; break;
        case 0x3C4Du:
            vm->cpu.ip = 0x3C4Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x3C50u; break;
        case 0x3C50u:
            vm->cpu.ip = 0x3C50u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3C53u; break;
        case 0x3C53u:
            vm->cpu.ip = 0x3C53u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3C57u; break;
        case 0x3C57u:
            vm->cpu.ip = 0x3C57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3C59u; break;
        case 0x3C59u:
            vm->cpu.ip = 0x3C59u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3C5Au; break;
        case 0x3C5Au:
            vm->cpu.ip = 0x3C5Au;
            st = pr_vm_call_far(vm, 0x3C5Fu, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3C5Fu:
            vm->cpu.ip = 0x3C5Fu;
            pc = 0x3CFEu; break;
        case 0x3C62u:
            vm->cpu.ip = 0x3C62u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x57u);
            pc = 0x3C64u; break;
        case 0x3C64u:
            vm->cpu.ip = 0x3C64u;
            pc = pr_cc_e(&vm->cpu) ? 0x3C69u : 0x3C66u; break;
        case 0x3C66u:
            vm->cpu.ip = 0x3C66u;
            pc = 0x3CFEu; break;
        case 0x3C69u:
            vm->cpu.ip = 0x3C69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3C6Cu; break;
        case 0x3C6Cu:
            vm->cpu.ip = 0x3C6Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x3C6Eu; break;
        case 0x3C6Eu:
            vm->cpu.ip = 0x3C6Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3C90u : 0x3C70u; break;
        case 0x3C70u:
            vm->cpu.ip = 0x3C70u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3C73u; break;
        case 0x3C73u:
            vm->cpu.ip = 0x3C73u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3C79u; break;
        case 0x3C79u:
            vm->cpu.ip = 0x3C79u;
            pc = pr_cc_be(&vm->cpu) ? 0x3C85u : 0x3C7Bu; break;
        case 0x3C7Bu:
            vm->cpu.ip = 0x3C7Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3C7Eu; break;
        case 0x3C7Eu:
            vm->cpu.ip = 0x3C7Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3C83u; break;
        case 0x3C83u:
            vm->cpu.ip = 0x3C83u;
            pc = 0x3C8Eu; break;
        case 0x3C85u:
            vm->cpu.ip = 0x3C85u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3C88u; break;
        case 0x3C88u:
            vm->cpu.ip = 0x3C88u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BEu), (uint8_t)(0x1Fu));
            pc = 0x3C8Eu; break;
        case 0x3C8Eu:
            vm->cpu.ip = 0x3C8Eu;
            pc = 0x3CF6u; break;
        case 0x3C90u:
            vm->cpu.ip = 0x3C90u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x3C92u; break;
        case 0x3C92u:
            vm->cpu.ip = 0x3C92u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3CB4u : 0x3C94u; break;
        case 0x3C94u:
            vm->cpu.ip = 0x3C94u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3C97u; break;
        case 0x3C97u:
            vm->cpu.ip = 0x3C97u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Fu); }
            pc = 0x3C9Du; break;
        case 0x3C9Du:
            vm->cpu.ip = 0x3C9Du;
            pc = pr_cc_ae(&vm->cpu) ? 0x3CA9u : 0x3C9Fu; break;
        case 0x3C9Fu:
            vm->cpu.ip = 0x3C9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3CA2u; break;
        case 0x3CA2u:
            vm->cpu.ip = 0x3CA2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3CA7u; break;
        case 0x3CA7u:
            vm->cpu.ip = 0x3CA7u;
            pc = 0x3CB2u; break;
        case 0x3CA9u:
            vm->cpu.ip = 0x3CA9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3CACu; break;
        case 0x3CACu:
            vm->cpu.ip = 0x3CACu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BEu), (uint8_t)(0x00u));
            pc = 0x3CB2u; break;
        case 0x3CB2u:
            vm->cpu.ip = 0x3CB2u;
            pc = 0x3CF6u; break;
        case 0x3CB4u:
            vm->cpu.ip = 0x3CB4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x3CB6u; break;
        case 0x3CB6u:
            vm->cpu.ip = 0x3CB6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3CD9u : 0x3CB8u; break;
        case 0x3CB8u:
            vm->cpu.ip = 0x3CB8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x3CBCu; break;
        case 0x3CBCu:
            vm->cpu.ip = 0x3CBCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint16_t)(vm->cpu.di));
            pc = 0x3CBFu; break;
        case 0x3CBFu:
            vm->cpu.ip = 0x3CBFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint16_t)(vm->cpu.es));
            pc = 0x3CC2u; break;
        case 0x3CC2u:
            vm->cpu.ip = 0x3CC2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x3CC5u; break;
        case 0x3CC5u:
            vm->cpu.ip = 0x3CC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BEu))));
            pc = 0x3CCAu; break;
        case 0x3CCAu:
            vm->cpu.ip = 0x3CCAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3CCDu; break;
        case 0x3CCDu:
            vm->cpu.ip = 0x3CCDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x3CD0u; break;
        case 0x3CD0u:
            vm->cpu.ip = 0x3CD0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3CD3u; break;
        case 0x3CD3u:
            vm->cpu.ip = 0x3CD3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3CD7u; break;
        case 0x3CD7u:
            vm->cpu.ip = 0x3CD7u;
            pc = 0x3CF6u; break;
        case 0x3CD9u:
            vm->cpu.ip = 0x3CD9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x3CDBu; break;
        case 0x3CDBu:
            vm->cpu.ip = 0x3CDBu;
            pc = pr_cc_e(&vm->cpu) ? 0x3CE1u : 0x3CDDu; break;
        case 0x3CDDu:
            vm->cpu.ip = 0x3CDDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x3CDFu; break;
        case 0x3CDFu:
            vm->cpu.ip = 0x3CDFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3CF6u : 0x3CE1u; break;
        case 0x3CE1u:
            vm->cpu.ip = 0x3CE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x3CE4u; break;
        case 0x3CE4u:
            vm->cpu.ip = 0x3CE4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3CE7u; break;
        case 0x3CE7u:
            vm->cpu.ip = 0x3CE7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3CECu; break;
        case 0x3CECu:
            vm->cpu.ip = 0x3CECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x3CEFu; break;
        case 0x3CEFu:
            vm->cpu.ip = 0x3CEFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3CF2u; break;
        case 0x3CF2u:
            vm->cpu.ip = 0x3CF2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3CF6u; break;
        case 0x3CF6u:
            vm->cpu.ip = 0x3CF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3CF8u; break;
        case 0x3CF8u:
            vm->cpu.ip = 0x3CF8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3CF9u; break;
        case 0x3CF9u:
            vm->cpu.ip = 0x3CF9u;
            st = pr_vm_call_far(vm, 0x3CFEu, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3CFEu:
            vm->cpu.ip = 0x3CFEu;
            pc = 0x3E27u; break;
        case 0x3D01u:
            vm->cpu.ip = 0x3D01u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x3D03u; break;
        case 0x3D03u:
            vm->cpu.ip = 0x3D03u;
            pc = pr_cc_e(&vm->cpu) ? 0x3D08u : 0x3D05u; break;
        case 0x3D05u:
            vm->cpu.ip = 0x3D05u;
            pc = 0x3E27u; break;
        case 0x3D08u:
            vm->cpu.ip = 0x3D08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x3D0Bu; break;
        case 0x3D0Bu:
            vm->cpu.ip = 0x3D0Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D0Du; break;
        case 0x3D0Du:
            vm->cpu.ip = 0x3D0Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3D10u; break;
        case 0x3D10u:
            vm->cpu.ip = 0x3D10u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x3D12u; break;
        case 0x3D12u:
            vm->cpu.ip = 0x3D12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x3D17u; break;
        case 0x3D17u:
            vm->cpu.ip = 0x3D17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x3D19u; break;
        case 0x3D19u:
            vm->cpu.ip = 0x3D19u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3D1Cu; break;
        case 0x3D1Cu:
            vm->cpu.ip = 0x3D1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x3D1Fu; break;
        case 0x3D1Fu:
            vm->cpu.ip = 0x3D1Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D21u; break;
        case 0x3D21u:
            vm->cpu.ip = 0x3D21u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3D24u; break;
        case 0x3D24u:
            vm->cpu.ip = 0x3D24u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x3D26u; break;
        case 0x3D26u:
            vm->cpu.ip = 0x3D26u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x3D2Bu; break;
        case 0x3D2Bu:
            vm->cpu.ip = 0x3D2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0xF0u)));
            pc = 0x3D2Du; break;
        case 0x3D2Du:
            vm->cpu.ip = 0x3D2Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D2Fu; break;
        case 0x3D2Fu:
            vm->cpu.ip = 0x3D2Fu;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x3D32u; break;
        case 0x3D32u:
            vm->cpu.ip = 0x3D32u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x3D34u; break;
        case 0x3D34u:
            vm->cpu.ip = 0x3D34u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3D37u; break;
        case 0x3D37u:
            vm->cpu.ip = 0x3D37u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3D3Au; break;
        case 0x3D3Au:
            vm->cpu.ip = 0x3D3Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x3D3Cu; break;
        case 0x3D3Cu:
            vm->cpu.ip = 0x3D3Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3D8Du : 0x3D3Eu; break;
        case 0x3D3Eu:
            vm->cpu.ip = 0x3D3Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3D42u; break;
        case 0x3D42u:
            vm->cpu.ip = 0x3D42u;
            pc = pr_cc_e(&vm->cpu) ? 0x3D56u : 0x3D44u; break;
        case 0x3D44u:
            vm->cpu.ip = 0x3D44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x3D47u; break;
        case 0x3D47u:
            vm->cpu.ip = 0x3D47u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D49u; break;
        case 0x3D49u:
            vm->cpu.ip = 0x3D49u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x3D4Au; break;
        case 0x3D4Au:
            vm->cpu.ip = 0x3D4Au;
            pr_vm_cwd(vm);
            pc = 0x3D4Bu; break;
        case 0x3D4Bu:
            vm->cpu.ip = 0x3D4Bu;
            vm->cpu.cx = (uint16_t)(0x0010u);
            pc = 0x3D4Eu; break;
        case 0x3D4Eu:
            vm->cpu.ip = 0x3D4Eu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x3D50u; break;
        case 0x3D50u:
            vm->cpu.ip = 0x3D50u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x3D51u; break;
        case 0x3D51u:
            vm->cpu.ip = 0x3D51u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3D54u; break;
        case 0x3D54u:
            vm->cpu.ip = 0x3D54u;
            pc = 0x3D66u; break;
        case 0x3D56u:
            vm->cpu.ip = 0x3D56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x3D59u; break;
        case 0x3D59u:
            vm->cpu.ip = 0x3D59u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D5Bu; break;
        case 0x3D5Bu:
            vm->cpu.ip = 0x3D5Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x3D5Cu; break;
        case 0x3D5Cu:
            vm->cpu.ip = 0x3D5Cu;
            pr_vm_cwd(vm);
            pc = 0x3D5Du; break;
        case 0x3D5Du:
            vm->cpu.ip = 0x3D5Du;
            vm->cpu.cx = (uint16_t)(0x0010u);
            pc = 0x3D60u; break;
        case 0x3D60u:
            vm->cpu.ip = 0x3D60u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x3D62u; break;
        case 0x3D62u:
            vm->cpu.ip = 0x3D62u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x3D63u; break;
        case 0x3D63u:
            vm->cpu.ip = 0x3D63u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3D66u; break;
        case 0x3D66u:
            vm->cpu.ip = 0x3D66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x3D69u; break;
        case 0x3D69u:
            vm->cpu.ip = 0x3D69u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D6Bu; break;
        case 0x3D6Bu:
            vm->cpu.ip = 0x3D6Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3D6Du; break;
        case 0x3D6Du:
            vm->cpu.ip = 0x3D6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x3D70u; break;
        case 0x3D70u:
            vm->cpu.ip = 0x3D70u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D72u; break;
        case 0x3D72u:
            vm->cpu.ip = 0x3D72u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x3D75u; break;
        case 0x3D75u:
            vm->cpu.ip = 0x3D75u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x3D77u; break;
        case 0x3D77u:
            vm->cpu.ip = 0x3D77u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x3D79u; break;
        case 0x3D79u:
            vm->cpu.ip = 0x3D79u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3D7Bu; break;
        case 0x3D7Bu:
            vm->cpu.ip = 0x3D7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x3D7Eu; break;
        case 0x3D7Eu:
            vm->cpu.ip = 0x3D7Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D80u; break;
        case 0x3D80u:
            vm->cpu.ip = 0x3D80u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3D83u; break;
        case 0x3D83u:
            vm->cpu.ip = 0x3D83u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x3D85u; break;
        case 0x3D85u:
            vm->cpu.ip = 0x3D85u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x3D8Au; break;
        case 0x3D8Au:
            vm->cpu.ip = 0x3D8Au;
            pc = 0x3E27u; break;
        case 0x3D8Du:
            vm->cpu.ip = 0x3D8Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x3D8Fu; break;
        case 0x3D8Fu:
            vm->cpu.ip = 0x3D8Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3DD7u : 0x3D91u; break;
        case 0x3D91u:
            vm->cpu.ip = 0x3D91u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3D95u; break;
        case 0x3D95u:
            vm->cpu.ip = 0x3D95u;
            pc = pr_cc_e(&vm->cpu) ? 0x3DA5u : 0x3D97u; break;
        case 0x3D97u:
            vm->cpu.ip = 0x3D97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x3D9Au; break;
        case 0x3D9Au:
            vm->cpu.ip = 0x3D9Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3D9Cu; break;
        case 0x3D9Cu:
            vm->cpu.ip = 0x3D9Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x3D9Du; break;
        case 0x3D9Du:
            vm->cpu.ip = 0x3D9Du;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x000Fu));
            pc = 0x3DA0u; break;
        case 0x3DA0u:
            vm->cpu.ip = 0x3DA0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3DA3u; break;
        case 0x3DA3u:
            vm->cpu.ip = 0x3DA3u;
            pc = 0x3DB1u; break;
        case 0x3DA5u:
            vm->cpu.ip = 0x3DA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x3DA8u; break;
        case 0x3DA8u:
            vm->cpu.ip = 0x3DA8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3DAAu; break;
        case 0x3DAAu:
            vm->cpu.ip = 0x3DAAu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x3DABu; break;
        case 0x3DABu:
            vm->cpu.ip = 0x3DABu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x000Fu));
            pc = 0x3DAEu; break;
        case 0x3DAEu:
            vm->cpu.ip = 0x3DAEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3DB1u; break;
        case 0x3DB1u:
            vm->cpu.ip = 0x3DB1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x3DB4u; break;
        case 0x3DB4u:
            vm->cpu.ip = 0x3DB4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3DB6u; break;
        case 0x3DB6u:
            vm->cpu.ip = 0x3DB6u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3DB8u; break;
        case 0x3DB8u:
            vm->cpu.ip = 0x3DB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x3DBBu; break;
        case 0x3DBBu:
            vm->cpu.ip = 0x3DBBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3DBDu; break;
        case 0x3DBDu:
            vm->cpu.ip = 0x3DBDu;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x3DC0u; break;
        case 0x3DC0u:
            vm->cpu.ip = 0x3DC0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x3DC2u; break;
        case 0x3DC2u:
            vm->cpu.ip = 0x3DC2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x3DC4u; break;
        case 0x3DC4u:
            vm->cpu.ip = 0x3DC4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3DC6u; break;
        case 0x3DC6u:
            vm->cpu.ip = 0x3DC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x3DC9u; break;
        case 0x3DC9u:
            vm->cpu.ip = 0x3DC9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3DCBu; break;
        case 0x3DCBu:
            vm->cpu.ip = 0x3DCBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3DCEu; break;
        case 0x3DCEu:
            vm->cpu.ip = 0x3DCEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x3DD0u; break;
        case 0x3DD0u:
            vm->cpu.ip = 0x3DD0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x3DD5u; break;
        case 0x3DD5u:
            vm->cpu.ip = 0x3DD5u;
            pc = 0x3E27u; break;
        case 0x3DD7u:
            vm->cpu.ip = 0x3DD7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x3DD9u; break;
        case 0x3DD9u:
            vm->cpu.ip = 0x3DD9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3DFEu : 0x3DDBu; break;
        case 0x3DDBu:
            vm->cpu.ip = 0x3DDBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3DDEu; break;
        case 0x3DDEu:
            vm->cpu.ip = 0x3DDEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x00C1u));
            pc = 0x3DE2u; break;
        case 0x3DE2u:
            vm->cpu.ip = 0x3DE2u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3DE3u; break;
        case 0x3DE3u:
            vm->cpu.ip = 0x3DE3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3DE4u; break;
        case 0x3DE4u:
            vm->cpu.ip = 0x3DE4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x3DE7u; break;
        case 0x3DE7u:
            vm->cpu.ip = 0x3DE7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3DE8u; break;
        case 0x3DE8u:
            vm->cpu.ip = 0x3DE8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3DE9u; break;
        case 0x3DE9u:
            vm->cpu.ip = 0x3DE9u;
            vm->cpu.ax = (uint16_t)(0x0006u);
            pc = 0x3DECu; break;
        case 0x3DECu:
            vm->cpu.ip = 0x3DECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3DEDu; break;
        case 0x3DEDu:
            vm->cpu.ip = 0x3DEDu;
            st = pr_vm_call_far(vm, 0x3DF2u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3DF2u:
            vm->cpu.ip = 0x3DF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x3DF5u; break;
        case 0x3DF5u:
            vm->cpu.ip = 0x3DF5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3DF8u; break;
        case 0x3DF8u:
            vm->cpu.ip = 0x3DF8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3DFCu; break;
        case 0x3DFCu:
            vm->cpu.ip = 0x3DFCu;
            pc = 0x3E27u; break;
        case 0x3DFEu:
            vm->cpu.ip = 0x3DFEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x3E00u; break;
        case 0x3E00u:
            vm->cpu.ip = 0x3E00u;
            pc = pr_cc_e(&vm->cpu) ? 0x3E06u : 0x3E02u; break;
        case 0x3E02u:
            vm->cpu.ip = 0x3E02u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x3E04u; break;
        case 0x3E04u:
            vm->cpu.ip = 0x3E04u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3E27u : 0x3E06u; break;
        case 0x3E06u:
            vm->cpu.ip = 0x3E06u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x3E09u; break;
        case 0x3E09u:
            vm->cpu.ip = 0x3E09u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3E0Au; break;
        case 0x3E0Au:
            vm->cpu.ip = 0x3E0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3E0Bu; break;
        case 0x3E0Bu:
            vm->cpu.ip = 0x3E0Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3E0Eu; break;
        case 0x3E0Eu:
            vm->cpu.ip = 0x3E0Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x00C1u));
            pc = 0x3E12u; break;
        case 0x3E12u:
            vm->cpu.ip = 0x3E12u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3E13u; break;
        case 0x3E13u:
            vm->cpu.ip = 0x3E13u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3E14u; break;
        case 0x3E14u:
            vm->cpu.ip = 0x3E14u;
            vm->cpu.ax = (uint16_t)(0x0006u);
            pc = 0x3E17u; break;
        case 0x3E17u:
            vm->cpu.ip = 0x3E17u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E18u; break;
        case 0x3E18u:
            vm->cpu.ip = 0x3E18u;
            st = pr_vm_call_far(vm, 0x3E1Du, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3E1Du:
            vm->cpu.ip = 0x3E1Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x3E20u; break;
        case 0x3E20u:
            vm->cpu.ip = 0x3E20u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3E23u; break;
        case 0x3E23u:
            vm->cpu.ip = 0x3E23u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x3E27u; break;
        case 0x3E27u:
            vm->cpu.ip = 0x3E27u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3E2Au; break;
        case 0x3E2Au:
            vm->cpu.ip = 0x3E2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x3E2Fu; break;
        case 0x3E2Fu:
            vm->cpu.ip = 0x3E2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E30u; break;
        case 0x3E30u:
            vm->cpu.ip = 0x3E30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x3E32u; break;
        case 0x3E32u:
            vm->cpu.ip = 0x3E32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E33u; break;
        case 0x3E33u:
            vm->cpu.ip = 0x3E33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3E35u; break;
        case 0x3E35u:
            vm->cpu.ip = 0x3E35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E36u; break;
        case 0x3E36u:
            vm->cpu.ip = 0x3E36u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3E37u; break;
        case 0x3E37u:
            vm->cpu.ip = 0x3E37u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3E38u; break;
        case 0x3E38u:
            vm->cpu.ip = 0x3E38u;
            st = pr_vm_call_near(vm, 0x3E3Bu, 0x35BEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3E3Bu:
            vm->cpu.ip = 0x3E3Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3E3Fu; break;
        case 0x3E3Fu:
            vm->cpu.ip = 0x3E3Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x3E44u : 0x3E41u; break;
        case 0x3E41u:
            vm->cpu.ip = 0x3E41u;
            pc = 0x3967u; break;
        case 0x3E44u:
            vm->cpu.ip = 0x3E44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3E47u; break;
        case 0x3E47u:
            vm->cpu.ip = 0x3E47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E48u; break;
        case 0x3E48u:
            vm->cpu.ip = 0x3E48u;
            vm->cpu.di = (uint16_t)(0x37F6u);
            pc = 0x3E4Bu; break;
        case 0x3E4Bu:
            vm->cpu.ip = 0x3E4Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3E4Cu; break;
        case 0x3E4Cu:
            vm->cpu.ip = 0x3E4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3E4Du; break;
        case 0x3E4Du:
            vm->cpu.ip = 0x3E4Du;
            st = pr_vm_call_far(vm, 0x3E52u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3E52u:
            vm->cpu.ip = 0x3E52u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3E57u : 0x3E54u; break;
        case 0x3E54u:
            vm->cpu.ip = 0x3E54u;
            pc = 0x3967u; break;
        case 0x3E57u:
            vm->cpu.ip = 0x3E57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x3E5Au; break;
        case 0x3E5Au:
            vm->cpu.ip = 0x3E5Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3E5Du; break;
        case 0x3E5Du:
            vm->cpu.ip = 0x3E5Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3E62u; break;
        case 0x3E62u:
            vm->cpu.ip = 0x3E62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x3E65u; break;
        case 0x3E65u:
            vm->cpu.ip = 0x3E65u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3E68u; break;
        case 0x3E68u:
            vm->cpu.ip = 0x3E68u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3E6Du; break;
        case 0x3E6Du:
            vm->cpu.ip = 0x3E6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x3E70u; break;
        case 0x3E70u:
            vm->cpu.ip = 0x3E70u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3E73u; break;
        case 0x3E73u:
            vm->cpu.ip = 0x3E73u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3E78u; break;
        case 0x3E78u:
            vm->cpu.ip = 0x3E78u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x3E7Bu; break;
        case 0x3E7Bu:
            vm->cpu.ip = 0x3E7Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3E7Cu; break;
        case 0x3E7Cu:
            vm->cpu.ip = 0x3E7Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3E7Du; break;
        case 0x3E7Du:
            vm->cpu.ip = 0x3E7Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3E80u; break;
        case 0x3E80u:
            vm->cpu.ip = 0x3E80u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x00C1u));
            pc = 0x3E84u; break;
        case 0x3E84u:
            vm->cpu.ip = 0x3E84u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3E85u; break;
        case 0x3E85u:
            vm->cpu.ip = 0x3E85u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3E86u; break;
        case 0x3E86u:
            vm->cpu.ip = 0x3E86u;
            vm->cpu.ax = (uint16_t)(0x0006u);
            pc = 0x3E89u; break;
        case 0x3E89u:
            vm->cpu.ip = 0x3E89u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E8Au; break;
        case 0x3E8Au:
            vm->cpu.ip = 0x3E8Au;
            st = pr_vm_call_far(vm, 0x3E8Fu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3E8Fu:
            vm->cpu.ip = 0x3E8Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3E92u; break;
        case 0x3E92u:
            vm->cpu.ip = 0x3E92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x3E97u; break;
        case 0x3E97u:
            vm->cpu.ip = 0x3E97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E98u; break;
        case 0x3E98u:
            vm->cpu.ip = 0x3E98u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x3E9Au; break;
        case 0x3E9Au:
            vm->cpu.ip = 0x3E9Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E9Bu; break;
        case 0x3E9Bu:
            vm->cpu.ip = 0x3E9Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3E9Du; break;
        case 0x3E9Du:
            vm->cpu.ip = 0x3E9Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3E9Eu; break;
        case 0x3E9Eu:
            vm->cpu.ip = 0x3E9Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3E9Fu; break;
        case 0x3E9Fu:
            vm->cpu.ip = 0x3E9Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3EA0u; break;
        case 0x3EA0u:
            vm->cpu.ip = 0x3EA0u;
            st = pr_vm_call_near(vm, 0x3EA3u, 0x35BEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EA3u:
            vm->cpu.ip = 0x3EA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x3EA5u; break;
        case 0x3EA5u:
            vm->cpu.ip = 0x3EA5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EA6u; break;
        case 0x3EA6u:
            vm->cpu.ip = 0x3EA6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x3EA9u; break;
        case 0x3EA9u:
            vm->cpu.ip = 0x3EA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x3EAEu; break;
        case 0x3EAEu:
            vm->cpu.ip = 0x3EAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EAFu; break;
        case 0x3EAFu:
            vm->cpu.ip = 0x3EAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3EB1u; break;
        case 0x3EB1u:
            vm->cpu.ip = 0x3EB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EB2u; break;
        case 0x3EB2u:
            vm->cpu.ip = 0x3EB2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3EB3u; break;
        case 0x3EB3u:
            vm->cpu.ip = 0x3EB3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3EB4u; break;
        case 0x3EB4u:
            vm->cpu.ip = 0x3EB4u;
            st = pr_vm_call_near(vm, 0x3EB7u, 0x35BEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EB7u:
            vm->cpu.ip = 0x3EB7u;
            st = pr_vm_call_far(vm, 0x3EBCu, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EBCu:
            vm->cpu.ip = 0x3EBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x3EBEu; break;
        case 0x3EBEu:
            vm->cpu.ip = 0x3EBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EBFu; break;
        case 0x3EBFu:
            vm->cpu.ip = 0x3EBFu;
            st = pr_vm_call_far(vm, 0x3EC4u, 0x03E9u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EC4u:
            vm->cpu.ip = 0x3EC4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3EC9u; break;
        case 0x3EC9u:
            vm->cpu.ip = 0x3EC9u;
            pc = pr_cc_be(&vm->cpu) ? 0x3EFFu : 0x3ECBu; break;
        case 0x3ECBu:
            vm->cpu.ip = 0x3ECBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE0u));
            pc = 0x3ECEu; break;
        case 0x3ECEu:
            vm->cpu.ip = 0x3ECEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3ECFu; break;
        case 0x3ECFu:
            vm->cpu.ip = 0x3ECFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3ED0u; break;
        case 0x3ED0u:
            vm->cpu.ip = 0x3ED0u;
            vm->cpu.di = (uint16_t)(0x3816u);
            pc = 0x3ED3u; break;
        case 0x3ED3u:
            vm->cpu.ip = 0x3ED3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3ED4u; break;
        case 0x3ED4u:
            vm->cpu.ip = 0x3ED4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3ED5u; break;
        case 0x3ED5u:
            vm->cpu.ip = 0x3ED5u;
            st = pr_vm_call_far(vm, 0x3EDAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EDAu:
            vm->cpu.ip = 0x3EDAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3EDCu; break;
        case 0x3EDCu:
            vm->cpu.ip = 0x3EDCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EDDu; break;
        case 0x3EDDu:
            vm->cpu.ip = 0x3EDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x3EDFu; break;
        case 0x3EDFu:
            vm->cpu.ip = 0x3EDFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EE0u; break;
        case 0x3EE0u:
            vm->cpu.ip = 0x3EE0u;
            st = pr_vm_call_far(vm, 0x3EE5u, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EE5u:
            vm->cpu.ip = 0x3EE5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE0u));
            pc = 0x3EE8u; break;
        case 0x3EE8u:
            vm->cpu.ip = 0x3EE8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3EE9u; break;
        case 0x3EE9u:
            vm->cpu.ip = 0x3EE9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3EEAu; break;
        case 0x3EEAu:
            vm->cpu.ip = 0x3EEAu;
            vm->cpu.di = (uint16_t)(0x3816u);
            pc = 0x3EEDu; break;
        case 0x3EEDu:
            vm->cpu.ip = 0x3EEDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3EEEu; break;
        case 0x3EEEu:
            vm->cpu.ip = 0x3EEEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3EEFu; break;
        case 0x3EEFu:
            vm->cpu.ip = 0x3EEFu;
            st = pr_vm_call_far(vm, 0x3EF4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EF4u:
            vm->cpu.ip = 0x3EF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3EF6u; break;
        case 0x3EF6u:
            vm->cpu.ip = 0x3EF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EF7u; break;
        case 0x3EF7u:
            vm->cpu.ip = 0x3EF7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x3EF9u; break;
        case 0x3EF9u:
            vm->cpu.ip = 0x3EF9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3EFAu; break;
        case 0x3EFAu:
            vm->cpu.ip = 0x3EFAu;
            st = pr_vm_call_far(vm, 0x3EFFu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3EFFu:
            vm->cpu.ip = 0x3EFFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x3F02u; break;
        case 0x3F02u:
            vm->cpu.ip = 0x3F02u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3F03u; break;
        case 0x3F03u:
            vm->cpu.ip = 0x3F03u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3F04u; break;
        case 0x3F04u:
            vm->cpu.ip = 0x3F04u;
            vm->cpu.di = (uint16_t)(0x381Bu);
            pc = 0x3F07u; break;
        case 0x3F07u:
            vm->cpu.ip = 0x3F07u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3F08u; break;
        case 0x3F08u:
            vm->cpu.ip = 0x3F08u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3F09u; break;
        case 0x3F09u:
            vm->cpu.ip = 0x3F09u;
            st = pr_vm_call_far(vm, 0x3F0Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3F0Eu:
            vm->cpu.ip = 0x3F0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x3F10u; break;
        case 0x3F10u:
            vm->cpu.ip = 0x3F10u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3F11u; break;
        case 0x3F11u:
            vm->cpu.ip = 0x3F11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3F13u; break;
        case 0x3F13u:
            vm->cpu.ip = 0x3F13u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3F14u; break;
        case 0x3F14u:
            vm->cpu.ip = 0x3F14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x3F16u; break;
        case 0x3F16u:
            vm->cpu.ip = 0x3F16u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3F17u; break;
        case 0x3F17u:
            vm->cpu.ip = 0x3F17u;
            st = pr_vm_call_far(vm, 0x3F1Cu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3F1Cu:
            vm->cpu.ip = 0x3F1Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3F1Fu; break;
        case 0x3F1Fu:
            vm->cpu.ip = 0x3F1Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x3F23u; break;
        case 0x3F23u:
            vm->cpu.ip = 0x3F23u;
            pc = pr_cc_e(&vm->cpu) ? 0x3F28u : 0x3F25u; break;
        case 0x3F25u:
            vm->cpu.ip = 0x3F25u;
            pc = 0x385Fu; break;
        case 0x3F28u:
            vm->cpu.ip = 0x3F28u;
            st = pr_vm_call_far(vm, 0x3F2Du, 0x03E0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3F2Du:
            vm->cpu.ip = 0x3F2Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3F2Fu; break;
        case 0x3F2Fu:
            vm->cpu.ip = 0x3F2Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3F30u; break;
        case 0x3F30u:
            vm->cpu.ip = 0x3F30u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_382d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006c_382d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
