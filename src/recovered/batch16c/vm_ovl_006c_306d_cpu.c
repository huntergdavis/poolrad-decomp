#include "poolrad/batch16c_vm.h"

/* OVL_006C_306D: canonical_seg=0x006C entry=0x306D reachable_end=0x3291 (548 code B, 548 bound B) */
pr_vm_status pr_vm_body_ovl_006c_306d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x306Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x306Du:
            vm->cpu.ip = 0x306Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x306Eu; break;
        case 0x306Eu:
            vm->cpu.ip = 0x306Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x3070u; break;
        case 0x3070u:
            vm->cpu.ip = 0x3070u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0116u));
            pc = 0x3074u; break;
        case 0x3074u:
            vm->cpu.ip = 0x3074u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3076u; break;
        case 0x3076u:
            vm->cpu.ip = 0x3076u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3077u; break;
        case 0x3077u:
            vm->cpu.ip = 0x3077u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3079u; break;
        case 0x3079u:
            vm->cpu.ip = 0x3079u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x307Au; break;
        case 0x307Au:
            vm->cpu.ip = 0x307Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x307Cu; break;
        case 0x307Cu:
            vm->cpu.ip = 0x307Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x307Du; break;
        case 0x307Du:
            vm->cpu.ip = 0x307Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x307Fu; break;
        case 0x307Fu:
            vm->cpu.ip = 0x307Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3080u; break;
        case 0x3080u:
            vm->cpu.ip = 0x3080u;
            st = pr_vm_call_far(vm, 0x3085u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3085u:
            vm->cpu.ip = 0x3085u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x3088u; break;
        case 0x3088u:
            vm->cpu.ip = 0x3088u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3089u; break;
        case 0x3089u:
            vm->cpu.ip = 0x3089u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x308Au; break;
        case 0x308Au:
            vm->cpu.ip = 0x308Au;
            st = pr_vm_call_far(vm, 0x308Fu, 0x007Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x308Fu:
            vm->cpu.ip = 0x308Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x3092u; break;
        case 0x3092u:
            vm->cpu.ip = 0x3092u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3095u; break;
        case 0x3095u:
            vm->cpu.ip = 0x3095u;
            pc = pr_cc_ne(&vm->cpu) ? 0x309Au : 0x3097u; break;
        case 0x3097u:
            vm->cpu.ip = 0x3097u;
            pc = 0x328Du; break;
        case 0x309Au:
            vm->cpu.ip = 0x309Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x309Cu; break;
        case 0x309Cu:
            vm->cpu.ip = 0x309Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x309Fu; break;
        case 0x309Fu:
            vm->cpu.ip = 0x309Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x30A2u; break;
        case 0x30A2u:
            vm->cpu.ip = 0x30A2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x30A5u; break;
        case 0x30A5u:
            vm->cpu.ip = 0x30A5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x30A8u; break;
        case 0x30A8u:
            vm->cpu.ip = 0x30A8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x30ABu; break;
        case 0x30ABu:
            vm->cpu.ip = 0x30ABu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x01u));
            pc = 0x30AFu; break;
        case 0x30AFu:
            vm->cpu.ip = 0x30AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD8u));
            pc = 0x30B2u; break;
        case 0x30B2u:
            vm->cpu.ip = 0x30B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x30B3u; break;
        case 0x30B3u:
            vm->cpu.ip = 0x30B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30B4u; break;
        case 0x30B4u:
            vm->cpu.ip = 0x30B4u;
            vm->cpu.di = (uint16_t)(0x304Fu);
            pc = 0x30B7u; break;
        case 0x30B7u:
            vm->cpu.ip = 0x30B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30B8u; break;
        case 0x30B8u:
            vm->cpu.ip = 0x30B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30B9u; break;
        case 0x30B9u:
            vm->cpu.ip = 0x30B9u;
            st = pr_vm_call_far(vm, 0x30BEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30BEu:
            vm->cpu.ip = 0x30BEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCFu));
            pc = 0x30C1u; break;
        case 0x30C1u:
            vm->cpu.ip = 0x30C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x30C2u; break;
        case 0x30C2u:
            vm->cpu.ip = 0x30C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30C3u; break;
        case 0x30C3u:
            vm->cpu.ip = 0x30C3u;
            vm->cpu.di = (uint16_t)(0x3061u);
            pc = 0x30C6u; break;
        case 0x30C6u:
            vm->cpu.ip = 0x30C6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30C7u; break;
        case 0x30C7u:
            vm->cpu.ip = 0x30C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30C8u; break;
        case 0x30C8u:
            vm->cpu.ip = 0x30C8u;
            st = pr_vm_call_far(vm, 0x30CDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30CDu:
            vm->cpu.ip = 0x30CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x30CFu; break;
        case 0x30CFu:
            vm->cpu.ip = 0x30CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30D0u; break;
        case 0x30D0u:
            vm->cpu.ip = 0x30D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x30D2u; break;
        case 0x30D2u:
            vm->cpu.ip = 0x30D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30D3u; break;
        case 0x30D3u:
            vm->cpu.ip = 0x30D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x30D5u; break;
        case 0x30D5u:
            vm->cpu.ip = 0x30D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30D6u; break;
        case 0x30D6u:
            vm->cpu.ip = 0x30D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x30D8u; break;
        case 0x30D8u:
            vm->cpu.ip = 0x30D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30D9u; break;
        case 0x30D9u:
            vm->cpu.ip = 0x30D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x30DBu; break;
        case 0x30DBu:
            vm->cpu.ip = 0x30DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30DCu; break;
        case 0x30DCu:
            vm->cpu.ip = 0x30DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x30DEu; break;
        case 0x30DEu:
            vm->cpu.ip = 0x30DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30DFu; break;
        case 0x30DFu:
            vm->cpu.ip = 0x30DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x30E1u; break;
        case 0x30E1u:
            vm->cpu.ip = 0x30E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30E2u; break;
        case 0x30E2u:
            vm->cpu.ip = 0x30E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x30E5u; break;
        case 0x30E5u:
            vm->cpu.ip = 0x30E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x30E8u; break;
        case 0x30E8u:
            vm->cpu.ip = 0x30E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x30EBu; break;
        case 0x30EBu:
            vm->cpu.ip = 0x30EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30ECu; break;
        case 0x30ECu:
            vm->cpu.ip = 0x30ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x30EFu; break;
        case 0x30EFu:
            vm->cpu.ip = 0x30EFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x30F0u; break;
        case 0x30F0u:
            vm->cpu.ip = 0x30F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30F1u; break;
        case 0x30F1u:
            vm->cpu.ip = 0x30F1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x30F4u; break;
        case 0x30F4u:
            vm->cpu.ip = 0x30F4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x30F5u; break;
        case 0x30F5u:
            vm->cpu.ip = 0x30F5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30F6u; break;
        case 0x30F6u:
            vm->cpu.ip = 0x30F6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x30F9u; break;
        case 0x30F9u:
            vm->cpu.ip = 0x30F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x30FAu; break;
        case 0x30FAu:
            vm->cpu.ip = 0x30FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30FBu; break;
        case 0x30FBu:
            vm->cpu.ip = 0x30FBu;
            st = pr_vm_call_far(vm, 0x3100u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3100u:
            vm->cpu.ip = 0x3100u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3103u; break;
        case 0x3103u:
            vm->cpu.ip = 0x3103u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x3107u; break;
        case 0x3107u:
            vm->cpu.ip = 0x3107u;
            pc = pr_cc_e(&vm->cpu) ? 0x3112u : 0x3109u; break;
        case 0x3109u:
            vm->cpu.ip = 0x3109u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x41u); }
            pc = 0x310Du; break;
        case 0x310Du:
            vm->cpu.ip = 0x310Du;
            pc = pr_cc_e(&vm->cpu) ? 0x3112u : 0x310Fu; break;
        case 0x310Fu:
            vm->cpu.ip = 0x310Fu;
            pc = 0x3257u; break;
        case 0x3112u:
            vm->cpu.ip = 0x3112u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3115u; break;
        case 0x3115u:
            vm->cpu.ip = 0x3115u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Au); }
            pc = 0x311Au; break;
        case 0x311Au:
            vm->cpu.ip = 0x311Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x311Fu : 0x311Cu; break;
        case 0x311Cu:
            vm->cpu.ip = 0x311Cu;
            pc = 0x3257u; break;
        case 0x311Fu:
            vm->cpu.ip = 0x311Fu;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x3122u; break;
        case 0x3122u:
            vm->cpu.ip = 0x3122u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3123u; break;
        case 0x3123u:
            vm->cpu.ip = 0x3123u;
            st = pr_vm_call_far(vm, 0x3128u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3128u:
            vm->cpu.ip = 0x3128u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x312Bu; break;
        case 0x312Bu:
            vm->cpu.ip = 0x312Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x312Eu; break;
        case 0x312Eu:
            vm->cpu.ip = 0x312Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3131u; break;
        case 0x3131u:
            vm->cpu.ip = 0x3131u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3132u; break;
        case 0x3132u:
            vm->cpu.ip = 0x3132u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3133u; break;
        case 0x3133u:
            vm->cpu.ip = 0x3133u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x3136u; break;
        case 0x3136u:
            vm->cpu.ip = 0x3136u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x3139u; break;
        case 0x3139u:
            vm->cpu.ip = 0x3139u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x313Bu; break;
        case 0x313Bu:
            vm->cpu.ip = 0x313Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x313Cu; break;
        case 0x313Cu:
            vm->cpu.ip = 0x313Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x313Eu; break;
        case 0x313Eu:
            vm->cpu.ip = 0x313Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x313Fu; break;
        case 0x313Fu:
            vm->cpu.ip = 0x313Fu;
            st = pr_vm_call_far(vm, 0x3144u, 0x007Cu, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3144u:
            vm->cpu.ip = 0x3144u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEEAu));
            pc = 0x3148u; break;
        case 0x3148u:
            vm->cpu.ip = 0x3148u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3149u; break;
        case 0x3149u:
            vm->cpu.ip = 0x3149u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x314Au; break;
        case 0x314Au:
            vm->cpu.ip = 0x314Au;
            vm->cpu.di = (uint16_t)(0x306Au);
            pc = 0x314Du; break;
        case 0x314Du:
            vm->cpu.ip = 0x314Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x314Eu; break;
        case 0x314Eu:
            vm->cpu.ip = 0x314Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x314Fu; break;
        case 0x314Fu:
            vm->cpu.ip = 0x314Fu;
            st = pr_vm_call_far(vm, 0x3154u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3154u:
            vm->cpu.ip = 0x3154u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3157u; break;
        case 0x3157u:
            vm->cpu.ip = 0x3157u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3158u; break;
        case 0x3158u:
            vm->cpu.ip = 0x3158u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3159u; break;
        case 0x3159u:
            vm->cpu.ip = 0x3159u;
            st = pr_vm_call_far(vm, 0x315Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x315Eu:
            vm->cpu.ip = 0x315Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3161u; break;
        case 0x3161u:
            vm->cpu.ip = 0x3161u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3162u; break;
        case 0x3162u:
            vm->cpu.ip = 0x3162u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3163u; break;
        case 0x3163u:
            vm->cpu.ip = 0x3163u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x3166u; break;
        case 0x3166u:
            vm->cpu.ip = 0x3166u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3167u; break;
        case 0x3167u:
            vm->cpu.ip = 0x3167u;
            st = pr_vm_call_far(vm, 0x316Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x316Cu:
            vm->cpu.ip = 0x316Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x00u));
            pc = 0x3170u; break;
        case 0x3170u:
            vm->cpu.ip = 0x3170u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x3173u; break;
        case 0x3173u:
            vm->cpu.ip = 0x3173u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u))));
            pc = 0x3177u; break;
        case 0x3177u:
            vm->cpu.ip = 0x3177u;
            pc = pr_cc_ne(&vm->cpu) ? 0x319Au : 0x3179u; break;
        case 0x3179u:
            vm->cpu.ip = 0x3179u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x317Du; break;
        case 0x317Du:
            vm->cpu.ip = 0x317Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x317Fu; break;
        case 0x317Fu:
            vm->cpu.ip = 0x317Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x3184u; break;
        case 0x3184u:
            vm->cpu.ip = 0x3184u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x3187u; break;
        case 0x3187u:
            vm->cpu.ip = 0x3187u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x318Au; break;
        case 0x318Au:
            vm->cpu.ip = 0x318Au;
            st = pr_vm_call_far(vm, 0x318Fu, 0x007Cu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x318Fu:
            vm->cpu.ip = 0x318Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3191u; break;
        case 0x3191u:
            vm->cpu.ip = 0x3191u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3192u; break;
        case 0x3192u:
            vm->cpu.ip = 0x3192u;
            st = pr_vm_call_far(vm, 0x3197u, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3197u:
            vm->cpu.ip = 0x3197u;
            pc = 0x3257u; break;
        case 0x319Au:
            vm->cpu.ip = 0x319Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x319Du; break;
        case 0x319Du:
            vm->cpu.ip = 0x319Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x31A1u; break;
        case 0x31A1u:
            vm->cpu.ip = 0x31A1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x31A4u; break;
        case 0x31A4u:
            vm->cpu.ip = 0x31A4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x31A7u; break;
        case 0x31A7u:
            vm->cpu.ip = 0x31A7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x31AAu; break;
        case 0x31AAu:
            vm->cpu.ip = 0x31AAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x31ADu; break;
        case 0x31ADu:
            vm->cpu.ip = 0x31ADu;
            pc = pr_cc_e(&vm->cpu) ? 0x31F5u : 0x31AFu; break;
        case 0x31AFu:
            vm->cpu.ip = 0x31AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x31B2u; break;
        case 0x31B2u:
            vm->cpu.ip = 0x31B2u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x31B3u; break;
        case 0x31B3u:
            vm->cpu.ip = 0x31B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x31B4u; break;
        case 0x31B4u:
            vm->cpu.ip = 0x31B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x31B7u; break;
        case 0x31B7u:
            vm->cpu.ip = 0x31B7u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x31B8u; break;
        case 0x31B8u:
            vm->cpu.ip = 0x31B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x31B9u; break;
        case 0x31B9u:
            vm->cpu.ip = 0x31B9u;
            st = pr_vm_call_far(vm, 0x31BEu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31BEu:
            vm->cpu.ip = 0x31BEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x31D2u : 0x31C0u; break;
        case 0x31C0u:
            vm->cpu.ip = 0x31C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x31C3u; break;
        case 0x31C3u:
            vm->cpu.ip = 0x31C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ABu))));
            pc = 0x31C8u; break;
        case 0x31C8u:
            vm->cpu.ip = 0x31C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x31CBu; break;
        case 0x31CBu:
            vm->cpu.ip = 0x31CBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ABu)));
            pc = 0x31D0u; break;
        case 0x31D0u:
            vm->cpu.ip = 0x31D0u;
            pc = pr_cc_e(&vm->cpu) ? 0x31F5u : 0x31D2u; break;
        case 0x31D2u:
            vm->cpu.ip = 0x31D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x31D5u; break;
        case 0x31D5u:
            vm->cpu.ip = 0x31D5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x31DBu; break;
        case 0x31DBu:
            vm->cpu.ip = 0x31DBu;
            pc = pr_cc_ae(&vm->cpu) ? 0x31E0u : 0x31DDu; break;
        case 0x31DDu:
            vm->cpu.ip = 0x31DDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x31E0u; break;
        case 0x31E0u:
            vm->cpu.ip = 0x31E0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x31E3u; break;
        case 0x31E3u:
            vm->cpu.ip = 0x31E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x31E8u; break;
        case 0x31E8u:
            vm->cpu.ip = 0x31E8u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x31EDu; break;
        case 0x31EDu:
            vm->cpu.ip = 0x31EDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x31F0u; break;
        case 0x31F0u:
            vm->cpu.ip = 0x31F0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x31F3u; break;
        case 0x31F3u:
            vm->cpu.ip = 0x31F3u;
            pc = 0x31A7u; break;
        case 0x31F5u:
            vm->cpu.ip = 0x31F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x31F8u; break;
        case 0x31F8u:
            vm->cpu.ip = 0x31F8u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x31FBu; break;
        case 0x31FBu:
            vm->cpu.ip = 0x31FBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3248u : 0x31FDu; break;
        case 0x31FDu:
            vm->cpu.ip = 0x31FDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x3200u; break;
        case 0x3200u:
            vm->cpu.ip = 0x3200u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x3206u; break;
        case 0x3206u:
            vm->cpu.ip = 0x3206u;
            pc = pr_cc_ae(&vm->cpu) ? 0x320Eu : 0x3208u; break;
        case 0x3208u:
            vm->cpu.ip = 0x3208u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x320Cu; break;
        case 0x320Cu:
            vm->cpu.ip = 0x320Cu;
            pc = pr_cc_b(&vm->cpu) ? 0x3225u : 0x320Eu; break;
        case 0x320Eu:
            vm->cpu.ip = 0x320Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x3211u; break;
        case 0x3211u:
            vm->cpu.ip = 0x3211u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x3217u; break;
        case 0x3217u:
            vm->cpu.ip = 0x3217u;
            pc = pr_cc_be(&vm->cpu) ? 0x3248u : 0x3219u; break;
        case 0x3219u:
            vm->cpu.ip = 0x3219u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x321Du; break;
        case 0x321Du:
            vm->cpu.ip = 0x321Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x067Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0008u); }
            pc = 0x3223u; break;
        case 0x3223u:
            vm->cpu.ip = 0x3223u;
            pc = pr_cc_ae(&vm->cpu) ? 0x3248u : 0x3225u; break;
        case 0x3225u:
            vm->cpu.ip = 0x3225u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x3228u; break;
        case 0x3228u:
            vm->cpu.ip = 0x3228u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x322Bu; break;
        case 0x322Bu:
            vm->cpu.ip = 0x322Bu;
            st = pr_vm_call_far(vm, 0x3230u, 0x007Cu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3230u:
            vm->cpu.ip = 0x3230u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3232u; break;
        case 0x3232u:
            vm->cpu.ip = 0x3232u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3233u; break;
        case 0x3233u:
            vm->cpu.ip = 0x3233u;
            st = pr_vm_call_far(vm, 0x3238u, 0x007Cu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3238u:
            vm->cpu.ip = 0x3238u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x323Bu; break;
        case 0x323Bu:
            vm->cpu.ip = 0x323Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x3241u; break;
        case 0x3241u:
            vm->cpu.ip = 0x3241u;
            pc = pr_cc_ae(&vm->cpu) ? 0x3246u : 0x3243u; break;
        case 0x3243u:
            vm->cpu.ip = 0x3243u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3246u; break;
        case 0x3246u:
            vm->cpu.ip = 0x3246u;
            pc = 0x3257u; break;
        case 0x3248u:
            vm->cpu.ip = 0x3248u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x324Bu; break;
        case 0x324Bu:
            vm->cpu.ip = 0x324Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x324Eu; break;
        case 0x324Eu:
            vm->cpu.ip = 0x324Eu;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x3251u; break;
        case 0x3251u:
            vm->cpu.ip = 0x3251u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3252u; break;
        case 0x3252u:
            vm->cpu.ip = 0x3252u;
            st = pr_vm_call_far(vm, 0x3257u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3257u:
            vm->cpu.ip = 0x3257u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x45u); }
            pc = 0x325Bu; break;
        case 0x325Bu:
            vm->cpu.ip = 0x325Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x3278u : 0x325Du; break;
        case 0x325Du:
            vm->cpu.ip = 0x325Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3261u; break;
        case 0x3261u:
            vm->cpu.ip = 0x3261u;
            pc = pr_cc_e(&vm->cpu) ? 0x3278u : 0x3263u; break;
        case 0x3263u:
            vm->cpu.ip = 0x3263u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x3267u; break;
        case 0x3267u:
            vm->cpu.ip = 0x3267u;
            pc = pr_cc_a(&vm->cpu) ? 0x3278u : 0x3269u; break;
        case 0x3269u:
            vm->cpu.ip = 0x3269u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x326Du; break;
        case 0x326Du:
            vm->cpu.ip = 0x326Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x067Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0007u); }
            pc = 0x3273u; break;
        case 0x3273u:
            vm->cpu.ip = 0x3273u;
            pc = pr_cc_a(&vm->cpu) ? 0x3278u : 0x3275u; break;
        case 0x3275u:
            vm->cpu.ip = 0x3275u;
            pc = 0x30AFu; break;
        case 0x3278u:
            vm->cpu.ip = 0x3278u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x327Bu; break;
        case 0x327Bu:
            vm->cpu.ip = 0x327Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x327Eu; break;
        case 0x327Eu:
            vm->cpu.ip = 0x327Eu;
            st = pr_vm_call_far(vm, 0x3283u, 0x007Cu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3283u:
            vm->cpu.ip = 0x3283u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x3286u; break;
        case 0x3286u:
            vm->cpu.ip = 0x3286u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3287u; break;
        case 0x3287u:
            vm->cpu.ip = 0x3287u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3288u; break;
        case 0x3288u:
            vm->cpu.ip = 0x3288u;
            st = pr_vm_call_far(vm, 0x328Du, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x328Du:
            vm->cpu.ip = 0x328Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x328Fu; break;
        case 0x328Fu:
            vm->cpu.ip = 0x328Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3290u; break;
        case 0x3290u:
            vm->cpu.ip = 0x3290u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_306d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006c_306d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
