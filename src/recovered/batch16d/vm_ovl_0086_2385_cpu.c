#include "poolrad/batch16d_vm.h"

/* OVL_0086_2385: canonical_seg=0x0086 entry=0x2385 reachable_end=0x24CB (326 code B, 337 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2385(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2385u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2385u:
            vm->cpu.ip = 0x2385u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2386u; break;
        case 0x2386u:
            vm->cpu.ip = 0x2386u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2388u; break;
        case 0x2388u:
            vm->cpu.ip = 0x2388u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Cu));
            pc = 0x238Bu; break;
        case 0x238Bu:
            vm->cpu.ip = 0x238Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x2390u; break;
        case 0x2390u:
            vm->cpu.ip = 0x2390u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2393u; break;
        case 0x2393u:
            vm->cpu.ip = 0x2393u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2394u; break;
        case 0x2394u:
            vm->cpu.ip = 0x2394u;
            st = pr_vm_call_far(vm, 0x2399u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2399u:
            vm->cpu.ip = 0x2399u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x239Cu; break;
        case 0x239Cu:
            vm->cpu.ip = 0x239Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x239Fu; break;
        case 0x239Fu:
            vm->cpu.ip = 0x239Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x23A2u; break;
        case 0x23A2u:
            vm->cpu.ip = 0x23A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x23A4u; break;
        case 0x23A4u:
            vm->cpu.ip = 0x23A4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x23A7u; break;
        case 0x23A7u:
            vm->cpu.ip = 0x23A7u;
            pc = pr_cc_be(&vm->cpu) ? 0x23ACu : 0x23A9u; break;
        case 0x23A9u:
            vm->cpu.ip = 0x23A9u;
            pc = 0x24C7u; break;
        case 0x23ACu:
            vm->cpu.ip = 0x23ACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x23AFu; break;
        case 0x23AFu:
            vm->cpu.ip = 0x23AFu;
            pc = 0x23B4u; break;
        case 0x23B1u:
            vm->cpu.ip = 0x23B1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x23B4u; break;
        case 0x23B4u:
            vm->cpu.ip = 0x23B4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x23B8u; break;
        case 0x23B8u:
            vm->cpu.ip = 0x23B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x23BBu; break;
        case 0x23BBu:
            vm->cpu.ip = 0x23BBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x23BFu; break;
        case 0x23BFu:
            vm->cpu.ip = 0x23BFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x23C2u; break;
        case 0x23C2u:
            vm->cpu.ip = 0x23C2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x23C5u; break;
        case 0x23C5u:
            vm->cpu.ip = 0x23C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x23C8u; break;
        case 0x23C8u:
            vm->cpu.ip = 0x23C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x23CCu; break;
        case 0x23CCu:
            vm->cpu.ip = 0x23CCu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x23D1u; break;
        case 0x23D1u:
            vm->cpu.ip = 0x23D1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x23D4u; break;
        case 0x23D4u:
            vm->cpu.ip = 0x23D4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.dx));
            pc = 0x23D7u; break;
        case 0x23D7u:
            vm->cpu.ip = 0x23D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x23DAu; break;
        case 0x23DAu:
            vm->cpu.ip = 0x23DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x23DDu; break;
        case 0x23DDu:
            vm->cpu.ip = 0x23DDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x23E2u : 0x23DFu; break;
        case 0x23DFu:
            vm->cpu.ip = 0x23DFu;
            pc = 0x2499u; break;
        case 0x23E2u:
            vm->cpu.ip = 0x23E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x23E5u; break;
        case 0x23E5u:
            vm->cpu.ip = 0x23E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x23E9u; break;
        case 0x23E9u:
            vm->cpu.ip = 0x23E9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x23EDu; break;
        case 0x23EDu:
            vm->cpu.ip = 0x23EDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x23F0u; break;
        case 0x23F0u:
            vm->cpu.ip = 0x23F0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.dx));
            pc = 0x23F3u; break;
        case 0x23F3u:
            vm->cpu.ip = 0x23F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x23F6u; break;
        case 0x23F6u:
            vm->cpu.ip = 0x23F6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x23FBu; break;
        case 0x23FBu:
            vm->cpu.ip = 0x23FBu;
            pc = pr_cc_b(&vm->cpu) ? 0x2400u : 0x23FDu; break;
        case 0x23FDu:
            vm->cpu.ip = 0x23FDu;
            pc = 0x248Au; break;
        case 0x2400u:
            vm->cpu.ip = 0x2400u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x2403u; break;
        case 0x2403u:
            vm->cpu.ip = 0x2403u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x2407u; break;
        case 0x2407u:
            vm->cpu.ip = 0x2407u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x2409u; break;
        case 0x2409u:
            vm->cpu.ip = 0x2409u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x240Cu; break;
        case 0x240Cu:
            vm->cpu.ip = 0x240Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x240Fu; break;
        case 0x240Fu:
            vm->cpu.ip = 0x240Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4845u)));
            pc = 0x2413u; break;
        case 0x2413u:
            vm->cpu.ip = 0x2413u;
            pc = pr_cc_be(&vm->cpu) ? 0x2433u : 0x2415u; break;
        case 0x2415u:
            vm->cpu.ip = 0x2415u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4845u))));
            pc = 0x2418u; break;
        case 0x2418u:
            vm->cpu.ip = 0x2418u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x241Au; break;
        case 0x241Au:
            vm->cpu.ip = 0x241Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x241Cu; break;
        case 0x241Cu:
            vm->cpu.ip = 0x241Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x241Fu; break;
        case 0x241Fu:
            vm->cpu.ip = 0x241Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2421u; break;
        case 0x2421u:
            vm->cpu.ip = 0x2421u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2423u; break;
        case 0x2423u:
            vm->cpu.ip = 0x2423u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x2425u; break;
        case 0x2425u:
            vm->cpu.ip = 0x2425u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2427u; break;
        case 0x2427u:
            vm->cpu.ip = 0x2427u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2429u; break;
        case 0x2429u:
            vm->cpu.ip = 0x2429u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x242Bu; break;
        case 0x242Bu:
            vm->cpu.ip = 0x242Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0032u));
            pc = 0x242Eu; break;
        case 0x242Eu:
            vm->cpu.ip = 0x242Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4844u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2431u; break;
        case 0x2431u:
            vm->cpu.ip = 0x2431u;
            pc = 0x245Du; break;
        case 0x2433u:
            vm->cpu.ip = 0x2433u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2436u; break;
        case 0x2436u:
            vm->cpu.ip = 0x2436u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4845u)));
            pc = 0x243Au; break;
        case 0x243Au:
            vm->cpu.ip = 0x243Au;
            pc = pr_cc_ae(&vm->cpu) ? 0x2458u : 0x243Cu; break;
        case 0x243Cu:
            vm->cpu.ip = 0x243Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x243Fu; break;
        case 0x243Fu:
            vm->cpu.ip = 0x243Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2441u; break;
        case 0x2441u:
            vm->cpu.ip = 0x2441u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2443u; break;
        case 0x2443u:
            vm->cpu.ip = 0x2443u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4845u))));
            pc = 0x2446u; break;
        case 0x2446u:
            vm->cpu.ip = 0x2446u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2448u; break;
        case 0x2448u:
            vm->cpu.ip = 0x2448u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x244Au; break;
        case 0x244Au:
            vm->cpu.ip = 0x244Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x244Cu; break;
        case 0x244Cu:
            vm->cpu.ip = 0x244Cu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x244Eu; break;
        case 0x244Eu:
            vm->cpu.ip = 0x244Eu;
            vm->cpu.ax = (uint16_t)(0x0032u);
            pc = 0x2451u; break;
        case 0x2451u:
            vm->cpu.ip = 0x2451u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2453u; break;
        case 0x2453u:
            vm->cpu.ip = 0x2453u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4844u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2456u; break;
        case 0x2456u:
            vm->cpu.ip = 0x2456u;
            pc = 0x245Du; break;
        case 0x2458u:
            vm->cpu.ip = 0x2458u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4844u), (uint8_t)(0x32u));
            pc = 0x245Du; break;
        case 0x245Du:
            vm->cpu.ip = 0x245Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x245Fu; break;
        case 0x245Fu:
            vm->cpu.ip = 0x245Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2460u; break;
        case 0x2460u:
            vm->cpu.ip = 0x2460u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x2462u; break;
        case 0x2462u:
            vm->cpu.ip = 0x2462u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2463u; break;
        case 0x2463u:
            vm->cpu.ip = 0x2463u;
            st = pr_vm_call_far(vm, 0x2468u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2468u:
            vm->cpu.ip = 0x2468u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4844u)));
            pc = 0x246Cu; break;
        case 0x246Cu:
            vm->cpu.ip = 0x246Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x248Au : 0x246Eu; break;
        case 0x246Eu:
            vm->cpu.ip = 0x246Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2471u; break;
        case 0x2471u:
            vm->cpu.ip = 0x2471u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x2474u; break;
        case 0x2474u:
            vm->cpu.ip = 0x2474u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x2477u; break;
        case 0x2477u:
            vm->cpu.ip = 0x2477u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x247Au; break;
        case 0x247Au:
            vm->cpu.ip = 0x247Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x247Bu; break;
        case 0x247Bu:
            vm->cpu.ip = 0x247Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x247Eu; break;
        case 0x247Eu:
            vm->cpu.ip = 0x247Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x2481u; break;
        case 0x2481u:
            vm->cpu.ip = 0x2481u;
            st = pr_vm_call_far(vm, 0x2486u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2486u:
            vm->cpu.ip = 0x2486u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x248Au; break;
        case 0x248Au:
            vm->cpu.ip = 0x248Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x248Du; break;
        case 0x248Du:
            vm->cpu.ip = 0x248Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x2490u; break;
        case 0x2490u:
            vm->cpu.ip = 0x2490u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x2493u; break;
        case 0x2493u:
            vm->cpu.ip = 0x2493u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.dx));
            pc = 0x2496u; break;
        case 0x2496u:
            vm->cpu.ip = 0x2496u;
            pc = 0x23D7u; break;
        case 0x2499u:
            vm->cpu.ip = 0x2499u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x249Du; break;
        case 0x249Du:
            vm->cpu.ip = 0x249Du;
            pc = pr_cc_e(&vm->cpu) ? 0x24BCu : 0x249Fu; break;
        case 0x249Fu:
            vm->cpu.ip = 0x249Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x24A2u; break;
        case 0x24A2u:
            vm->cpu.ip = 0x24A2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x24A5u; break;
        case 0x24A5u:
            vm->cpu.ip = 0x24A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x24A7u; break;
        case 0x24A7u:
            vm->cpu.ip = 0x24A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24A8u; break;
        case 0x24A8u:
            vm->cpu.ip = 0x24A8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x24ABu; break;
        case 0x24ABu:
            vm->cpu.ip = 0x24ABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x24ACu; break;
        case 0x24ACu:
            vm->cpu.ip = 0x24ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x24ADu; break;
        case 0x24ADu:
            vm->cpu.ip = 0x24ADu;
            vm->cpu.di = (uint16_t)(0x2379u);
            pc = 0x24B0u; break;
        case 0x24B0u:
            vm->cpu.ip = 0x24B0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x24B1u; break;
        case 0x24B1u:
            vm->cpu.ip = 0x24B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x24B2u; break;
        case 0x24B2u:
            vm->cpu.ip = 0x24B2u;
            st = pr_vm_call_far(vm, 0x24B7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24B7u:
            vm->cpu.ip = 0x24B7u;
            st = pr_vm_call_far(vm, 0x24BCu, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24BCu:
            vm->cpu.ip = 0x24BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x24BFu; break;
        case 0x24BFu:
            vm->cpu.ip = 0x24BFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x24C2u; break;
        case 0x24C2u:
            vm->cpu.ip = 0x24C2u;
            pc = pr_cc_e(&vm->cpu) ? 0x24C7u : 0x24C4u; break;
        case 0x24C4u:
            vm->cpu.ip = 0x24C4u;
            pc = 0x23B1u; break;
        case 0x24C7u:
            vm->cpu.ip = 0x24C7u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x24C9u; break;
        case 0x24C9u:
            vm->cpu.ip = 0x24C9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x24CAu; break;
        case 0x24CAu:
            vm->cpu.ip = 0x24CAu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2385(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_2385(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
