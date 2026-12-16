#include "poolrad/batch7a_vm.h"

/* RES_00BA_2433: canonical_seg=0x00BA entry=0x2433 reachable_end=0x255B (296 code B, 296 bound B) */
pr_vm_status pr_vm_body_res_00ba_2433(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2433u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2433u:
            vm->cpu.ip = 0x2433u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2434u; break;
        case 0x2434u:
            vm->cpu.ip = 0x2434u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2436u; break;
        case 0x2436u:
            vm->cpu.ip = 0x2436u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x2439u; break;
        case 0x2439u:
            vm->cpu.ip = 0x2439u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x243Cu; break;
        case 0x243Cu:
            vm->cpu.ip = 0x243Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x243Fu; break;
        case 0x243Fu:
            vm->cpu.ip = 0x243Fu;
            st = pr_vm_call_far(vm, 0x2444u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2444u:
            vm->cpu.ip = 0x2444u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2445u; break;
        case 0x2445u:
            vm->cpu.ip = 0x2445u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2448u; break;
        case 0x2448u:
            vm->cpu.ip = 0x2448u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x244Bu; break;
        case 0x244Bu:
            vm->cpu.ip = 0x244Bu;
            st = pr_vm_call_far(vm, 0x2450u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2450u:
            vm->cpu.ip = 0x2450u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2451u; break;
        case 0x2451u:
            vm->cpu.ip = 0x2451u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x2454u; break;
        case 0x2454u:
            vm->cpu.ip = 0x2454u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2456u; break;
        case 0x2456u:
            vm->cpu.ip = 0x2456u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2457u; break;
        case 0x2457u:
            vm->cpu.ip = 0x2457u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x2459u; break;
        case 0x2459u:
            vm->cpu.ip = 0x2459u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x245Au; break;
        case 0x245Au:
            vm->cpu.ip = 0x245Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x245Du; break;
        case 0x245Du:
            vm->cpu.ip = 0x245Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2460u; break;
        case 0x2460u:
            vm->cpu.ip = 0x2460u;
            st = pr_vm_call_far(vm, 0x2465u, 0x03E0u, 0x0066u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2465u:
            vm->cpu.ip = 0x2465u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2466u; break;
        case 0x2466u:
            vm->cpu.ip = 0x2466u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x246Au; break;
        case 0x246Au:
            vm->cpu.ip = 0x246Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x246Eu; break;
        case 0x246Eu:
            vm->cpu.ip = 0x246Eu;
            st = pr_vm_call_far(vm, 0x2473u, 0x03DBu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2473u:
            vm->cpu.ip = 0x2473u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x2476u; break;
        case 0x2476u:
            vm->cpu.ip = 0x2476u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2479u; break;
        case 0x2479u:
            vm->cpu.ip = 0x2479u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x247Du; break;
        case 0x247Du:
            vm->cpu.ip = 0x247Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2481u; break;
        case 0x2481u:
            vm->cpu.ip = 0x2481u;
            pc = pr_cc_a(&vm->cpu) ? 0x2486u : 0x2483u; break;
        case 0x2483u:
            vm->cpu.ip = 0x2483u;
            pc = 0x2513u; break;
        case 0x2486u:
            vm->cpu.ip = 0x2486u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2489u; break;
        case 0x2489u:
            vm->cpu.ip = 0x2489u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x248Cu; break;
        case 0x248Cu:
            vm->cpu.ip = 0x248Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x248Eu; break;
        case 0x248Eu:
            vm->cpu.ip = 0x248Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2491u; break;
        case 0x2491u:
            vm->cpu.ip = 0x2491u;
            pc = pr_cc_a(&vm->cpu) ? 0x2507u : 0x2493u; break;
        case 0x2493u:
            vm->cpu.ip = 0x2493u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2496u; break;
        case 0x2496u:
            vm->cpu.ip = 0x2496u;
            pc = 0x249Bu; break;
        case 0x2498u:
            vm->cpu.ip = 0x2498u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x249Bu; break;
        case 0x249Bu:
            vm->cpu.ip = 0x249Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x249Eu; break;
        case 0x249Eu:
            vm->cpu.ip = 0x249Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x24A1u; break;
        case 0x24A1u:
            vm->cpu.ip = 0x24A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x24A2u; break;
        case 0x24A2u:
            vm->cpu.ip = 0x24A2u;
            st = pr_vm_call_near(vm, 0x24A5u, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24A5u:
            vm->cpu.ip = 0x24A5u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x24A7u; break;
        case 0x24A7u:
            vm->cpu.ip = 0x24A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x24AAu; break;
        case 0x24AAu:
            vm->cpu.ip = 0x24AAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x24ACu; break;
        case 0x24ACu:
            vm->cpu.ip = 0x24ACu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x24AEu; break;
        case 0x24AEu:
            vm->cpu.ip = 0x24AEu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x24B0u; break;
        case 0x24B0u:
            vm->cpu.ip = 0x24B0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x24B2u; break;
        case 0x24B2u:
            vm->cpu.ip = 0x24B2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x24B4u; break;
        case 0x24B4u:
            vm->cpu.ip = 0x24B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x24B8u; break;
        case 0x24B8u:
            vm->cpu.ip = 0x24B8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x24BAu; break;
        case 0x24BAu:
            vm->cpu.ip = 0x24BAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x24BCu; break;
        case 0x24BCu:
            vm->cpu.ip = 0x24BCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x24BEu; break;
        case 0x24BEu:
            vm->cpu.ip = 0x24BEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x24C0u; break;
        case 0x24C0u:
            vm->cpu.ip = 0x24C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x24C4u; break;
        case 0x24C4u:
            vm->cpu.ip = 0x24C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x24C9u; break;
        case 0x24C9u:
            vm->cpu.ip = 0x24C9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x24CBu; break;
        case 0x24CBu:
            vm->cpu.ip = 0x24CBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x24FFu : 0x24CDu; break;
        case 0x24CDu:
            vm->cpu.ip = 0x24CDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x24D0u; break;
        case 0x24D0u:
            vm->cpu.ip = 0x24D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x24D3u; break;
        case 0x24D3u:
            vm->cpu.ip = 0x24D3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x24D5u; break;
        case 0x24D5u:
            vm->cpu.ip = 0x24D5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x24D7u; break;
        case 0x24D7u:
            vm->cpu.ip = 0x24D7u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x24D9u; break;
        case 0x24D9u:
            vm->cpu.ip = 0x24D9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x24DBu; break;
        case 0x24DBu:
            vm->cpu.ip = 0x24DBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x24DDu; break;
        case 0x24DDu:
            vm->cpu.ip = 0x24DDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6718u));
            pc = 0x24E1u; break;
        case 0x24E1u:
            vm->cpu.ip = 0x24E1u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x24E2u; break;
        case 0x24E2u:
            vm->cpu.ip = 0x24E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x24E3u; break;
        case 0x24E3u:
            vm->cpu.ip = 0x24E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x24E6u; break;
        case 0x24E6u:
            vm->cpu.ip = 0x24E6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x24E8u; break;
        case 0x24E8u:
            vm->cpu.ip = 0x24E8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x24EAu; break;
        case 0x24EAu:
            vm->cpu.ip = 0x24EAu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x24ECu; break;
        case 0x24ECu:
            vm->cpu.ip = 0x24ECu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x24EEu; break;
        case 0x24EEu:
            vm->cpu.ip = 0x24EEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x24F0u; break;
        case 0x24F0u:
            vm->cpu.ip = 0x24F0u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6718u));
            pc = 0x24F4u; break;
        case 0x24F4u:
            vm->cpu.ip = 0x24F4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x24F5u; break;
        case 0x24F5u:
            vm->cpu.ip = 0x24F5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x24F6u; break;
        case 0x24F6u:
            vm->cpu.ip = 0x24F6u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x24F9u; break;
        case 0x24F9u:
            vm->cpu.ip = 0x24F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24FAu; break;
        case 0x24FAu:
            vm->cpu.ip = 0x24FAu;
            st = pr_vm_call_far(vm, 0x24FFu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24FFu:
            vm->cpu.ip = 0x24FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2502u; break;
        case 0x2502u:
            vm->cpu.ip = 0x2502u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2505u; break;
        case 0x2505u:
            vm->cpu.ip = 0x2505u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2498u : 0x2507u; break;
        case 0x2507u:
            vm->cpu.ip = 0x2507u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x250Au; break;
        case 0x250Au:
            vm->cpu.ip = 0x250Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x250Du; break;
        case 0x250Du:
            vm->cpu.ip = 0x250Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2510u; break;
        case 0x2510u:
            vm->cpu.ip = 0x2510u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x671Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2513u; break;
        case 0x2513u:
            vm->cpu.ip = 0x2513u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2516u; break;
        case 0x2516u:
            vm->cpu.ip = 0x2516u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2519u; break;
        case 0x2519u:
            vm->cpu.ip = 0x2519u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x251Cu; break;
        case 0x251Cu:
            vm->cpu.ip = 0x251Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x251Fu; break;
        case 0x251Fu:
            vm->cpu.ip = 0x251Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2521u; break;
        case 0x2521u:
            vm->cpu.ip = 0x2521u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2524u; break;
        case 0x2524u:
            vm->cpu.ip = 0x2524u;
            pc = pr_cc_a(&vm->cpu) ? 0x2552u : 0x2526u; break;
        case 0x2526u:
            vm->cpu.ip = 0x2526u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2529u; break;
        case 0x2529u:
            vm->cpu.ip = 0x2529u;
            pc = 0x252Eu; break;
        case 0x252Bu:
            vm->cpu.ip = 0x252Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x252Eu; break;
        case 0x252Eu:
            vm->cpu.ip = 0x252Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2531u; break;
        case 0x2531u:
            vm->cpu.ip = 0x2531u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2533u; break;
        case 0x2533u:
            vm->cpu.ip = 0x2533u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2535u; break;
        case 0x2535u:
            vm->cpu.ip = 0x2535u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x2537u; break;
        case 0x2537u:
            vm->cpu.ip = 0x2537u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2539u; break;
        case 0x2539u:
            vm->cpu.ip = 0x2539u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x253Bu; break;
        case 0x253Bu:
            vm->cpu.ip = 0x253Bu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x253Fu; break;
        case 0x253Fu:
            vm->cpu.ip = 0x253Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2542u; break;
        case 0x2542u:
            vm->cpu.ip = 0x2542u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2544u; break;
        case 0x2544u:
            vm->cpu.ip = 0x2544u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2546u; break;
        case 0x2546u:
            vm->cpu.ip = 0x2546u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x254Au; break;
        case 0x254Au:
            vm->cpu.ip = 0x254Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x254Du; break;
        case 0x254Du:
            vm->cpu.ip = 0x254Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2550u; break;
        case 0x2550u:
            vm->cpu.ip = 0x2550u;
            pc = pr_cc_ne(&vm->cpu) ? 0x252Bu : 0x2552u; break;
        case 0x2552u:
            vm->cpu.ip = 0x2552u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2555u; break;
        case 0x2555u:
            vm->cpu.ip = 0x2555u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2557u; break;
        case 0x2557u:
            vm->cpu.ip = 0x2557u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2558u; break;
        case 0x2558u:
            vm->cpu.ip = 0x2558u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_2433(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_2433(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
