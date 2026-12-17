#include "poolrad/batch16d_vm.h"

/* OVL_0086_30D9: canonical_seg=0x0086 entry=0x30D9 reachable_end=0x323D (356 code B, 356 bound B) */
pr_vm_status pr_vm_body_ovl_0086_30d9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x30D9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x30D9u:
            vm->cpu.ip = 0x30D9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x30DAu; break;
        case 0x30DAu:
            vm->cpu.ip = 0x30DAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x30DCu; break;
        case 0x30DCu:
            vm->cpu.ip = 0x30DCu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x30DFu; break;
        case 0x30DFu:
            vm->cpu.ip = 0x30DFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DE3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x30E4u; break;
        case 0x30E4u:
            vm->cpu.ip = 0x30E4u;
            pc = pr_cc_e(&vm->cpu) ? 0x30F8u : 0x30E6u; break;
        case 0x30E6u:
            vm->cpu.ip = 0x30E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x30E8u; break;
        case 0x30E8u:
            vm->cpu.ip = 0x30E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30E9u; break;
        case 0x30E9u:
            vm->cpu.ip = 0x30E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x30EBu; break;
        case 0x30EBu:
            vm->cpu.ip = 0x30EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30ECu; break;
        case 0x30ECu:
            vm->cpu.ip = 0x30ECu;
            st = pr_vm_call_far(vm, 0x30F1u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30F1u:
            vm->cpu.ip = 0x30F1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x30F3u; break;
        case 0x30F3u:
            vm->cpu.ip = 0x30F3u;
            pc = pr_cc_a(&vm->cpu) ? 0x30F8u : 0x30F5u; break;
        case 0x30F5u:
            vm->cpu.ip = 0x30F5u;
            pc = 0x3237u; break;
        case 0x30F8u:
            vm->cpu.ip = 0x30F8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x30FBu; break;
        case 0x30FBu:
            vm->cpu.ip = 0x30FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x30FEu; break;
        case 0x30FEu:
            vm->cpu.ip = 0x30FEu;
            st = pr_vm_call_far(vm, 0x3103u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3103u:
            vm->cpu.ip = 0x3103u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3106u; break;
        case 0x3106u:
            vm->cpu.ip = 0x3106u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3109u; break;
        case 0x3109u:
            vm->cpu.ip = 0x3109u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x310Cu; break;
        case 0x310Cu:
            vm->cpu.ip = 0x310Cu;
            st = pr_vm_call_far(vm, 0x3111u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3111u:
            vm->cpu.ip = 0x3111u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3114u; break;
        case 0x3114u:
            vm->cpu.ip = 0x3114u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3117u; break;
        case 0x3117u:
            vm->cpu.ip = 0x3117u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x311Au; break;
        case 0x311Au:
            vm->cpu.ip = 0x311Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x311Du; break;
        case 0x311Du:
            vm->cpu.ip = 0x311Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x311Eu; break;
        case 0x311Eu:
            vm->cpu.ip = 0x311Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x311Fu; break;
        case 0x311Fu:
            vm->cpu.ip = 0x311Fu;
            vm->cpu.di = (uint16_t)(0x30CFu);
            pc = 0x3122u; break;
        case 0x3122u:
            vm->cpu.ip = 0x3122u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3123u; break;
        case 0x3123u:
            vm->cpu.ip = 0x3123u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3124u; break;
        case 0x3124u:
            vm->cpu.ip = 0x3124u;
            st = pr_vm_call_far(vm, 0x3129u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3129u:
            vm->cpu.ip = 0x3129u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x312Bu; break;
        case 0x312Bu:
            vm->cpu.ip = 0x312Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x312Cu; break;
        case 0x312Cu:
            vm->cpu.ip = 0x312Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x312Eu; break;
        case 0x312Eu:
            vm->cpu.ip = 0x312Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x312Fu; break;
        case 0x312Fu:
            vm->cpu.ip = 0x312Fu;
            st = pr_vm_call_far(vm, 0x3134u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3134u:
            vm->cpu.ip = 0x3134u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x33u));
            pc = 0x3136u; break;
        case 0x3136u:
            vm->cpu.ip = 0x3136u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3137u; break;
        case 0x3137u:
            vm->cpu.ip = 0x3137u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3139u; break;
        case 0x3139u:
            vm->cpu.ip = 0x3139u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x313Au; break;
        case 0x313Au:
            vm->cpu.ip = 0x313Au;
            vm->cpu.di = (uint16_t)(0x70C6u);
            pc = 0x313Du; break;
        case 0x313Du:
            vm->cpu.ip = 0x313Du;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x313Eu; break;
        case 0x313Eu:
            vm->cpu.ip = 0x313Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x313Fu; break;
        case 0x313Fu:
            vm->cpu.ip = 0x313Fu;
            { uint16_t _ms = vm->cpu.ds, _mo = (uint16_t)(0x6B84u);
              uint16_t _toff = pr_vm_rd16(vm, _ms, _mo);
              uint16_t _tcs = pr_vm_rd16(vm, _ms, (uint16_t)(_mo + 2u));
              st = pr_vm_call_far_ptr(vm, 0x3143u, _tcs, _toff);
              if (st != PR_VM_OK) return st; }
            pc = vm->cpu.ip; break;
        case 0x3143u:
            vm->cpu.ip = 0x3143u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3146u; break;
        case 0x3146u:
            vm->cpu.ip = 0x3146u;
            pr_vm_cbw(vm);
            pc = 0x3147u; break;
        case 0x3147u:
            vm->cpu.ip = 0x3147u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3149u; break;
        case 0x3149u:
            vm->cpu.ip = 0x3149u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x314Cu; break;
        case 0x314Cu:
            vm->cpu.ip = 0x314Cu;
            pr_vm_cbw(vm);
            pc = 0x314Du; break;
        case 0x314Du:
            vm->cpu.ip = 0x314Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x314Fu; break;
        case 0x314Fu:
            vm->cpu.ip = 0x314Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3150u; break;
        case 0x3150u:
            vm->cpu.ip = 0x3150u;
            st = pr_vm_call_far(vm, 0x3155u, 0x03DBu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3155u:
            vm->cpu.ip = 0x3155u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3157u; break;
        case 0x3157u:
            vm->cpu.ip = 0x3157u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x315Au; break;
        case 0x315Au:
            vm->cpu.ip = 0x315Au;
            pr_vm_cbw(vm);
            pc = 0x315Bu; break;
        case 0x315Bu:
            vm->cpu.ip = 0x315Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x315Du; break;
        case 0x315Du:
            vm->cpu.ip = 0x315Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3160u; break;
        case 0x3160u:
            vm->cpu.ip = 0x3160u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x3163u; break;
        case 0x3163u:
            vm->cpu.ip = 0x3163u;
            pr_vm_cbw(vm);
            pc = 0x3164u; break;
        case 0x3164u:
            vm->cpu.ip = 0x3164u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3166u; break;
        case 0x3166u:
            vm->cpu.ip = 0x3166u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x3169u; break;
        case 0x3169u:
            vm->cpu.ip = 0x3169u;
            pr_vm_cbw(vm);
            pc = 0x316Au; break;
        case 0x316Au:
            vm->cpu.ip = 0x316Au;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x316Cu; break;
        case 0x316Cu:
            vm->cpu.ip = 0x316Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x316Du; break;
        case 0x316Du:
            vm->cpu.ip = 0x316Du;
            st = pr_vm_call_far(vm, 0x3172u, 0x03DBu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3172u:
            vm->cpu.ip = 0x3172u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3174u; break;
        case 0x3174u:
            vm->cpu.ip = 0x3174u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x3177u; break;
        case 0x3177u:
            vm->cpu.ip = 0x3177u;
            pr_vm_cbw(vm);
            pc = 0x3178u; break;
        case 0x3178u:
            vm->cpu.ip = 0x3178u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x317Au; break;
        case 0x317Au:
            vm->cpu.ip = 0x317Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x317Du; break;
        case 0x317Du:
            vm->cpu.ip = 0x317Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x3180u; break;
        case 0x3180u:
            vm->cpu.ip = 0x3180u;
            pr_vm_cbw(vm);
            pc = 0x3181u; break;
        case 0x3181u:
            vm->cpu.ip = 0x3181u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x3182u; break;
        case 0x3182u:
            vm->cpu.ip = 0x3182u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3184u; break;
        case 0x3184u:
            vm->cpu.ip = 0x3184u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x3187u; break;
        case 0x3187u:
            vm->cpu.ip = 0x3187u;
            pr_vm_cbw(vm);
            pc = 0x3188u; break;
        case 0x3188u:
            vm->cpu.ip = 0x3188u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x318Au; break;
        case 0x318Au:
            vm->cpu.ip = 0x318Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x3190u : 0x318Cu; break;
        case 0x318Cu:
            vm->cpu.ip = 0x318Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DB9u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3190u; break;
        case 0x3190u:
            vm->cpu.ip = 0x3190u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x3193u; break;
        case 0x3193u:
            vm->cpu.ip = 0x3193u;
            pr_vm_cbw(vm);
            pc = 0x3194u; break;
        case 0x3194u:
            vm->cpu.ip = 0x3194u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x3195u; break;
        case 0x3195u:
            vm->cpu.ip = 0x3195u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x3197u; break;
        case 0x3197u:
            vm->cpu.ip = 0x3197u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x319Au; break;
        case 0x319Au:
            vm->cpu.ip = 0x319Au;
            pr_vm_cbw(vm);
            pc = 0x319Bu; break;
        case 0x319Bu:
            vm->cpu.ip = 0x319Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x319Du; break;
        case 0x319Du:
            vm->cpu.ip = 0x319Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x31A3u : 0x319Fu; break;
        case 0x319Fu:
            vm->cpu.ip = 0x319Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DBAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x31A3u; break;
        case 0x31A3u:
            vm->cpu.ip = 0x31A3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x31A6u; break;
        case 0x31A6u:
            vm->cpu.ip = 0x31A6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x31A9u; break;
        case 0x31A9u:
            vm->cpu.ip = 0x31A9u;
            st = pr_vm_call_far(vm, 0x31AEu, 0x00B0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31AEu:
            vm->cpu.ip = 0x31AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x31B0u; break;
        case 0x31B0u:
            vm->cpu.ip = 0x31B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31B1u; break;
        case 0x31B1u:
            vm->cpu.ip = 0x31B1u;
            st = pr_vm_call_far(vm, 0x31B6u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31B6u:
            vm->cpu.ip = 0x31B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x31B9u; break;
        case 0x31B9u:
            vm->cpu.ip = 0x31B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31BAu; break;
        case 0x31BAu:
            vm->cpu.ip = 0x31BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x31BDu; break;
        case 0x31BDu:
            vm->cpu.ip = 0x31BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31BEu; break;
        case 0x31BEu:
            vm->cpu.ip = 0x31BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x31C1u; break;
        case 0x31C1u:
            vm->cpu.ip = 0x31C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31C2u; break;
        case 0x31C2u:
            vm->cpu.ip = 0x31C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x31C5u; break;
        case 0x31C5u:
            vm->cpu.ip = 0x31C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31C6u; break;
        case 0x31C6u:
            vm->cpu.ip = 0x31C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x31C8u; break;
        case 0x31C8u:
            vm->cpu.ip = 0x31C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31C9u; break;
        case 0x31C9u:
            vm->cpu.ip = 0x31C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x31CBu; break;
        case 0x31CBu:
            vm->cpu.ip = 0x31CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31CCu; break;
        case 0x31CCu:
            vm->cpu.ip = 0x31CCu;
            st = pr_vm_call_far(vm, 0x31D1u, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31D1u:
            vm->cpu.ip = 0x31D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x31D4u; break;
        case 0x31D4u:
            vm->cpu.ip = 0x31D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31D5u; break;
        case 0x31D5u:
            vm->cpu.ip = 0x31D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x31D8u; break;
        case 0x31D8u:
            vm->cpu.ip = 0x31D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31D9u; break;
        case 0x31D9u:
            vm->cpu.ip = 0x31D9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x31DCu; break;
        case 0x31DCu:
            vm->cpu.ip = 0x31DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x31E0u; break;
        case 0x31E0u:
            vm->cpu.ip = 0x31E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31E1u; break;
        case 0x31E1u:
            vm->cpu.ip = 0x31E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x31E3u; break;
        case 0x31E3u:
            vm->cpu.ip = 0x31E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31E4u; break;
        case 0x31E4u:
            vm->cpu.ip = 0x31E4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x31E7u; break;
        case 0x31E7u:
            vm->cpu.ip = 0x31E7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x31E8u; break;
        case 0x31E8u:
            vm->cpu.ip = 0x31E8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x31E9u; break;
        case 0x31E9u:
            vm->cpu.ip = 0x31E9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x31EAu; break;
        case 0x31EAu:
            vm->cpu.ip = 0x31EAu;
            st = pr_vm_call_near(vm, 0x31EDu, 0x28BCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31EDu:
            vm->cpu.ip = 0x31EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x31EFu; break;
        case 0x31EFu:
            vm->cpu.ip = 0x31EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31F0u; break;
        case 0x31F0u:
            vm->cpu.ip = 0x31F0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x31F3u; break;
        case 0x31F3u:
            vm->cpu.ip = 0x31F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x31F7u; break;
        case 0x31F7u:
            vm->cpu.ip = 0x31F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31F8u; break;
        case 0x31F8u:
            vm->cpu.ip = 0x31F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x31FAu; break;
        case 0x31FAu:
            vm->cpu.ip = 0x31FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31FBu; break;
        case 0x31FBu:
            vm->cpu.ip = 0x31FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x31FDu; break;
        case 0x31FDu:
            vm->cpu.ip = 0x31FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31FEu; break;
        case 0x31FEu:
            vm->cpu.ip = 0x31FEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x31FFu; break;
        case 0x31FFu:
            vm->cpu.ip = 0x31FFu;
            st = pr_vm_call_near(vm, 0x3202u, 0x295Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3202u:
            vm->cpu.ip = 0x3202u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x3205u; break;
        case 0x3205u:
            vm->cpu.ip = 0x3205u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFDu); }
            pc = 0x320Au; break;
        case 0x320Au:
            vm->cpu.ip = 0x320Au;
            pc = pr_cc_be(&vm->cpu) ? 0x3215u : 0x320Cu; break;
        case 0x320Cu:
            vm->cpu.ip = 0x320Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x320Fu; break;
        case 0x320Fu:
            vm->cpu.ip = 0x320Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3213u; break;
        case 0x3213u:
            vm->cpu.ip = 0x3213u;
            pc = 0x3229u; break;
        case 0x3215u:
            vm->cpu.ip = 0x3215u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3218u; break;
        case 0x3218u:
            vm->cpu.ip = 0x3218u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x321Bu; break;
        case 0x321Bu:
            vm->cpu.ip = 0x321Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x58u));
            pc = 0x321Du; break;
        case 0x321Du:
            vm->cpu.ip = 0x321Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x321Eu; break;
        case 0x321Eu:
            vm->cpu.ip = 0x321Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3221u; break;
        case 0x3221u:
            vm->cpu.ip = 0x3221u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x3224u; break;
        case 0x3224u:
            vm->cpu.ip = 0x3224u;
            st = pr_vm_call_far(vm, 0x3229u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3229u:
            vm->cpu.ip = 0x3229u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x322Cu; break;
        case 0x322Cu:
            vm->cpu.ip = 0x322Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x322Fu; break;
        case 0x322Fu:
            vm->cpu.ip = 0x322Fu;
            st = pr_vm_call_far(vm, 0x3234u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3234u:
            vm->cpu.ip = 0x3234u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3237u; break;
        case 0x3237u:
            vm->cpu.ip = 0x3237u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3239u; break;
        case 0x3239u:
            vm->cpu.ip = 0x3239u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x323Au; break;
        case 0x323Au:
            vm->cpu.ip = 0x323Au;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_30d9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_30d9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
