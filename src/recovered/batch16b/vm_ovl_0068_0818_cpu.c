#include "poolrad/batch16b_vm.h"

/* OVL_0068_0818: canonical_seg=0x0068 entry=0x0818 reachable_end=0x097A (354 code B, 369 bound B) */
pr_vm_status pr_vm_body_ovl_0068_0818(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0818u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x081Bu; break;
        case 0x081Bu:
            vm->cpu.ip = 0x081Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0028u));
            pc = 0x081Eu; break;
        case 0x081Eu:
            vm->cpu.ip = 0x081Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0821u; break;
        case 0x0821u:
            vm->cpu.ip = 0x0821u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0825u; break;
        case 0x0825u:
            vm->cpu.ip = 0x0825u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0829u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            pr_vm_cbw(vm);
            pc = 0x082Au; break;
        case 0x082Au:
            vm->cpu.ip = 0x082Au;
            pr_vm_cwd(vm);
            pc = 0x082Bu; break;
        case 0x082Bu:
            vm->cpu.ip = 0x082Bu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x082Du; break;
        case 0x082Du:
            vm->cpu.ip = 0x082Du;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x082Fu; break;
        case 0x082Fu:
            vm->cpu.ip = 0x082Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0186u)));
            pc = 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x083Au; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x083Cu; break;
        case 0x083Cu:
            vm->cpu.ip = 0x083Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x083Eu; break;
        case 0x083Eu:
            vm->cpu.ip = 0x083Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0841u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0844u; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0848u; break;
        case 0x0848u:
            vm->cpu.ip = 0x0848u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x084Cu; break;
        case 0x084Cu:
            vm->cpu.ip = 0x084Cu;
            pr_vm_cbw(vm);
            pc = 0x084Du; break;
        case 0x084Du:
            vm->cpu.ip = 0x084Du;
            pr_vm_cwd(vm);
            pc = 0x084Eu; break;
        case 0x084Eu:
            vm->cpu.ip = 0x084Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0856u; break;
        case 0x0856u:
            vm->cpu.ip = 0x0856u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0188u)));
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x085Fu; break;
        case 0x085Fu:
            vm->cpu.ip = 0x085Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0861u; break;
        case 0x0861u:
            vm->cpu.ip = 0x0861u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0864u; break;
        case 0x0864u:
            vm->cpu.ip = 0x0864u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0868u; break;
        case 0x0868u:
            vm->cpu.ip = 0x0868u;
            pc = pr_cc_ge(&vm->cpu) ? 0x086Eu : 0x086Au; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x086Eu; break;
        case 0x086Eu:
            vm->cpu.ip = 0x086Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pc = pr_cc_le(&vm->cpu) ? 0x0878u : 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x0Fu));
            pc = 0x0878u; break;
        case 0x0878u:
            vm->cpu.ip = 0x0878u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x087Cu; break;
        case 0x087Cu:
            vm->cpu.ip = 0x087Cu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0882u : 0x087Eu; break;
        case 0x087Eu:
            vm->cpu.ip = 0x087Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x23u); }
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pc = pr_cc_le(&vm->cpu) ? 0x088Cu : 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x23u));
            pc = 0x088Cu; break;
        case 0x088Cu:
            vm->cpu.ip = 0x088Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49FAu))));
            pc = 0x088Fu; break;
        case 0x088Fu:
            vm->cpu.ip = 0x088Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0891u; break;
        case 0x0891u:
            vm->cpu.ip = 0x0891u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0893u; break;
        case 0x0893u:
            vm->cpu.ip = 0x0893u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3C76u))));
            pc = 0x0897u; break;
        case 0x0897u:
            vm->cpu.ip = 0x0897u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0899u; break;
        case 0x0899u:
            vm->cpu.ip = 0x0899u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x089Bu; break;
        case 0x089Bu:
            vm->cpu.ip = 0x089Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x089Eu; break;
        case 0x089Eu:
            vm->cpu.ip = 0x089Eu;
            pr_vm_cbw(vm);
            pc = 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x08A1u; break;
        case 0x08A1u:
            vm->cpu.ip = 0x08A1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08A4u; break;
        case 0x08A4u:
            vm->cpu.ip = 0x08A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_vm_cbw(vm);
            pc = 0x08A8u; break;
        case 0x08A8u:
            vm->cpu.ip = 0x08A8u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x08AAu; break;
        case 0x08AAu:
            vm->cpu.ip = 0x08AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x08ADu; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            pr_vm_cbw(vm);
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            vm->cpu.dx = (uint16_t)(0x002Cu);
            pc = 0x08B1u; break;
        case 0x08B1u:
            vm->cpu.ip = 0x08B1u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3648u))));
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            pc = pr_cc_e(&vm->cpu) ? 0x08F7u : 0x08BFu; break;
        case 0x08BFu:
            vm->cpu.ip = 0x08BFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x7Eu);
            pc = 0x08C1u; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pc = pr_cc_b(&vm->cpu) ? 0x08C7u : 0x08C3u; break;
        case 0x08C3u:
            vm->cpu.ip = 0x08C3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x80u);
            pc = 0x08C5u; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            pc = pr_cc_be(&vm->cpu) ? 0x08F7u : 0x08C7u; break;
        case 0x08C7u:
            vm->cpu.ip = 0x08C7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x82u);
            pc = 0x08C9u; break;
        case 0x08C9u:
            vm->cpu.ip = 0x08C9u;
            pc = pr_cc_b(&vm->cpu) ? 0x08CFu : 0x08CBu; break;
        case 0x08CBu:
            vm->cpu.ip = 0x08CBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x84u);
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pc = pr_cc_be(&vm->cpu) ? 0x08F7u : 0x08CFu; break;
        case 0x08CFu:
            vm->cpu.ip = 0x08CFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xA8u);
            pc = 0x08D1u; break;
        case 0x08D1u:
            vm->cpu.ip = 0x08D1u;
            pc = pr_cc_b(&vm->cpu) ? 0x08D7u : 0x08D3u; break;
        case 0x08D3u:
            vm->cpu.ip = 0x08D3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xACu);
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            pc = pr_cc_be(&vm->cpu) ? 0x08F7u : 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xAEu);
            pc = 0x08D9u; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            pc = pr_cc_b(&vm->cpu) ? 0x08DFu : 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xB3u);
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            pc = pr_cc_be(&vm->cpu) ? 0x08F7u : 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xBCu);
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pc = pr_cc_e(&vm->cpu) ? 0x08F7u : 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xDDu);
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pc = pr_cc_b(&vm->cpu) ? 0x08EBu : 0x08E7u; break;
        case 0x08E7u:
            vm->cpu.ip = 0x08E7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xDEu);
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            pc = pr_cc_be(&vm->cpu) ? 0x08F7u : 0x08EBu; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xE1u);
            pc = 0x08EDu; break;
        case 0x08EDu:
            vm->cpu.ip = 0x08EDu;
            pc = pr_cc_b(&vm->cpu) ? 0x08F3u : 0x08EFu; break;
        case 0x08EFu:
            vm->cpu.ip = 0x08EFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xE9u);
            pc = 0x08F1u; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            pc = pr_cc_be(&vm->cpu) ? 0x08F7u : 0x08F3u; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0xF5u);
            pc = 0x08F5u; break;
        case 0x08F5u:
            vm->cpu.ip = 0x08F5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08F9u : 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            pc = 0x0976u; break;
        case 0x08F9u:
            vm->cpu.ip = 0x08F9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x66u);
            pc = 0x08FBu; break;
        case 0x08FBu:
            vm->cpu.ip = 0x08FBu;
            pc = pr_cc_b(&vm->cpu) ? 0x0901u : 0x08FDu; break;
        case 0x08FDu:
            vm->cpu.ip = 0x08FDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x6Cu);
            pc = 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            pc = pr_cc_be(&vm->cpu) ? 0x0905u : 0x0901u; break;
        case 0x0901u:
            vm->cpu.ip = 0x0901u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x72u);
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0951u : 0x0905u; break;
        case 0x0905u:
            vm->cpu.ip = 0x0905u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0909u; break;
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0344u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x090Fu; break;
        case 0x090Fu:
            vm->cpu.ip = 0x090Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x092Au : 0x0911u; break;
        case 0x0911u:
            vm->cpu.ip = 0x0911u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD9u));
            pc = 0x0914u; break;
        case 0x0914u:
            vm->cpu.ip = 0x0914u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0915u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            vm->cpu.di = (uint16_t)(0x07F4u);
            pc = 0x0919u; break;
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x091Au; break;
        case 0x091Au:
            vm->cpu.ip = 0x091Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x091Bu; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            st = pr_vm_call_far(vm, 0x0920u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0920u:
            vm->cpu.ip = 0x0920u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0922u; break;
        case 0x0922u:
            vm->cpu.ip = 0x0922u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0923u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            st = pr_vm_call_far(vm, 0x0928u, 0x0709u, 0x0D68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            pc = 0x094Fu; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            pr_vm_cbw(vm);
            pc = 0x092Eu; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0932u; break;
        case 0x0932u:
            vm->cpu.ip = 0x0932u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0186u), (uint16_t)(vm->cpu.ax));
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x093Au; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            pr_vm_cbw(vm);
            pc = 0x093Bu; break;
        case 0x093Bu:
            vm->cpu.ip = 0x093Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x093Fu; break;
        case 0x093Fu:
            vm->cpu.ip = 0x093Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0188u), (uint16_t)(vm->cpu.ax));
            pc = 0x0944u; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x0946u; break;
        case 0x0946u:
            vm->cpu.ip = 0x0946u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0947u; break;
        case 0x0947u:
            vm->cpu.ip = 0x0947u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0949u; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            st = pr_vm_call_far(vm, 0x094Fu, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            pc = 0x0976u; break;
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            pr_vm_cbw(vm);
            pc = 0x0955u; break;
        case 0x0955u:
            vm->cpu.ip = 0x0955u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0186u), (uint16_t)(vm->cpu.ax));
            pc = 0x095Eu; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            pr_vm_cbw(vm);
            pc = 0x0962u; break;
        case 0x0962u:
            vm->cpu.ip = 0x0962u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0966u; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0188u), (uint16_t)(vm->cpu.ax));
            pc = 0x096Bu; break;
        case 0x096Bu:
            vm->cpu.ip = 0x096Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x096Eu; break;
        case 0x096Eu:
            vm->cpu.ip = 0x096Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0970u; break;
        case 0x0970u:
            vm->cpu.ip = 0x0970u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0971u; break;
        case 0x0971u:
            vm->cpu.ip = 0x0971u;
            st = pr_vm_call_far(vm, 0x0976u, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0978u; break;
        case 0x0978u:
            vm->cpu.ip = 0x0978u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0979u; break;
        case 0x0979u:
            vm->cpu.ip = 0x0979u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0068_0818(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0068u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0068_0818(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
