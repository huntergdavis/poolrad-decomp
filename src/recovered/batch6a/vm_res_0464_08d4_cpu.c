#include "poolrad/recovered/batch6a_vm.h"

/* RES_0464_08D4: canonical_seg=0x0464 entry=0x08D4 reachable_end=0x0D71 (1181 code B, 1181 bound B) */
pr_vm_status pr_vm_body_res_0464_08d4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x08D4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x08D4u:
            vm->cpu.ip = 0x08D4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Au));
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pc = pr_cc_be(&vm->cpu) ? 0x08F0u : 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x08E6u; break;
        case 0x08E6u:
            vm->cpu.ip = 0x08E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u)));
            pc = 0x08EAu; break;
        case 0x08EAu:
            vm->cpu.ip = 0x08EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u))));
            pc = 0x08EEu; break;
        case 0x08EEu:
            vm->cpu.ip = 0x08EEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x08F4u : 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08F2u; break;
        case 0x08F2u:
            vm->cpu.ip = 0x08F2u;
            pc = 0x08F6u; break;
        case 0x08F4u:
            vm->cpu.ip = 0x08F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08F6u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08F9u; break;
        case 0x08F9u:
            vm->cpu.ip = 0x08F9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x08FCu; break;
        case 0x08FCu:
            vm->cpu.ip = 0x08FCu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x08FEu; break;
        case 0x08FEu:
            vm->cpu.ip = 0x08FEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0900u; break;
        case 0x0900u:
            vm->cpu.ip = 0x0900u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0909u; break;
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x090Du; break;
        case 0x090Du:
            vm->cpu.ip = 0x090Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0913u; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0917u; break;
        case 0x0917u:
            vm->cpu.ip = 0x0917u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x091Au; break;
        case 0x091Au:
            vm->cpu.ip = 0x091Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x091Du; break;
        case 0x091Du:
            vm->cpu.ip = 0x091Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0920u; break;
        case 0x0920u:
            vm->cpu.ip = 0x0920u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0923u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0929u; break;
        case 0x0929u:
            vm->cpu.ip = 0x0929u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0930u; break;
        case 0x0930u:
            vm->cpu.ip = 0x0930u;
            pr_vm_cwd(vm);
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0935u; break;
        case 0x0935u:
            vm->cpu.ip = 0x0935u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x093Cu; break;
        case 0x093Cu:
            vm->cpu.ip = 0x093Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0944u; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0946u; break;
        case 0x0946u:
            vm->cpu.ip = 0x0946u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0949u; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x094Cu; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0957u : 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            pc = pr_cc_e(&vm->cpu) ? 0x0957u : 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            pc = 0x0B74u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x095Cu; break;
        case 0x095Cu:
            vm->cpu.ip = 0x095Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x099Bu : 0x095Eu; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0963u; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0966u; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0969u; break;
        case 0x0969u:
            vm->cpu.ip = 0x0969u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0972u; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0975u; break;
        case 0x0975u:
            vm->cpu.ip = 0x0975u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0977u; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x097Du; break;
        case 0x097Du:
            vm->cpu.ip = 0x097Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x097Fu; break;
        case 0x097Fu:
            vm->cpu.ip = 0x097Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0982u; break;
        case 0x0982u:
            vm->cpu.ip = 0x0982u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0987u; break;
        case 0x0987u:
            vm->cpu.ip = 0x0987u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x098Au; break;
        case 0x098Au:
            vm->cpu.ip = 0x098Au;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x098Eu; break;
        case 0x098Eu:
            vm->cpu.ip = 0x098Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0991u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0994u; break;
        case 0x0994u:
            vm->cpu.ip = 0x0994u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0996u; break;
        case 0x0996u:
            vm->cpu.ip = 0x0996u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0999u; break;
        case 0x0999u:
            vm->cpu.ip = 0x0999u;
            pc = 0x09E0u; break;
        case 0x099Bu:
            vm->cpu.ip = 0x099Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x099Eu; break;
        case 0x099Eu:
            vm->cpu.ip = 0x099Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09A0u; break;
        case 0x09A0u:
            vm->cpu.ip = 0x09A0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09A2u; break;
        case 0x09A2u:
            vm->cpu.ip = 0x09A2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(vm->cpu.ax));
            pc = 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x09A8u; break;
        case 0x09A8u:
            vm->cpu.ip = 0x09A8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x09ACu; break;
        case 0x09ACu:
            vm->cpu.ip = 0x09ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09AEu; break;
        case 0x09AEu:
            vm->cpu.ip = 0x09AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09B0u; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x09B3u; break;
        case 0x09B3u:
            vm->cpu.ip = 0x09B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x09B6u; break;
        case 0x09B6u:
            vm->cpu.ip = 0x09B6u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09B8u; break;
        case 0x09B8u:
            vm->cpu.ip = 0x09B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x09BDu; break;
        case 0x09BDu:
            vm->cpu.ip = 0x09BDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x09C0u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09C2u; break;
        case 0x09C2u:
            vm->cpu.ip = 0x09C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x09C7u; break;
        case 0x09C7u:
            vm->cpu.ip = 0x09C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x09CAu; break;
        case 0x09CAu:
            vm->cpu.ip = 0x09CAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09CCu; break;
        case 0x09CCu:
            vm->cpu.ip = 0x09CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x09CFu; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x09D3u; break;
        case 0x09D3u:
            vm->cpu.ip = 0x09D3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x09D6u; break;
        case 0x09D6u:
            vm->cpu.ip = 0x09D6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x09D9u; break;
        case 0x09D9u:
            vm->cpu.ip = 0x09D9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09DBu; break;
        case 0x09DBu:
            vm->cpu.ip = 0x09DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x09DDu; break;
        case 0x09DDu:
            vm->cpu.ip = 0x09DDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x09E0u; break;
        case 0x09E0u:
            vm->cpu.ip = 0x09E0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09E9u : 0x09E6u; break;
        case 0x09E6u:
            vm->cpu.ip = 0x09E6u;
            pc = 0x0AC5u; break;
        case 0x09E9u:
            vm->cpu.ip = 0x09E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x09F1u; break;
        case 0x09F1u:
            vm->cpu.ip = 0x09F1u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            pc = pr_cc_be(&vm->cpu) ? 0x09F9u : 0x09F6u; break;
        case 0x09F6u:
            vm->cpu.ip = 0x09F6u;
            pc = 0x0AC2u; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x09FCu; break;
        case 0x09FCu:
            vm->cpu.ip = 0x09FCu;
            pc = 0x0A01u; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0A0Fu; break;
        case 0x0A0Fu:
            vm->cpu.ip = 0x0A0Fu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0A12u; break;
        case 0x0A12u:
            vm->cpu.ip = 0x0A12u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A14u; break;
        case 0x0A14u:
            vm->cpu.ip = 0x0A14u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0A1Bu; break;
        case 0x0A1Bu:
            vm->cpu.ip = 0x0A1Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x0A35u : 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A25u; break;
        case 0x0A25u:
            vm->cpu.ip = 0x0A25u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A29u; break;
        case 0x0A29u:
            vm->cpu.ip = 0x0A29u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0A2Cu; break;
        case 0x0A2Cu:
            vm->cpu.ip = 0x0A2Cu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0A2Fu; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A31u; break;
        case 0x0A31u:
            vm->cpu.ip = 0x0A31u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A35u; break;
        case 0x0A35u:
            vm->cpu.ip = 0x0A35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0A38u; break;
        case 0x0A38u:
            vm->cpu.ip = 0x0A38u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A3Du; break;
        case 0x0A3Du:
            vm->cpu.ip = 0x0A3Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x0A40u; break;
        case 0x0A40u:
            vm->cpu.ip = 0x0A40u;
            pc = pr_cc_g(&vm->cpu) ? 0x0A92u : 0x0A42u; break;
        case 0x0A42u:
            vm->cpu.ip = 0x0A42u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x70C7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            pc = 0x0A4Bu; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x70C7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A4Eu; break;
        case 0x0A4Eu:
            vm->cpu.ip = 0x0A4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A51u; break;
        case 0x0A51u:
            vm->cpu.ip = 0x0A51u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A53u; break;
        case 0x0A53u:
            vm->cpu.ip = 0x0A53u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x0A57u; break;
        case 0x0A57u:
            vm->cpu.ip = 0x0A57u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0A5Au; break;
        case 0x0A5Au:
            vm->cpu.ip = 0x0A5Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u)));
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A63u; break;
        case 0x0A63u:
            vm->cpu.ip = 0x0A63u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0A66u; break;
        case 0x0A66u:
            vm->cpu.ip = 0x0A66u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0A69u; break;
        case 0x0A69u:
            vm->cpu.ip = 0x0A69u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A6Cu; break;
        case 0x0A6Cu:
            vm->cpu.ip = 0x0A6Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x0A72u; break;
        case 0x0A72u:
            vm->cpu.ip = 0x0A72u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu))));
            pc = 0x0A74u; break;
        case 0x0A74u:
            vm->cpu.ip = 0x0A74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_cl(&vm->cpu))));
            pc = 0x0A76u; break;
        case 0x0A76u:
            vm->cpu.ip = 0x0A76u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A78u; break;
        case 0x0A78u:
            vm->cpu.ip = 0x0A78u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0A7Bu; break;
        case 0x0A7Bu:
            vm->cpu.ip = 0x0A7Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A7Eu; break;
        case 0x0A7Eu:
            vm->cpu.ip = 0x0A7Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A80u; break;
        case 0x0A80u:
            vm->cpu.ip = 0x0A80u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0A84u; break;
        case 0x0A84u:
            vm->cpu.ip = 0x0A84u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0A87u; break;
        case 0x0A87u:
            vm->cpu.ip = 0x0A87u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0A8Au; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x70C7u))));
            pc = 0x0A8Du; break;
        case 0x0A8Du:
            vm->cpu.ip = 0x0A8Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x0A90u; break;
        case 0x0A90u:
            vm->cpu.ip = 0x0A90u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A47u : 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0A95u; break;
        case 0x0A95u:
            vm->cpu.ip = 0x0A95u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0A96u; break;
        case 0x0A96u:
            vm->cpu.ip = 0x0A96u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0A99u; break;
        case 0x0A99u:
            vm->cpu.ip = 0x0A99u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A9Bu; break;
        case 0x0A9Bu:
            vm->cpu.ip = 0x0A9Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x0A9Fu; break;
        case 0x0A9Fu:
            vm->cpu.ip = 0x0A9Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x0AAEu : 0x0AA1u; break;
        case 0x0AA1u:
            vm->cpu.ip = 0x0AA1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0AA4u; break;
        case 0x0AA4u:
            vm->cpu.ip = 0x0AA4u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0AA5u; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0AA8u; break;
        case 0x0AA8u:
            vm->cpu.ip = 0x0AA8u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0AAAu; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AAEu; break;
        case 0x0AAEu:
            vm->cpu.ip = 0x0AAEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0AB4u; break;
        case 0x0AB4u:
            vm->cpu.ip = 0x0AB4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x0ABAu; break;
        case 0x0ABAu:
            vm->cpu.ip = 0x0ABAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x0ABDu; break;
        case 0x0ABDu:
            vm->cpu.ip = 0x0ABDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0AC2u : 0x0ABFu; break;
        case 0x0ABFu:
            vm->cpu.ip = 0x0ABFu;
            pc = 0x09FEu; break;
        case 0x0AC2u:
            vm->cpu.ip = 0x0AC2u;
            pc = 0x0B71u; break;
        case 0x0AC5u:
            vm->cpu.ip = 0x0AC5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0AC8u; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0ACBu; break;
        case 0x0ACBu:
            vm->cpu.ip = 0x0ACBu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x0AD0u; break;
        case 0x0AD0u:
            vm->cpu.ip = 0x0AD0u;
            pc = pr_cc_be(&vm->cpu) ? 0x0AD5u : 0x0AD2u; break;
        case 0x0AD2u:
            vm->cpu.ip = 0x0AD2u;
            pc = 0x0B71u; break;
        case 0x0AD5u:
            vm->cpu.ip = 0x0AD5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AD8u; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            pc = 0x0ADDu; break;
        case 0x0ADAu:
            vm->cpu.ip = 0x0ADAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0ADDu; break;
        case 0x0ADDu:
            vm->cpu.ip = 0x0ADDu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0AE0u; break;
        case 0x0AE0u:
            vm->cpu.ip = 0x0AE0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x0AE5u; break;
        case 0x0AE5u:
            vm->cpu.ip = 0x0AE5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0AE8u; break;
        case 0x0AE8u:
            vm->cpu.ip = 0x0AE8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0AEBu; break;
        case 0x0AEBu:
            vm->cpu.ip = 0x0AEBu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0AF0u; break;
        case 0x0AF0u:
            vm->cpu.ip = 0x0AF0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x0AF4u; break;
        case 0x0AF4u:
            vm->cpu.ip = 0x0AF4u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0AF7u; break;
        case 0x0AF7u:
            vm->cpu.ip = 0x0AF7u;
            pc = pr_cc_be(&vm->cpu) ? 0x0B11u : 0x0AF9u; break;
        case 0x0AF9u:
            vm->cpu.ip = 0x0AF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x0AFCu; break;
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0AFFu; break;
        case 0x0AFFu:
            vm->cpu.ip = 0x0AFFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B05u; break;
        case 0x0B05u:
            vm->cpu.ip = 0x0B05u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0B08u; break;
        case 0x0B08u:
            vm->cpu.ip = 0x0B08u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0B0Bu; break;
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B0Du; break;
        case 0x0B0Du:
            vm->cpu.ip = 0x0B0Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B11u; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0B19u; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x0B1Du; break;
        case 0x0B1Du:
            vm->cpu.ip = 0x0B1Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0B1Eu; break;
        case 0x0B1Eu:
            vm->cpu.ip = 0x0B1Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B1Fu; break;
        case 0x0B1Fu:
            vm->cpu.ip = 0x0B1Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0B22u; break;
        case 0x0B22u:
            vm->cpu.ip = 0x0B22u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B25u; break;
        case 0x0B25u:
            vm->cpu.ip = 0x0B25u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x0B2Bu; break;
        case 0x0B2Bu:
            vm->cpu.ip = 0x0B2Bu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0B2Cu; break;
        case 0x0B2Cu:
            vm->cpu.ip = 0x0B2Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0B30u; break;
        case 0x0B30u:
            vm->cpu.ip = 0x0B30u;
            st = pr_vm_call_far(vm, 0x0B35u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B35u:
            vm->cpu.ip = 0x0B35u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0B3Bu; break;
        case 0x0B3Bu:
            vm->cpu.ip = 0x0B3Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0B3Eu; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0B41u; break;
        case 0x0B41u:
            vm->cpu.ip = 0x0B41u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0B44u; break;
        case 0x0B44u:
            vm->cpu.ip = 0x0B44u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0B45u; break;
        case 0x0B45u:
            vm->cpu.ip = 0x0B45u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0B48u; break;
        case 0x0B48u:
            vm->cpu.ip = 0x0B48u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B4Au; break;
        case 0x0B4Au:
            vm->cpu.ip = 0x0B4Au;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x0B4Eu; break;
        case 0x0B4Eu:
            vm->cpu.ip = 0x0B4Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0B5Du : 0x0B50u; break;
        case 0x0B50u:
            vm->cpu.ip = 0x0B50u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0B53u; break;
        case 0x0B53u:
            vm->cpu.ip = 0x0B53u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0B57u; break;
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B59u; break;
        case 0x0B59u:
            vm->cpu.ip = 0x0B59u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B5Du; break;
        case 0x0B5Du:
            vm->cpu.ip = 0x0B5Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0B60u; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0B63u; break;
        case 0x0B63u:
            vm->cpu.ip = 0x0B63u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0B66u; break;
        case 0x0B66u:
            vm->cpu.ip = 0x0B66u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x0B69u; break;
        case 0x0B69u:
            vm->cpu.ip = 0x0B69u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x0B6Cu; break;
        case 0x0B6Cu:
            vm->cpu.ip = 0x0B6Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0B71u : 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pc = 0x0ADAu; break;
        case 0x0B71u:
            vm->cpu.ip = 0x0B71u;
            pc = 0x0D6Bu; break;
        case 0x0B74u:
            vm->cpu.ip = 0x0B74u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0B76u; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B7Bu : 0x0B78u; break;
        case 0x0B78u:
            vm->cpu.ip = 0x0B78u;
            pc = 0x0D6Bu; break;
        case 0x0B7Bu:
            vm->cpu.ip = 0x0B7Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0B7Eu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0B81u; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B84u; break;
        case 0x0B84u:
            vm->cpu.ip = 0x0B84u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0B8Fu; break;
        case 0x0B8Fu:
            vm->cpu.ip = 0x0B8Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0B92u; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0B94u; break;
        case 0x0B94u:
            vm->cpu.ip = 0x0B94u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0B96u; break;
        case 0x0B96u:
            vm->cpu.ip = 0x0B96u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0B99u; break;
        case 0x0B99u:
            vm->cpu.ip = 0x0B99u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0B9Cu; break;
        case 0x0B9Cu:
            vm->cpu.ip = 0x0B9Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0BA0u; break;
        case 0x0BA0u:
            vm->cpu.ip = 0x0BA0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x0BA6u; break;
        case 0x0BA6u:
            vm->cpu.ip = 0x0BA6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BA8u; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x0BAFu; break;
        case 0x0BAFu:
            vm->cpu.ip = 0x0BAFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BB2u; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0BB5u; break;
        case 0x0BB5u:
            vm->cpu.ip = 0x0BB5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0BB7u; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0BB9u; break;
        case 0x0BB9u:
            vm->cpu.ip = 0x0BB9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BBCu; break;
        case 0x0BBCu:
            vm->cpu.ip = 0x0BBCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x04u));
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0BC3u; break;
        case 0x0BC3u:
            vm->cpu.ip = 0x0BC3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0BC5u; break;
        case 0x0BC5u:
            vm->cpu.ip = 0x0BC5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0BC7u; break;
        case 0x0BC7u:
            vm->cpu.ip = 0x0BC7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BCEu; break;
        case 0x0BCEu:
            vm->cpu.ip = 0x0BCEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BD3u : 0x0BD0u; break;
        case 0x0BD0u:
            vm->cpu.ip = 0x0BD0u;
            pc = 0x0CBFu; break;
        case 0x0BD3u:
            vm->cpu.ip = 0x0BD3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BD9u; break;
        case 0x0BD9u:
            vm->cpu.ip = 0x0BD9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x0BDEu; break;
        case 0x0BDEu:
            vm->cpu.ip = 0x0BDEu;
            pc = pr_cc_be(&vm->cpu) ? 0x0BE3u : 0x0BE0u; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            pc = 0x0CBCu; break;
        case 0x0BE3u:
            vm->cpu.ip = 0x0BE3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BE6u; break;
        case 0x0BE6u:
            vm->cpu.ip = 0x0BE6u;
            pc = 0x0BEBu; break;
        case 0x0BE8u:
            vm->cpu.ip = 0x0BE8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0BEBu; break;
        case 0x0BEBu:
            vm->cpu.ip = 0x0BEBu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0BEEu; break;
        case 0x0BEEu:
            vm->cpu.ip = 0x0BEEu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x0BF3u; break;
        case 0x0BF3u:
            vm->cpu.ip = 0x0BF3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0BFCu; break;
        case 0x0BFCu:
            vm->cpu.ip = 0x0BFCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0BFEu; break;
        case 0x0BFEu:
            vm->cpu.ip = 0x0BFEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x0C02u; break;
        case 0x0C02u:
            vm->cpu.ip = 0x0C02u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0C05u; break;
        case 0x0C05u:
            vm->cpu.ip = 0x0C05u;
            pc = pr_cc_be(&vm->cpu) ? 0x0C1Fu : 0x0C07u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x0C0Au; break;
        case 0x0C0Au:
            vm->cpu.ip = 0x0C0Au;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0C0Du; break;
        case 0x0C0Du:
            vm->cpu.ip = 0x0C0Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0C0Fu; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C13u; break;
        case 0x0C13u:
            vm->cpu.ip = 0x0C13u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0C16u; break;
        case 0x0C16u:
            vm->cpu.ip = 0x0C16u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0C19u; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C1Fu; break;
        case 0x0C1Fu:
            vm->cpu.ip = 0x0C1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0C22u; break;
        case 0x0C22u:
            vm->cpu.ip = 0x0C22u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C25u; break;
        case 0x0C25u:
            vm->cpu.ip = 0x0C25u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C27u; break;
        case 0x0C27u:
            vm->cpu.ip = 0x0C27u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x0C2Au; break;
        case 0x0C2Au:
            vm->cpu.ip = 0x0C2Au;
            pc = pr_cc_g(&vm->cpu) ? 0x0C8Cu : 0x0C2Cu; break;
        case 0x0C2Cu:
            vm->cpu.ip = 0x0C2Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x70C7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C2Fu; break;
        case 0x0C2Fu:
            vm->cpu.ip = 0x0C2Fu;
            pc = 0x0C35u; break;
        case 0x0C31u:
            vm->cpu.ip = 0x0C31u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x70C7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C35u; break;
        case 0x0C35u:
            vm->cpu.ip = 0x0C35u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C3Bu; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0C3Du; break;
        case 0x0C3Du:
            vm->cpu.ip = 0x0C3Du;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x0C41u; break;
        case 0x0C41u:
            vm->cpu.ip = 0x0C41u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0C44u; break;
        case 0x0C44u:
            vm->cpu.ip = 0x0C44u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C47u; break;
        case 0x0C47u:
            vm->cpu.ip = 0x0C47u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u)));
            pc = 0x0C4Bu; break;
        case 0x0C4Bu:
            vm->cpu.ip = 0x0C4Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0C4Du; break;
        case 0x0C4Du:
            vm->cpu.ip = 0x0C4Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0C50u; break;
        case 0x0C50u:
            vm->cpu.ip = 0x0C50u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0C53u; break;
        case 0x0C53u:
            vm->cpu.ip = 0x0C53u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C56u; break;
        case 0x0C56u:
            vm->cpu.ip = 0x0C56u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0C58u; break;
        case 0x0C58u:
            vm->cpu.ip = 0x0C58u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x0C5Cu; break;
        case 0x0C5Cu:
            vm->cpu.ip = 0x0C5Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu))));
            pc = 0x0C5Eu; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_cl(&vm->cpu))));
            pc = 0x0C60u; break;
        case 0x0C60u:
            vm->cpu.ip = 0x0C60u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C62u; break;
        case 0x0C62u:
            vm->cpu.ip = 0x0C62u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0C65u; break;
        case 0x0C65u:
            vm->cpu.ip = 0x0C65u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C68u; break;
        case 0x0C68u:
            vm->cpu.ip = 0x0C68u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0C6Au; break;
        case 0x0C6Au:
            vm->cpu.ip = 0x0C6Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0C6Eu; break;
        case 0x0C6Eu:
            vm->cpu.ip = 0x0C6Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0C71u; break;
        case 0x0C71u:
            vm->cpu.ip = 0x0C71u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C78u; break;
        case 0x0C78u:
            vm->cpu.ip = 0x0C78u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C81u : 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x04u));
            pc = 0x0C7Eu; break;
        case 0x0C7Eu:
            vm->cpu.ip = 0x0C7Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0C81u; break;
        case 0x0C81u:
            vm->cpu.ip = 0x0C81u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0C84u; break;
        case 0x0C84u:
            vm->cpu.ip = 0x0C84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x70C7u))));
            pc = 0x0C87u; break;
        case 0x0C87u:
            vm->cpu.ip = 0x0C87u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u)));
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C31u : 0x0C8Cu; break;
        case 0x0C8Cu:
            vm->cpu.ip = 0x0C8Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0C8Fu; break;
        case 0x0C8Fu:
            vm->cpu.ip = 0x0C8Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0C90u; break;
        case 0x0C90u:
            vm->cpu.ip = 0x0C90u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0C93u; break;
        case 0x0C93u:
            vm->cpu.ip = 0x0C93u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0C95u; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x0C99u; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            pc = pr_cc_be(&vm->cpu) ? 0x0CA8u : 0x0C9Bu; break;
        case 0x0C9Bu:
            vm->cpu.ip = 0x0C9Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0C9Fu; break;
        case 0x0C9Fu:
            vm->cpu.ip = 0x0C9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CA8u; break;
        case 0x0CA8u:
            vm->cpu.ip = 0x0CA8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0CABu; break;
        case 0x0CABu:
            vm->cpu.ip = 0x0CABu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0CAEu; break;
        case 0x0CAEu:
            vm->cpu.ip = 0x0CAEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0CB1u; break;
        case 0x0CB1u:
            vm->cpu.ip = 0x0CB1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x0CB4u; break;
        case 0x0CB4u:
            vm->cpu.ip = 0x0CB4u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x0CB7u; break;
        case 0x0CB7u:
            vm->cpu.ip = 0x0CB7u;
            pc = pr_cc_e(&vm->cpu) ? 0x0CBCu : 0x0CB9u; break;
        case 0x0CB9u:
            vm->cpu.ip = 0x0CB9u;
            pc = 0x0BE8u; break;
        case 0x0CBCu:
            vm->cpu.ip = 0x0CBCu;
            pc = 0x0D6Bu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0CC2u; break;
        case 0x0CC2u:
            vm->cpu.ip = 0x0CC2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CC5u; break;
        case 0x0CC5u:
            vm->cpu.ip = 0x0CC5u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0CC7u; break;
        case 0x0CC7u:
            vm->cpu.ip = 0x0CC7u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x0CCAu; break;
        case 0x0CCAu:
            vm->cpu.ip = 0x0CCAu;
            pc = pr_cc_be(&vm->cpu) ? 0x0CCFu : 0x0CCCu; break;
        case 0x0CCCu:
            vm->cpu.ip = 0x0CCCu;
            pc = 0x0D6Bu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CD2u; break;
        case 0x0CD2u:
            vm->cpu.ip = 0x0CD2u;
            pc = 0x0CD7u; break;
        case 0x0CD4u:
            vm->cpu.ip = 0x0CD4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0CD7u; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0CDAu; break;
        case 0x0CDAu:
            vm->cpu.ip = 0x0CDAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x0CDFu; break;
        case 0x0CDFu:
            vm->cpu.ip = 0x0CDFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0CE2u; break;
        case 0x0CE2u:
            vm->cpu.ip = 0x0CE2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0CE5u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0CE8u; break;
        case 0x0CE8u:
            vm->cpu.ip = 0x0CE8u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0CEAu; break;
        case 0x0CEAu:
            vm->cpu.ip = 0x0CEAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x0CEEu; break;
        case 0x0CEEu:
            vm->cpu.ip = 0x0CEEu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            pc = pr_cc_be(&vm->cpu) ? 0x0D0Bu : 0x0CF3u; break;
        case 0x0CF3u:
            vm->cpu.ip = 0x0CF3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x0CF6u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0CF9u; break;
        case 0x0CF9u:
            vm->cpu.ip = 0x0CF9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0CFBu; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CFFu; break;
        case 0x0CFFu:
            vm->cpu.ip = 0x0CFFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0D05u; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0D07u; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D0Bu; break;
        case 0x0D0Bu:
            vm->cpu.ip = 0x0D0Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D13u; break;
        case 0x0D13u:
            vm->cpu.ip = 0x0D13u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x0D17u; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0D18u; break;
        case 0x0D18u:
            vm->cpu.ip = 0x0D18u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D19u; break;
        case 0x0D19u:
            vm->cpu.ip = 0x0D19u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0D1Cu; break;
        case 0x0D1Cu:
            vm->cpu.ip = 0x0D1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D1Fu; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D21u; break;
        case 0x0D21u:
            vm->cpu.ip = 0x0D21u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0D26u; break;
        case 0x0D26u:
            vm->cpu.ip = 0x0D26u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D27u; break;
        case 0x0D27u:
            vm->cpu.ip = 0x0D27u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D2Au; break;
        case 0x0D2Au:
            vm->cpu.ip = 0x0D2Au;
            st = pr_vm_call_far(vm, 0x0D2Fu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D32u; break;
        case 0x0D32u:
            vm->cpu.ip = 0x0D32u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0D35u; break;
        case 0x0D35u:
            vm->cpu.ip = 0x0D35u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D38u; break;
        case 0x0D38u:
            vm->cpu.ip = 0x0D38u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0D3Bu; break;
        case 0x0D3Bu:
            vm->cpu.ip = 0x0D3Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0D3Eu; break;
        case 0x0D3Eu:
            vm->cpu.ip = 0x0D3Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0D3Fu; break;
        case 0x0D3Fu:
            vm->cpu.ip = 0x0D3Fu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0D42u; break;
        case 0x0D42u:
            vm->cpu.ip = 0x0D42u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0D44u; break;
        case 0x0D44u:
            vm->cpu.ip = 0x0D44u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pc = pr_cc_be(&vm->cpu) ? 0x0D57u : 0x0D4Au; break;
        case 0x0D4Au:
            vm->cpu.ip = 0x0D4Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0D4Du; break;
        case 0x0D4Du:
            vm->cpu.ip = 0x0D4Du;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0D4Eu; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x0D51u; break;
        case 0x0D51u:
            vm->cpu.ip = 0x0D51u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0D53u; break;
        case 0x0D53u:
            vm->cpu.ip = 0x0D53u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0D60u; break;
        case 0x0D60u:
            vm->cpu.ip = 0x0D60u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x0D63u; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x0D66u; break;
        case 0x0D66u:
            vm->cpu.ip = 0x0D66u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D6Bu : 0x0D68u; break;
        case 0x0D68u:
            vm->cpu.ip = 0x0D68u;
            pc = 0x0CD4u; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0D6Du; break;
        case 0x0D6Du:
            vm->cpu.ip = 0x0D6Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0D6Eu; break;
        case 0x0D6Eu:
            vm->cpu.ip = 0x0D6Eu;
            pr_vm_retf(vm, 0x0010u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0464_08d4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0464_08d4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
