#include "poolrad/batch16b_vm.h"

/* OVL_006A_036C: canonical_seg=0x006A entry=0x036C reachable_end=0x0489 (285 code B, 309 bound B) */
pr_vm_status pr_vm_body_ovl_006a_036c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x036Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x036Fu; break;
        case 0x036Fu:
            vm->cpu.ip = 0x036Fu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Au));
            pc = 0x0373u; break;
        case 0x0373u:
            vm->cpu.ip = 0x0373u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(0x00u));
            pc = 0x0377u; break;
        case 0x0377u:
            vm->cpu.ip = 0x0377u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x039Fu : 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0381u; break;
        case 0x0381u:
            vm->cpu.ip = 0x0381u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0387u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            pc = pr_cc_be(&vm->cpu) ? 0x039Fu : 0x0389u; break;
        case 0x0389u:
            vm->cpu.ip = 0x0389u;
            vm->cpu.di = (uint16_t)(0x0302u);
            pc = 0x038Cu; break;
        case 0x038Cu:
            vm->cpu.ip = 0x038Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0392u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0396u; break;
        case 0x0396u:
            vm->cpu.ip = 0x0396u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0397u; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            st = pr_vm_call_far(vm, 0x039Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            pc = 0x0458u; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x03A9u; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pc = pr_cc_e(&vm->cpu) ? 0x03BAu : 0x03ABu; break;
        case 0x03ABu:
            vm->cpu.ip = 0x03ABu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x03AFu; break;
        case 0x03AFu:
            vm->cpu.ip = 0x03AFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x03B5u; break;
        case 0x03B5u:
            vm->cpu.ip = 0x03B5u;
            pc = pr_cc_e(&vm->cpu) ? 0x03BAu : 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            pc = 0x0458u; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            vm->cpu.di = (uint16_t)(0x0322u);
            pc = 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03BFu; break;
        case 0x03BFu:
            vm->cpu.ip = 0x03BFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03C3u; break;
        case 0x03C3u:
            vm->cpu.ip = 0x03C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            st = pr_vm_call_far(vm, 0x03CDu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03FEu : 0x03D4u; break;
        case 0x03D4u:
            vm->cpu.ip = 0x03D4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x03D8u; break;
        case 0x03D8u:
            vm->cpu.ip = 0x03D8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03DAu; break;
        case 0x03DAu:
            vm->cpu.ip = 0x03DAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03DFu; break;
        case 0x03DFu:
            vm->cpu.ip = 0x03DFu;
            st = pr_vm_call_far(vm, 0x03E4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            vm->cpu.di = (uint16_t)(0x0339u);
            pc = 0x03E7u; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03E9u; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            st = pr_vm_call_far(vm, 0x03EEu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03F2u; break;
        case 0x03F2u:
            vm->cpu.ip = 0x03F2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x03F6u; break;
        case 0x03F6u:
            vm->cpu.ip = 0x03F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F7u; break;
        case 0x03F7u:
            vm->cpu.ip = 0x03F7u;
            st = pr_vm_call_far(vm, 0x03FCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            pc = 0x0458u; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            pc = pr_cc_ne(&vm->cpu) ? 0x042Cu : 0x0402u; break;
        case 0x0402u:
            vm->cpu.ip = 0x0402u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x0406u; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0407u; break;
        case 0x0407u:
            vm->cpu.ip = 0x0407u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0408u; break;
        case 0x0408u:
            vm->cpu.ip = 0x0408u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x040Du; break;
        case 0x040Du:
            vm->cpu.ip = 0x040Du;
            st = pr_vm_call_far(vm, 0x0412u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            vm->cpu.di = (uint16_t)(0x0349u);
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            st = pr_vm_call_far(vm, 0x041Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0420u; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0424u; break;
        case 0x0424u:
            vm->cpu.ip = 0x0424u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0425u; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            st = pr_vm_call_far(vm, 0x042Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            pc = 0x0458u; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0458u : 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x0434u; break;
        case 0x0434u:
            vm->cpu.ip = 0x0434u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0435u; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0439u; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x043Bu; break;
        case 0x043Bu:
            vm->cpu.ip = 0x043Bu;
            st = pr_vm_call_far(vm, 0x0440u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            vm->cpu.di = (uint16_t)(0x0359u);
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            st = pr_vm_call_far(vm, 0x044Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x044Au:
            vm->cpu.ip = 0x044Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x044Eu; break;
        case 0x044Eu:
            vm->cpu.ip = 0x044Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x044Fu; break;
        case 0x044Fu:
            vm->cpu.ip = 0x044Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0452u; break;
        case 0x0452u:
            vm->cpu.ip = 0x0452u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            st = pr_vm_call_far(vm, 0x0458u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0458u:
            vm->cpu.ip = 0x0458u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x045Cu; break;
        case 0x045Cu:
            vm->cpu.ip = 0x045Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0464u : 0x045Eu; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0462u; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            pc = 0x0480u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0478u; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x047Au; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x047Bu; break;
        case 0x047Bu:
            vm->cpu.ip = 0x047Bu;
            st = pr_vm_call_far(vm, 0x0480u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0480u:
            vm->cpu.ip = 0x0480u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0486u; break;
        case 0x0486u:
            vm->cpu.ip = 0x0486u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_036c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_036c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
