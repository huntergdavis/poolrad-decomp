#include "poolrad/batch16a_vm.h"

/* OVL_0023_0361: canonical_seg=0x0023 entry=0x0361 reachable_end=0x0474 (275 code B, 477 bound B) */
pr_vm_status pr_vm_body_ovl_0023_0361(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0361u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0362u; break;
        case 0x0362u:
            vm->cpu.ip = 0x0362u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0364u; break;
        case 0x0364u:
            vm->cpu.ip = 0x0364u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0028u));
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x036Fu; break;
        case 0x036Fu:
            vm->cpu.ip = 0x036Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0379u; break;
        case 0x0379u:
            vm->cpu.ip = 0x0379u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.dx));
            pc = 0x037Cu; break;
        case 0x037Cu:
            vm->cpu.ip = 0x037Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint16_t)(0x0001u));
            pc = 0x0381u; break;
        case 0x0381u:
            vm->cpu.ip = 0x0381u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x0384u; break;
        case 0x0384u:
            vm->cpu.ip = 0x0384u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0389u; break;
        case 0x0389u:
            vm->cpu.ip = 0x0389u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x038Au; break;
        case 0x038Au:
            vm->cpu.ip = 0x038Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x038Fu; break;
        case 0x038Fu:
            vm->cpu.ip = 0x038Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0390u; break;
        case 0x0390u:
            vm->cpu.ip = 0x0390u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0394u; break;
        case 0x0394u:
            vm->cpu.ip = 0x0394u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0395u; break;
        case 0x0395u:
            vm->cpu.ip = 0x0395u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0396u; break;
        case 0x0396u:
            vm->cpu.ip = 0x0396u;
            st = pr_vm_call_near(vm, 0x0399u, 0x0030u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0399u:
            vm->cpu.ip = 0x0399u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x42u); }
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pc = pr_cc_e(&vm->cpu) ? 0x03ACu : 0x039Fu; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            pc = pr_cc_e(&vm->cpu) ? 0x03ACu : 0x03A5u; break;
        case 0x03A5u:
            vm->cpu.ip = 0x03A5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x03A9u; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pc = 0x0467u; break;
        case 0x03ACu:
            vm->cpu.ip = 0x03ACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x03B3u; break;
        case 0x03B3u:
            vm->cpu.ip = 0x03B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Au)));
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x03BAu; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            st = pr_vm_call_far(vm, 0x03C7u, 0x0085u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x03CAu; break;
        case 0x03CAu:
            vm->cpu.ip = 0x03CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            pc = pr_cc_a(&vm->cpu) ? 0x03FAu : 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x03D5u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x03D8u; break;
        case 0x03D8u:
            vm->cpu.ip = 0x03D8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03DCu; break;
        case 0x03DCu:
            vm->cpu.ip = 0x03DCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            st = pr_vm_call_near(vm, 0x03E1u, 0x0239u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x03E5u; break;
        case 0x03E5u:
            vm->cpu.ip = 0x03E5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03F8u : 0x03E7u; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x03EAu; break;
        case 0x03EAu:
            vm->cpu.ip = 0x03EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            st = pr_vm_call_far(vm, 0x03F8u, 0x008Fu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03F8u:
            vm->cpu.ip = 0x03F8u;
            pc = 0x0467u; break;
        case 0x03FAu:
            vm->cpu.ip = 0x03FAu;
            vm->cpu.di = (uint16_t)(0x67F4u);
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x03FEu; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03FFu; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            st = pr_vm_call_far(vm, 0x0404u, 0x008Fu, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x0407u; break;
        case 0x0407u:
            vm->cpu.ip = 0x0407u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.dx));
            pc = 0x040Au; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x040Du; break;
        case 0x040Du:
            vm->cpu.ip = 0x040Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x040Fu; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            pc = pr_cc_l(&vm->cpu) ? 0x041Bu : 0x0414u; break;
        case 0x0414u:
            vm->cpu.ip = 0x0414u;
            pc = pr_cc_g(&vm->cpu) ? 0x0453u : 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pc = pr_cc_a(&vm->cpu) ? 0x0453u : 0x041Bu; break;
        case 0x041Bu:
            vm->cpu.ip = 0x041Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x0424u; break;
        case 0x0424u:
            vm->cpu.ip = 0x0424u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0425u; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0427u; break;
        case 0x0427u:
            vm->cpu.ip = 0x0427u;
            st = pr_vm_call_near(vm, 0x042Au, 0x0239u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0451u : 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0435u; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0437u; break;
        case 0x0437u:
            vm->cpu.ip = 0x0437u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0439u; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x043Cu; break;
        case 0x043Cu:
            vm->cpu.ip = 0x043Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x043Fu; break;
        case 0x043Fu:
            vm->cpu.ip = 0x043Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0441u; break;
        case 0x0441u:
            vm->cpu.ip = 0x0441u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x0446u; break;
        case 0x0446u:
            vm->cpu.ip = 0x0446u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.dx));
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            st = pr_vm_call_far(vm, 0x0451u, 0x008Fu, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pc = 0x0467u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD9u));
            pc = 0x0456u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0458u; break;
        case 0x0458u:
            vm->cpu.ip = 0x0458u;
            vm->cpu.di = (uint16_t)(0x034Fu);
            pc = 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x045Cu; break;
        case 0x045Cu:
            vm->cpu.ip = 0x045Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            st = pr_vm_call_far(vm, 0x0462u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            st = pr_vm_call_far(vm, 0x0467u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0467u:
            vm->cpu.ip = 0x0467u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x046Bu; break;
        case 0x046Bu:
            vm->cpu.ip = 0x046Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0470u : 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            pc = 0x0381u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0472u; break;
        case 0x0472u:
            vm->cpu.ip = 0x0472u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0023_0361(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0023u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0023_0361(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
