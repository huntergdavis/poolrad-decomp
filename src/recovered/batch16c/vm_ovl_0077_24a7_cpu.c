#include "poolrad/batch16c_vm.h"

/* OVL_0077_24A7: canonical_seg=0x0077 entry=0x24A7 reachable_end=0x275B (692 code B, 692 bound B) */
pr_vm_status pr_vm_body_ovl_0077_24a7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x24A7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x24A7u:
            vm->cpu.ip = 0x24A7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x24A8u; break;
        case 0x24A8u:
            vm->cpu.ip = 0x24A8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x24AAu; break;
        case 0x24AAu:
            vm->cpu.ip = 0x24AAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x022Eu));
            pc = 0x24AEu; break;
        case 0x24AEu:
            vm->cpu.ip = 0x24AEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x24AFu; break;
        case 0x24AFu:
            vm->cpu.ip = 0x24AFu;
            st = pr_vm_call_near(vm, 0x24B2u, 0x050Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24B2u:
            vm->cpu.ip = 0x24B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x24B4u; break;
        case 0x24B4u:
            vm->cpu.ip = 0x24B4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x24B7u; break;
        case 0x24B7u:
            vm->cpu.ip = 0x24B7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x24BAu; break;
        case 0x24BAu:
            vm->cpu.ip = 0x24BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x24BCu; break;
        case 0x24BCu:
            vm->cpu.ip = 0x24BCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x24BFu; break;
        case 0x24BFu:
            vm->cpu.ip = 0x24BFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x24C2u; break;
        case 0x24C2u:
            vm->cpu.ip = 0x24C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x24C4u; break;
        case 0x24C4u:
            vm->cpu.ip = 0x24C4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x24C7u; break;
        case 0x24C7u:
            vm->cpu.ip = 0x24C7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x24CAu; break;
        case 0x24CAu:
            vm->cpu.ip = 0x24CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x24CCu; break;
        case 0x24CCu:
            vm->cpu.ip = 0x24CCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x24CFu; break;
        case 0x24CFu:
            vm->cpu.ip = 0x24CFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x24D3u; break;
        case 0x24D3u:
            vm->cpu.ip = 0x24D3u;
            pc = 0x24D8u; break;
        case 0x24D5u:
            vm->cpu.ip = 0x24D5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x24D8u; break;
        case 0x24D8u:
            vm->cpu.ip = 0x24D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x24DBu; break;
        case 0x24DBu:
            vm->cpu.ip = 0x24DBu;
            pr_vm_cbw(vm);
            pc = 0x24DCu; break;
        case 0x24DCu:
            vm->cpu.ip = 0x24DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x24DEu; break;
        case 0x24DEu:
            vm->cpu.ip = 0x24DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x24E2u; break;
        case 0x24E2u:
            vm->cpu.ip = 0x24E2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x24E4u; break;
        case 0x24E4u:
            vm->cpu.ip = 0x24E4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0088u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x24EAu; break;
        case 0x24EAu:
            vm->cpu.ip = 0x24EAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x24EFu : 0x24ECu; break;
        case 0x24ECu:
            vm->cpu.ip = 0x24ECu;
            pc = 0x260Au; break;
        case 0x24EFu:
            vm->cpu.ip = 0x24EFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x24F2u; break;
        case 0x24F2u:
            vm->cpu.ip = 0x24F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x24F5u; break;
        case 0x24F5u:
            vm->cpu.ip = 0x24F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x24F8u; break;
        case 0x24F8u:
            vm->cpu.ip = 0x24F8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2518u : 0x24FAu; break;
        case 0x24FAu:
            vm->cpu.ip = 0x24FAu;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x24FDu; break;
        case 0x24FDu:
            vm->cpu.ip = 0x24FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24FEu; break;
        case 0x24FEu:
            vm->cpu.ip = 0x24FEu;
            st = pr_vm_call_far(vm, 0x2503u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2503u:
            vm->cpu.ip = 0x2503u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x2506u; break;
        case 0x2506u:
            vm->cpu.ip = 0x2506u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x2509u; break;
        case 0x2509u:
            vm->cpu.ip = 0x2509u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x250Cu; break;
        case 0x250Cu:
            vm->cpu.ip = 0x250Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x250Eu; break;
        case 0x250Eu:
            vm->cpu.ip = 0x250Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x2512u; break;
        case 0x2512u:
            vm->cpu.ip = 0x2512u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x2516u; break;
        case 0x2516u:
            vm->cpu.ip = 0x2516u;
            pc = 0x2544u; break;
        case 0x2518u:
            vm->cpu.ip = 0x2518u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x251Bu; break;
        case 0x251Bu:
            vm->cpu.ip = 0x251Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x251Eu; break;
        case 0x251Eu:
            vm->cpu.ip = 0x251Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x2521u; break;
        case 0x2521u:
            vm->cpu.ip = 0x2521u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x2524u; break;
        case 0x2524u:
            vm->cpu.ip = 0x2524u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x2527u; break;
        case 0x2527u:
            vm->cpu.ip = 0x2527u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2528u; break;
        case 0x2528u:
            vm->cpu.ip = 0x2528u;
            st = pr_vm_call_far(vm, 0x252Du, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x252Du:
            vm->cpu.ip = 0x252Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x2530u; break;
        case 0x2530u:
            vm->cpu.ip = 0x2530u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x2533u; break;
        case 0x2533u:
            vm->cpu.ip = 0x2533u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2536u; break;
        case 0x2536u:
            vm->cpu.ip = 0x2536u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2539u; break;
        case 0x2539u:
            vm->cpu.ip = 0x2539u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x253Cu; break;
        case 0x253Cu:
            vm->cpu.ip = 0x253Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x2540u; break;
        case 0x2540u:
            vm->cpu.ip = 0x2540u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x2544u; break;
        case 0x2544u:
            vm->cpu.ip = 0x2544u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2547u; break;
        case 0x2547u:
            vm->cpu.ip = 0x2547u;
            pr_vm_cbw(vm);
            pc = 0x2548u; break;
        case 0x2548u:
            vm->cpu.ip = 0x2548u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x254Au; break;
        case 0x254Au:
            vm->cpu.ip = 0x254Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x254Eu; break;
        case 0x254Eu:
            vm->cpu.ip = 0x254Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2550u; break;
        case 0x2550u:
            vm->cpu.ip = 0x2550u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x2555u; break;
        case 0x2555u:
            vm->cpu.ip = 0x2555u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2557u; break;
        case 0x2557u:
            vm->cpu.ip = 0x2557u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2558u; break;
        case 0x2558u:
            vm->cpu.ip = 0x2558u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2559u; break;
        case 0x2559u:
            vm->cpu.ip = 0x2559u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x255Bu; break;
        case 0x255Bu:
            vm->cpu.ip = 0x255Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x255Cu; break;
        case 0x255Cu:
            vm->cpu.ip = 0x255Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDAu));
            pc = 0x255Fu; break;
        case 0x255Fu:
            vm->cpu.ip = 0x255Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2560u; break;
        case 0x2560u:
            vm->cpu.ip = 0x2560u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2561u; break;
        case 0x2561u:
            vm->cpu.ip = 0x2561u;
            vm->cpu.ax = (uint16_t)(0x000Fu);
            pc = 0x2564u; break;
        case 0x2564u:
            vm->cpu.ip = 0x2564u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2565u; break;
        case 0x2565u:
            vm->cpu.ip = 0x2565u;
            st = pr_vm_call_far(vm, 0x256Au, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x256Au:
            vm->cpu.ip = 0x256Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x256Du; break;
        case 0x256Du:
            vm->cpu.ip = 0x256Du;
            pr_vm_cbw(vm);
            pc = 0x256Eu; break;
        case 0x256Eu:
            vm->cpu.ip = 0x256Eu;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x2571u; break;
        case 0x2571u:
            vm->cpu.ip = 0x2571u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x2573u; break;
        case 0x2573u:
            vm->cpu.ip = 0x2573u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2575u; break;
        case 0x2575u:
            vm->cpu.ip = 0x2575u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0FFAu))));
            pc = 0x2579u; break;
        case 0x2579u:
            vm->cpu.ip = 0x2579u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x257Bu; break;
        case 0x257Bu:
            vm->cpu.ip = 0x257Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x257Du; break;
        case 0x257Du:
            vm->cpu.ip = 0x257Du;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x2580u; break;
        case 0x2580u:
            vm->cpu.ip = 0x2580u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2582u; break;
        case 0x2582u:
            vm->cpu.ip = 0x2582u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2585u; break;
        case 0x2585u:
            vm->cpu.ip = 0x2585u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x00u));
            pc = 0x2589u; break;
        case 0x2589u:
            vm->cpu.ip = 0x2589u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x258Cu; break;
        case 0x258Cu:
            vm->cpu.ip = 0x258Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x258Fu; break;
        case 0x258Fu:
            vm->cpu.ip = 0x258Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2592u; break;
        case 0x2592u:
            vm->cpu.ip = 0x2592u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2596u; break;
        case 0x2596u:
            vm->cpu.ip = 0x2596u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2598u; break;
        case 0x2598u:
            vm->cpu.ip = 0x2598u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED1u)));
            pc = 0x259Cu; break;
        case 0x259Cu:
            vm->cpu.ip = 0x259Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x25BAu : 0x259Eu; break;
        case 0x259Eu:
            vm->cpu.ip = 0x259Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x25A1u; break;
        case 0x25A1u:
            vm->cpu.ip = 0x25A1u;
            pc = 0x25A6u; break;
        case 0x25A3u:
            vm->cpu.ip = 0x25A3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x25A6u; break;
        case 0x25A6u:
            vm->cpu.ip = 0x25A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x25A9u; break;
        case 0x25A9u:
            vm->cpu.ip = 0x25A9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x25ABu; break;
        case 0x25ABu:
            vm->cpu.ip = 0x25ABu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x25ADu; break;
        case 0x25ADu:
            vm->cpu.ip = 0x25ADu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFD5u), (uint8_t)(0x20u));
            pc = 0x25B1u; break;
        case 0x25B1u:
            vm->cpu.ip = 0x25B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x25B4u; break;
        case 0x25B4u:
            vm->cpu.ip = 0x25B4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED1u)));
            pc = 0x25B8u; break;
        case 0x25B8u:
            vm->cpu.ip = 0x25B8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x25A3u : 0x25BAu; break;
        case 0x25BAu:
            vm->cpu.ip = 0x25BAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD2u));
            pc = 0x25BEu; break;
        case 0x25BEu:
            vm->cpu.ip = 0x25BEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x25BFu; break;
        case 0x25BFu:
            vm->cpu.ip = 0x25BFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25C0u; break;
        case 0x25C0u:
            vm->cpu.ip = 0x25C0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x25C3u; break;
        case 0x25C3u:
            vm->cpu.ip = 0x25C3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x25C4u; break;
        case 0x25C4u:
            vm->cpu.ip = 0x25C4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25C5u; break;
        case 0x25C5u:
            vm->cpu.ip = 0x25C5u;
            st = pr_vm_call_far(vm, 0x25CAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25CAu:
            vm->cpu.ip = 0x25CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x25CDu; break;
        case 0x25CDu:
            vm->cpu.ip = 0x25CDu;
            pr_vm_cbw(vm);
            pc = 0x25CEu; break;
        case 0x25CEu:
            vm->cpu.ip = 0x25CEu;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x25D1u; break;
        case 0x25D1u:
            vm->cpu.ip = 0x25D1u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x25D3u; break;
        case 0x25D3u:
            vm->cpu.ip = 0x25D3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x25D5u; break;
        case 0x25D5u:
            vm->cpu.ip = 0x25D5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0FFAu));
            pc = 0x25D9u; break;
        case 0x25D9u:
            vm->cpu.ip = 0x25D9u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x25DAu; break;
        case 0x25DAu:
            vm->cpu.ip = 0x25DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25DBu; break;
        case 0x25DBu:
            vm->cpu.ip = 0x25DBu;
            st = pr_vm_call_far(vm, 0x25E0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25E0u:
            vm->cpu.ip = 0x25E0u;
            vm->cpu.di = (uint16_t)(0x2476u);
            pc = 0x25E3u; break;
        case 0x25E3u:
            vm->cpu.ip = 0x25E3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x25E4u; break;
        case 0x25E4u:
            vm->cpu.ip = 0x25E4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25E5u; break;
        case 0x25E5u:
            vm->cpu.ip = 0x25E5u;
            st = pr_vm_call_far(vm, 0x25EAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25EAu:
            vm->cpu.ip = 0x25EAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDAu));
            pc = 0x25EDu; break;
        case 0x25EDu:
            vm->cpu.ip = 0x25EDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x25EEu; break;
        case 0x25EEu:
            vm->cpu.ip = 0x25EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25EFu; break;
        case 0x25EFu:
            vm->cpu.ip = 0x25EFu;
            st = pr_vm_call_far(vm, 0x25F4u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25F4u:
            vm->cpu.ip = 0x25F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x25F7u; break;
        case 0x25F7u:
            vm->cpu.ip = 0x25F7u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x25F8u; break;
        case 0x25F8u:
            vm->cpu.ip = 0x25F8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25F9u; break;
        case 0x25F9u:
            vm->cpu.ip = 0x25F9u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x25FCu; break;
        case 0x25FCu:
            vm->cpu.ip = 0x25FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x25FDu; break;
        case 0x25FDu:
            vm->cpu.ip = 0x25FDu;
            st = pr_vm_call_far(vm, 0x2602u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2602u:
            vm->cpu.ip = 0x2602u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2605u; break;
        case 0x2605u:
            vm->cpu.ip = 0x2605u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x00u));
            pc = 0x260Au; break;
        case 0x260Au:
            vm->cpu.ip = 0x260Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x260Eu; break;
        case 0x260Eu:
            vm->cpu.ip = 0x260Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x2613u : 0x2610u; break;
        case 0x2610u:
            vm->cpu.ip = 0x2610u;
            pc = 0x24D5u; break;
        case 0x2613u:
            vm->cpu.ip = 0x2613u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2616u; break;
        case 0x2616u:
            vm->cpu.ip = 0x2616u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2619u; break;
        case 0x2619u:
            vm->cpu.ip = 0x2619u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x261Cu; break;
        case 0x261Cu:
            vm->cpu.ip = 0x261Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x261Fu; break;
        case 0x261Fu:
            vm->cpu.ip = 0x261Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2621u; break;
        case 0x2621u:
            vm->cpu.ip = 0x2621u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x2624u; break;
        case 0x2624u:
            vm->cpu.ip = 0x2624u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x01u));
            pc = 0x2628u; break;
        case 0x2628u:
            vm->cpu.ip = 0x2628u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBEu));
            pc = 0x262Cu; break;
        case 0x262Cu:
            vm->cpu.ip = 0x262Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x262Du; break;
        case 0x262Du:
            vm->cpu.ip = 0x262Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x262Eu; break;
        case 0x262Eu:
            vm->cpu.ip = 0x262Eu;
            vm->cpu.di = (uint16_t)(0x2478u);
            pc = 0x2631u; break;
        case 0x2631u:
            vm->cpu.ip = 0x2631u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2632u; break;
        case 0x2632u:
            vm->cpu.ip = 0x2632u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2633u; break;
        case 0x2633u:
            vm->cpu.ip = 0x2633u;
            st = pr_vm_call_far(vm, 0x2638u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2638u:
            vm->cpu.ip = 0x2638u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBDu));
            pc = 0x263Cu; break;
        case 0x263Cu:
            vm->cpu.ip = 0x263Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x263Du; break;
        case 0x263Du:
            vm->cpu.ip = 0x263Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x263Eu; break;
        case 0x263Eu:
            vm->cpu.ip = 0x263Eu;
            vm->cpu.di = (uint16_t)(0x248Cu);
            pc = 0x2641u; break;
        case 0x2641u:
            vm->cpu.ip = 0x2641u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2642u; break;
        case 0x2642u:
            vm->cpu.ip = 0x2642u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2643u; break;
        case 0x2643u:
            vm->cpu.ip = 0x2643u;
            st = pr_vm_call_far(vm, 0x2648u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2648u:
            vm->cpu.ip = 0x2648u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x264Au; break;
        case 0x264Au:
            vm->cpu.ip = 0x264Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x264Bu; break;
        case 0x264Bu:
            vm->cpu.ip = 0x264Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x264Du; break;
        case 0x264Du:
            vm->cpu.ip = 0x264Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x264Eu; break;
        case 0x264Eu:
            vm->cpu.ip = 0x264Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x2650u; break;
        case 0x2650u:
            vm->cpu.ip = 0x2650u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2651u; break;
        case 0x2651u:
            vm->cpu.ip = 0x2651u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x2653u; break;
        case 0x2653u:
            vm->cpu.ip = 0x2653u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2654u; break;
        case 0x2654u:
            vm->cpu.ip = 0x2654u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x2656u; break;
        case 0x2656u:
            vm->cpu.ip = 0x2656u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2657u; break;
        case 0x2657u:
            vm->cpu.ip = 0x2657u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x2659u; break;
        case 0x2659u:
            vm->cpu.ip = 0x2659u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x265Au; break;
        case 0x265Au:
            vm->cpu.ip = 0x265Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x265Cu; break;
        case 0x265Cu:
            vm->cpu.ip = 0x265Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x265Du; break;
        case 0x265Du:
            vm->cpu.ip = 0x265Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x2660u; break;
        case 0x2660u:
            vm->cpu.ip = 0x2660u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2663u; break;
        case 0x2663u:
            vm->cpu.ip = 0x2663u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2665u; break;
        case 0x2665u:
            vm->cpu.ip = 0x2665u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2666u; break;
        case 0x2666u:
            vm->cpu.ip = 0x2666u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x2669u; break;
        case 0x2669u:
            vm->cpu.ip = 0x2669u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x266Au; break;
        case 0x266Au:
            vm->cpu.ip = 0x266Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x266Bu; break;
        case 0x266Bu:
            vm->cpu.ip = 0x266Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x266Eu; break;
        case 0x266Eu:
            vm->cpu.ip = 0x266Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x266Fu; break;
        case 0x266Fu:
            vm->cpu.ip = 0x266Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2670u; break;
        case 0x2670u:
            vm->cpu.ip = 0x2670u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x2673u; break;
        case 0x2673u:
            vm->cpu.ip = 0x2673u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2674u; break;
        case 0x2674u:
            vm->cpu.ip = 0x2674u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2675u; break;
        case 0x2675u:
            vm->cpu.ip = 0x2675u;
            st = pr_vm_call_far(vm, 0x267Au, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x267Au:
            vm->cpu.ip = 0x267Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x267Eu; break;
        case 0x267Eu:
            vm->cpu.ip = 0x267Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2681u; break;
        case 0x2681u:
            vm->cpu.ip = 0x2681u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x2684u; break;
        case 0x2684u:
            vm->cpu.ip = 0x2684u;
            pc = pr_cc_ne(&vm->cpu) ? 0x268Du : 0x2686u; break;
        case 0x2686u:
            vm->cpu.ip = 0x2686u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x01u));
            pc = 0x268Au; break;
        case 0x268Au:
            vm->cpu.ip = 0x268Au;
            pc = 0x273Cu; break;
        case 0x268Du:
            vm->cpu.ip = 0x268Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED5u), (uint8_t)(0x00u));
            pc = 0x2692u; break;
        case 0x2692u:
            vm->cpu.ip = 0x2692u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2695u; break;
        case 0x2695u:
            vm->cpu.ip = 0x2695u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2696u; break;
        case 0x2696u:
            vm->cpu.ip = 0x2696u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2697u; break;
        case 0x2697u:
            vm->cpu.ip = 0x2697u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x269Bu; break;
        case 0x269Bu:
            vm->cpu.ip = 0x269Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x269Cu; break;
        case 0x269Cu:
            vm->cpu.ip = 0x269Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x269Du; break;
        case 0x269Du:
            vm->cpu.ip = 0x269Du;
            st = pr_vm_call_far(vm, 0x26A2u, 0x008Fu, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26A2u:
            vm->cpu.ip = 0x26A2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x26A5u; break;
        case 0x26A5u:
            vm->cpu.ip = 0x26A5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD2u));
            pc = 0x26A9u; break;
        case 0x26A9u:
            vm->cpu.ip = 0x26A9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x26AAu; break;
        case 0x26AAu:
            vm->cpu.ip = 0x26AAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x26ABu; break;
        case 0x26ABu:
            vm->cpu.ip = 0x26ABu;
            vm->cpu.di = (uint16_t)(0x248Du);
            pc = 0x26AEu; break;
        case 0x26AEu:
            vm->cpu.ip = 0x26AEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x26AFu; break;
        case 0x26AFu:
            vm->cpu.ip = 0x26AFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x26B0u; break;
        case 0x26B0u:
            vm->cpu.ip = 0x26B0u;
            st = pr_vm_call_far(vm, 0x26B5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26B5u:
            vm->cpu.ip = 0x26B5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x26B9u; break;
        case 0x26B9u:
            vm->cpu.ip = 0x26B9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x26BAu; break;
        case 0x26BAu:
            vm->cpu.ip = 0x26BAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x26BBu; break;
        case 0x26BBu:
            vm->cpu.ip = 0x26BBu;
            st = pr_vm_call_far(vm, 0x26C0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26C0u:
            vm->cpu.ip = 0x26C0u;
            vm->cpu.di = (uint16_t)(0x2497u);
            pc = 0x26C3u; break;
        case 0x26C3u:
            vm->cpu.ip = 0x26C3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x26C4u; break;
        case 0x26C4u:
            vm->cpu.ip = 0x26C4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x26C5u; break;
        case 0x26C5u:
            vm->cpu.ip = 0x26C5u;
            st = pr_vm_call_far(vm, 0x26CAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26CAu:
            vm->cpu.ip = 0x26CAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x26CEu; break;
        case 0x26CEu:
            vm->cpu.ip = 0x26CEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x26CFu; break;
        case 0x26CFu:
            vm->cpu.ip = 0x26CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x26D0u; break;
        case 0x26D0u:
            vm->cpu.ip = 0x26D0u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x26D3u; break;
        case 0x26D3u:
            vm->cpu.ip = 0x26D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26D4u; break;
        case 0x26D4u:
            vm->cpu.ip = 0x26D4u;
            st = pr_vm_call_far(vm, 0x26D9u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26D9u:
            vm->cpu.ip = 0x26D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x26DCu; break;
        case 0x26DCu:
            vm->cpu.ip = 0x26DCu;
            pr_vm_cbw(vm);
            pc = 0x26DDu; break;
        case 0x26DDu:
            vm->cpu.ip = 0x26DDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x26DFu; break;
        case 0x26DFu:
            vm->cpu.ip = 0x26DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x26E3u; break;
        case 0x26E3u:
            vm->cpu.ip = 0x26E3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x26E5u; break;
        case 0x26E5u:
            vm->cpu.ip = 0x26E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x26EAu; break;
        case 0x26EAu:
            vm->cpu.ip = 0x26EAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x26EEu; break;
        case 0x26EEu:
            vm->cpu.ip = 0x26EEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x26EFu; break;
        case 0x26EFu:
            vm->cpu.ip = 0x26EFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x26F0u; break;
        case 0x26F0u:
            vm->cpu.ip = 0x26F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x26F2u; break;
        case 0x26F2u:
            vm->cpu.ip = 0x26F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26F3u; break;
        case 0x26F3u:
            vm->cpu.ip = 0x26F3u;
            st = pr_vm_call_far(vm, 0x26F8u, 0x008Fu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26F8u:
            vm->cpu.ip = 0x26F8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED2u), (uint16_t)(vm->cpu.ax));
            pc = 0x26FCu; break;
        case 0x26FCu:
            vm->cpu.ip = 0x26FCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2700u; break;
        case 0x2700u:
            vm->cpu.ip = 0x2700u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2704u; break;
        case 0x2704u:
            vm->cpu.ip = 0x2704u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED2u)));
            pc = 0x2708u; break;
        case 0x2708u:
            vm->cpu.ip = 0x2708u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x270Bu; break;
        case 0x270Bu:
            vm->cpu.ip = 0x270Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x270Cu; break;
        case 0x270Cu:
            vm->cpu.ip = 0x270Cu;
            st = pr_vm_call_far(vm, 0x2711u, 0x008Fu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2711u:
            vm->cpu.ip = 0x2711u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x01u));
            pc = 0x2715u; break;
        case 0x2715u:
            vm->cpu.ip = 0x2715u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x2719u; break;
        case 0x2719u:
            vm->cpu.ip = 0x2719u;
            pc = 0x271Eu; break;
        case 0x271Bu:
            vm->cpu.ip = 0x271Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x271Eu; break;
        case 0x271Eu:
            vm->cpu.ip = 0x271Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2721u; break;
        case 0x2721u:
            vm->cpu.ip = 0x2721u;
            pr_vm_cbw(vm);
            pc = 0x2722u; break;
        case 0x2722u:
            vm->cpu.ip = 0x2722u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2724u; break;
        case 0x2724u:
            vm->cpu.ip = 0x2724u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2728u; break;
        case 0x2728u:
            vm->cpu.ip = 0x2728u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x272Au; break;
        case 0x272Au:
            vm->cpu.ip = 0x272Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0088u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2730u; break;
        case 0x2730u:
            vm->cpu.ip = 0x2730u;
            pc = pr_cc_be(&vm->cpu) ? 0x2736u : 0x2732u; break;
        case 0x2732u:
            vm->cpu.ip = 0x2732u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x00u));
            pc = 0x2736u; break;
        case 0x2736u:
            vm->cpu.ip = 0x2736u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x273Au; break;
        case 0x273Au:
            vm->cpu.ip = 0x273Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x271Bu : 0x273Cu; break;
        case 0x273Cu:
            vm->cpu.ip = 0x273Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x273Fu; break;
        case 0x273Fu:
            vm->cpu.ip = 0x273Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x2742u; break;
        case 0x2742u:
            vm->cpu.ip = 0x2742u;
            pc = pr_cc_e(&vm->cpu) ? 0x274Eu : 0x2744u; break;
        case 0x2744u:
            vm->cpu.ip = 0x2744u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x2747u; break;
        case 0x2747u:
            vm->cpu.ip = 0x2747u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2748u; break;
        case 0x2748u:
            vm->cpu.ip = 0x2748u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2749u; break;
        case 0x2749u:
            vm->cpu.ip = 0x2749u;
            st = pr_vm_call_far(vm, 0x274Eu, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x274Eu:
            vm->cpu.ip = 0x274Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2752u; break;
        case 0x2752u:
            vm->cpu.ip = 0x2752u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2757u : 0x2754u; break;
        case 0x2754u:
            vm->cpu.ip = 0x2754u;
            pc = 0x24AEu; break;
        case 0x2757u:
            vm->cpu.ip = 0x2757u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2759u; break;
        case 0x2759u:
            vm->cpu.ip = 0x2759u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x275Au; break;
        case 0x275Au:
            vm->cpu.ip = 0x275Au;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_24a7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_24a7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
