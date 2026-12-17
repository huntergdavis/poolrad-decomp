#include "poolrad/batch16b_vm.h"

/* OVL_005E_2414: canonical_seg=0x005E entry=0x2414 reachable_end=0x2574 (352 code B, 352 bound B) */
pr_vm_status pr_vm_body_ovl_005e_2414(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2414u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2414u:
            vm->cpu.ip = 0x2414u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2415u; break;
        case 0x2415u:
            vm->cpu.ip = 0x2415u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2417u; break;
        case 0x2417u:
            vm->cpu.ip = 0x2417u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Au));
            pc = 0x241Au; break;
        case 0x241Au:
            vm->cpu.ip = 0x241Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x241Du; break;
        case 0x241Du:
            vm->cpu.ip = 0x241Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2421u; break;
        case 0x2421u:
            vm->cpu.ip = 0x2421u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x2424u; break;
        case 0x2424u:
            vm->cpu.ip = 0x2424u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.dx));
            pc = 0x2427u; break;
        case 0x2427u:
            vm->cpu.ip = 0x2427u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x242Bu; break;
        case 0x242Bu:
            vm->cpu.ip = 0x242Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(0xFFFFu));
            pc = 0x2430u; break;
        case 0x2430u:
            vm->cpu.ip = 0x2430u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2433u; break;
        case 0x2433u:
            vm->cpu.ip = 0x2433u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x2437u; break;
        case 0x2437u:
            vm->cpu.ip = 0x2437u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x243Au; break;
        case 0x243Au:
            vm->cpu.ip = 0x243Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x243Du; break;
        case 0x243Du:
            vm->cpu.ip = 0x243Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2441u; break;
        case 0x2441u:
            vm->cpu.ip = 0x2441u;
            pc = pr_cc_ne(&vm->cpu) ? 0x245Bu : 0x2443u; break;
        case 0x2443u:
            vm->cpu.ip = 0x2443u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2445u; break;
        case 0x2445u:
            vm->cpu.ip = 0x2445u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2446u; break;
        case 0x2446u:
            vm->cpu.ip = 0x2446u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2448u; break;
        case 0x2448u:
            vm->cpu.ip = 0x2448u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2449u; break;
        case 0x2449u:
            vm->cpu.ip = 0x2449u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x244Cu; break;
        case 0x244Cu:
            vm->cpu.ip = 0x244Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x244Du; break;
        case 0x244Du:
            vm->cpu.ip = 0x244Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x244Eu; break;
        case 0x244Eu:
            vm->cpu.ip = 0x244Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x2451u; break;
        case 0x2451u:
            vm->cpu.ip = 0x2451u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2452u; break;
        case 0x2452u:
            vm->cpu.ip = 0x2452u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2453u; break;
        case 0x2453u:
            vm->cpu.ip = 0x2453u;
            st = pr_vm_call_far(vm, 0x2458u, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2458u:
            vm->cpu.ip = 0x2458u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x245Bu; break;
        case 0x245Bu:
            vm->cpu.ip = 0x245Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x245Fu; break;
        case 0x245Fu:
            vm->cpu.ip = 0x245Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x248Bu : 0x2461u; break;
        case 0x2461u:
            vm->cpu.ip = 0x2461u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2464u; break;
        case 0x2464u:
            vm->cpu.ip = 0x2464u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2466u; break;
        case 0x2466u:
            vm->cpu.ip = 0x2466u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2468u; break;
        case 0x2468u:
            vm->cpu.ip = 0x2468u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x246Au; break;
        case 0x246Au:
            vm->cpu.ip = 0x246Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x246Cu; break;
        case 0x246Cu:
            vm->cpu.ip = 0x246Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x3205u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2471u; break;
        case 0x2471u:
            vm->cpu.ip = 0x2471u;
            pc = pr_cc_ne(&vm->cpu) ? 0x248Bu : 0x2473u; break;
        case 0x2473u:
            vm->cpu.ip = 0x2473u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE6u));
            pc = 0x2476u; break;
        case 0x2476u:
            vm->cpu.ip = 0x2476u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2477u; break;
        case 0x2477u:
            vm->cpu.ip = 0x2477u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2478u; break;
        case 0x2478u:
            vm->cpu.ip = 0x2478u;
            vm->cpu.di = (uint16_t)(0x23F5u);
            pc = 0x247Bu; break;
        case 0x247Bu:
            vm->cpu.ip = 0x247Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x247Cu; break;
        case 0x247Cu:
            vm->cpu.ip = 0x247Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x247Du; break;
        case 0x247Du:
            vm->cpu.ip = 0x247Du;
            st = pr_vm_call_far(vm, 0x2482u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2482u:
            vm->cpu.ip = 0x2482u;
            st = pr_vm_call_far(vm, 0x2487u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2487u:
            vm->cpu.ip = 0x2487u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x248Bu; break;
        case 0x248Bu:
            vm->cpu.ip = 0x248Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x248Fu; break;
        case 0x248Fu:
            vm->cpu.ip = 0x248Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x24B2u : 0x2491u; break;
        case 0x2491u:
            vm->cpu.ip = 0x2491u;
            st = pr_vm_call_far(vm, 0x2496u, 0x00BAu, 0x2B88u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2496u:
            vm->cpu.ip = 0x2496u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x2499u; break;
        case 0x2499u:
            vm->cpu.ip = 0x2499u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x249Cu; break;
        case 0x249Cu:
            vm->cpu.ip = 0x249Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x249Eu; break;
        case 0x249Eu:
            vm->cpu.ip = 0x249Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x249Fu; break;
        case 0x249Fu:
            vm->cpu.ip = 0x249Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x24A1u; break;
        case 0x24A1u:
            vm->cpu.ip = 0x24A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24A2u; break;
        case 0x24A2u:
            vm->cpu.ip = 0x24A2u;
            st = pr_vm_call_far(vm, 0x24A7u, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24A7u:
            vm->cpu.ip = 0x24A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x24AAu; break;
        case 0x24AAu:
            vm->cpu.ip = 0x24AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x24ADu; break;
        case 0x24ADu:
            vm->cpu.ip = 0x24ADu;
            st = pr_vm_call_far(vm, 0x24B2u, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24B2u:
            vm->cpu.ip = 0x24B2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x24B6u; break;
        case 0x24B6u:
            vm->cpu.ip = 0x24B6u;
            pc = pr_cc_a(&vm->cpu) ? 0x24BBu : 0x24B8u; break;
        case 0x24B8u:
            vm->cpu.ip = 0x24B8u;
            pc = 0x256Eu; break;
        case 0x24BBu:
            vm->cpu.ip = 0x24BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x24BEu; break;
        case 0x24BEu:
            vm->cpu.ip = 0x24BEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x24C0u; break;
        case 0x24C0u:
            vm->cpu.ip = 0x24C0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x24C2u; break;
        case 0x24C2u:
            vm->cpu.ip = 0x24C2u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x24C4u; break;
        case 0x24C4u:
            vm->cpu.ip = 0x24C4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x24C6u; break;
        case 0x24C6u:
            vm->cpu.ip = 0x24C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3206u))));
            pc = 0x24CAu; break;
        case 0x24CAu:
            vm->cpu.ip = 0x24CAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x24CCu; break;
        case 0x24CCu:
            vm->cpu.ip = 0x24CCu;
            pr_vm_cwd(vm);
            pc = 0x24CDu; break;
        case 0x24CDu:
            vm->cpu.ip = 0x24CDu;
            vm->cpu.cx = (uint16_t)(0x0003u);
            pc = 0x24D0u; break;
        case 0x24D0u:
            vm->cpu.ip = 0x24D0u;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x24D2u; break;
        case 0x24D2u:
            vm->cpu.ip = 0x24D2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x24D5u; break;
        case 0x24D5u:
            vm->cpu.ip = 0x24D5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x24D9u; break;
        case 0x24D9u:
            vm->cpu.ip = 0x24D9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2503u : 0x24DBu; break;
        case 0x24DBu:
            vm->cpu.ip = 0x24DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x24DEu; break;
        case 0x24DEu:
            vm->cpu.ip = 0x24DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24DFu; break;
        case 0x24DFu:
            vm->cpu.ip = 0x24DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x24E2u; break;
        case 0x24E2u:
            vm->cpu.ip = 0x24E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24E3u; break;
        case 0x24E3u:
            vm->cpu.ip = 0x24E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x24E5u; break;
        case 0x24E5u:
            vm->cpu.ip = 0x24E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24E6u; break;
        case 0x24E6u:
            vm->cpu.ip = 0x24E6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x24E9u; break;
        case 0x24E9u:
            vm->cpu.ip = 0x24E9u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x24EAu; break;
        case 0x24EAu:
            vm->cpu.ip = 0x24EAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x24EBu; break;
        case 0x24EBu:
            vm->cpu.ip = 0x24EBu;
            st = pr_vm_call_far(vm, 0x24F0u, 0x0096u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24F0u:
            vm->cpu.ip = 0x24F0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x24F3u; break;
        case 0x24F3u:
            vm->cpu.ip = 0x24F3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x24F6u; break;
        case 0x24F6u:
            vm->cpu.ip = 0x24F6u;
            st = pr_vm_call_far(vm, 0x24FBu, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24FBu:
            vm->cpu.ip = 0x24FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x24FEu; break;
        case 0x24FEu:
            vm->cpu.ip = 0x24FEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2501u; break;
        case 0x2501u:
            vm->cpu.ip = 0x2501u;
            pc = 0x256Eu; break;
        case 0x2503u:
            vm->cpu.ip = 0x2503u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2506u; break;
        case 0x2506u:
            vm->cpu.ip = 0x2506u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x250Au; break;
        case 0x250Au:
            vm->cpu.ip = 0x250Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x250Du; break;
        case 0x250Du:
            vm->cpu.ip = 0x250Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2510u; break;
        case 0x2510u:
            vm->cpu.ip = 0x2510u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE7u));
            pc = 0x2513u; break;
        case 0x2513u:
            vm->cpu.ip = 0x2513u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2514u; break;
        case 0x2514u:
            vm->cpu.ip = 0x2514u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2515u; break;
        case 0x2515u:
            vm->cpu.ip = 0x2515u;
            vm->cpu.di = (uint16_t)(0x2405u);
            pc = 0x2518u; break;
        case 0x2518u:
            vm->cpu.ip = 0x2518u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2519u; break;
        case 0x2519u:
            vm->cpu.ip = 0x2519u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x251Au; break;
        case 0x251Au:
            vm->cpu.ip = 0x251Au;
            st = pr_vm_call_far(vm, 0x251Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x251Fu:
            vm->cpu.ip = 0x251Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2521u; break;
        case 0x2521u:
            vm->cpu.ip = 0x2521u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2522u; break;
        case 0x2522u:
            vm->cpu.ip = 0x2522u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2524u; break;
        case 0x2524u:
            vm->cpu.ip = 0x2524u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2525u; break;
        case 0x2525u:
            vm->cpu.ip = 0x2525u;
            st = pr_vm_call_far(vm, 0x252Au, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x252Au:
            vm->cpu.ip = 0x252Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x252Du; break;
        case 0x252Du:
            vm->cpu.ip = 0x252Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2530u; break;
        case 0x2530u:
            vm->cpu.ip = 0x2530u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2535u; break;
        case 0x2535u:
            vm->cpu.ip = 0x2535u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2538u; break;
        case 0x2538u:
            vm->cpu.ip = 0x2538u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x253Bu; break;
        case 0x253Bu:
            vm->cpu.ip = 0x253Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x253Du; break;
        case 0x253Du:
            vm->cpu.ip = 0x253Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x253Fu; break;
        case 0x253Fu:
            vm->cpu.ip = 0x253Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2542u; break;
        case 0x2542u:
            vm->cpu.ip = 0x2542u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2547u; break;
        case 0x2547u:
            vm->cpu.ip = 0x2547u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x254Bu; break;
        case 0x254Bu:
            vm->cpu.ip = 0x254Bu;
            pr_vm_cbw(vm);
            pc = 0x254Cu; break;
        case 0x254Cu:
            vm->cpu.ip = 0x254Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x254Eu; break;
        case 0x254Eu:
            vm->cpu.ip = 0x254Eu;
            pc = pr_cc_le(&vm->cpu) ? 0x2561u : 0x2550u; break;
        case 0x2550u:
            vm->cpu.ip = 0x2550u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2553u; break;
        case 0x2553u:
            vm->cpu.ip = 0x2553u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2556u; break;
        case 0x2556u:
            vm->cpu.ip = 0x2556u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x255Bu; break;
        case 0x255Bu:
            vm->cpu.ip = 0x255Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x255Fu; break;
        case 0x255Fu:
            vm->cpu.ip = 0x255Fu;
            pc = 0x256Eu; break;
        case 0x2561u:
            vm->cpu.ip = 0x2561u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2564u; break;
        case 0x2564u:
            vm->cpu.ip = 0x2564u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2569u; break;
        case 0x2569u:
            vm->cpu.ip = 0x2569u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x01u));
            pc = 0x256Eu; break;
        case 0x256Eu:
            vm->cpu.ip = 0x256Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2570u; break;
        case 0x2570u:
            vm->cpu.ip = 0x2570u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2571u; break;
        case 0x2571u:
            vm->cpu.ip = 0x2571u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_2414(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_2414(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
