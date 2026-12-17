#include "poolrad/batch14a_vm.h"

/* OVL_03C6_07D4: canonical_seg=0x03C6 entry=0x07D4 reachable_end=0x0996 (450 code B, 450 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_07d4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x07D4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x07D4u:
            vm->cpu.ip = 0x07D4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x07D5u; break;
        case 0x07D5u:
            vm->cpu.ip = 0x07D5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x07E6u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            pr_vm_cbw(vm);
            pc = 0x07E7u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x07EAu; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x07F1u; break;
        case 0x07F1u:
            vm->cpu.ip = 0x07F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_vm_cbw(vm);
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07FCu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pc = pr_cc_ne(&vm->cpu) ? 0x080Cu : 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0811u; break;
        case 0x0811u:
            vm->cpu.ip = 0x0811u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0816u; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            pr_vm_cbw(vm);
            pc = 0x0817u; break;
        case 0x0817u:
            vm->cpu.ip = 0x0817u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0821u; break;
        case 0x0821u:
            vm->cpu.ip = 0x0821u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0826u; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            pr_vm_cbw(vm);
            pc = 0x0827u; break;
        case 0x0827u:
            vm->cpu.ip = 0x0827u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0829u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x082Cu; break;
        case 0x082Cu:
            vm->cpu.ip = 0x082Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x082Fu; break;
        case 0x082Fu:
            vm->cpu.ip = 0x082Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0831u; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pr_vm_cbw(vm);
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x083Cu; break;
        case 0x083Cu:
            vm->cpu.ip = 0x083Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0841u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0843u; break;
        case 0x0843u:
            vm->cpu.ip = 0x0843u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            pr_vm_cbw(vm);
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x084Cu; break;
        case 0x084Cu:
            vm->cpu.ip = 0x084Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pc = pr_cc_e(&vm->cpu) ? 0x0875u : 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0855u; break;
        case 0x0855u:
            vm->cpu.ip = 0x0855u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0858u; break;
        case 0x0858u:
            vm->cpu.ip = 0x0858u;
            pc = pr_cc_l(&vm->cpu) ? 0x0875u : 0x085Au; break;
        case 0x085Au:
            vm->cpu.ip = 0x085Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0860u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            pc = pr_cc_g(&vm->cpu) ? 0x0875u : 0x0862u; break;
        case 0x0862u:
            vm->cpu.ip = 0x0862u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0865u; break;
        case 0x0865u:
            vm->cpu.ip = 0x0865u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x0868u; break;
        case 0x0868u:
            vm->cpu.ip = 0x0868u;
            pc = pr_cc_l(&vm->cpu) ? 0x0875u : 0x086Au; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x086Du; break;
        case 0x086Du:
            vm->cpu.ip = 0x086Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0870u; break;
        case 0x0870u:
            vm->cpu.ip = 0x0870u;
            pc = pr_cc_g(&vm->cpu) ? 0x0875u : 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pc = 0x098Du; break;
        case 0x0875u:
            vm->cpu.ip = 0x0875u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0878u; break;
        case 0x0878u:
            vm->cpu.ip = 0x0878u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0892u : 0x087Du; break;
        case 0x087Du:
            vm->cpu.ip = 0x087Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0880u; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0883u; break;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0890u : 0x0885u; break;
        case 0x0885u:
            vm->cpu.ip = 0x0885u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0889u; break;
        case 0x0889u:
            vm->cpu.ip = 0x0889u;
            pc = pr_cc_le(&vm->cpu) ? 0x0890u : 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            pc = 0x087Du; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            pc = 0x08ADu; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0895u; break;
        case 0x0895u:
            vm->cpu.ip = 0x0895u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0898u; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            pc = pr_cc_le(&vm->cpu) ? 0x08ADu : 0x089Au; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x08A0u; break;
        case 0x08A0u:
            vm->cpu.ip = 0x08A0u;
            pc = pr_cc_le(&vm->cpu) ? 0x08ADu : 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Eu); }
            pc = 0x08A6u; break;
        case 0x08A6u:
            vm->cpu.ip = 0x08A6u;
            pc = pr_cc_ge(&vm->cpu) ? 0x08ADu : 0x08A8u; break;
        case 0x08A8u:
            vm->cpu.ip = 0x08A8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            pc = 0x089Au; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x08B0u; break;
        case 0x08B0u:
            vm->cpu.ip = 0x08B0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            pc = pr_cc_ge(&vm->cpu) ? 0x08CAu : 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x08B8u; break;
        case 0x08B8u:
            vm->cpu.ip = 0x08B8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            pc = pr_cc_ge(&vm->cpu) ? 0x08C8u : 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x08C1u; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pc = pr_cc_le(&vm->cpu) ? 0x08C8u : 0x08C3u; break;
        case 0x08C3u:
            vm->cpu.ip = 0x08C3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x08C6u; break;
        case 0x08C6u:
            vm->cpu.ip = 0x08C6u;
            pc = 0x08B5u; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            pc = 0x08E5u; break;
        case 0x08CAu:
            vm->cpu.ip = 0x08CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            pc = pr_cc_le(&vm->cpu) ? 0x08E5u : 0x08D2u; break;
        case 0x08D2u:
            vm->cpu.ip = 0x08D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x08D8u; break;
        case 0x08D8u:
            vm->cpu.ip = 0x08D8u;
            pc = pr_cc_le(&vm->cpu) ? 0x08E5u : 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x15u); }
            pc = 0x08DEu; break;
        case 0x08DEu:
            vm->cpu.ip = 0x08DEu;
            pc = pr_cc_ge(&vm->cpu) ? 0x08E5u : 0x08E0u; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            pc = 0x08D2u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x08E8u; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            pr_vm_cbw(vm);
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08F4u; break;
        case 0x08F4u:
            vm->cpu.ip = 0x08F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            pr_vm_cbw(vm);
            pc = 0x08F8u; break;
        case 0x08F8u:
            vm->cpu.ip = 0x08F8u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x08FBu; break;
        case 0x08FBu:
            vm->cpu.ip = 0x08FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x0907u; break;
        case 0x0907u:
            vm->cpu.ip = 0x0907u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x090Fu; break;
        case 0x090Fu:
            vm->cpu.ip = 0x090Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0912u; break;
        case 0x0912u:
            vm->cpu.ip = 0x0912u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            pc = 0x091Bu; break;
        case 0x0918u:
            vm->cpu.ip = 0x0918u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x091Bu; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x091Fu; break;
        case 0x091Fu:
            vm->cpu.ip = 0x091Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0923u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x092Eu; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            pc = 0x0933u; break;
        case 0x0930u:
            vm->cpu.ip = 0x0930u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0936u; break;
        case 0x0936u:
            vm->cpu.ip = 0x0936u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x093Au; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x093Bu; break;
        case 0x093Bu:
            vm->cpu.ip = 0x093Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x093Eu; break;
        case 0x093Eu:
            vm->cpu.ip = 0x093Eu;
            pr_vm_cbw(vm);
            pc = 0x093Fu; break;
        case 0x093Fu:
            vm->cpu.ip = 0x093Fu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x0944u; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            pr_vm_cbw(vm);
            pc = 0x0945u; break;
        case 0x0945u:
            vm->cpu.ip = 0x0945u;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x0956u; break;
        case 0x0956u:
            vm->cpu.ip = 0x0956u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0958u; break;
        case 0x0958u:
            vm->cpu.ip = 0x0958u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x095Cu; break;
        case 0x095Cu:
            vm->cpu.ip = 0x095Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x095Eu; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2747u))));
            pc = 0x0962u; break;
        case 0x0962u:
            vm->cpu.ip = 0x0962u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0963u; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0965u; break;
        case 0x0965u:
            vm->cpu.ip = 0x0965u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0966u; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            st = pr_vm_call_far(vm, 0x096Bu, 0x03E9u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x096Bu:
            vm->cpu.ip = 0x096Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x03u))); }
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0972u; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0930u : 0x0978u; break;
        case 0x0978u:
            vm->cpu.ip = 0x0978u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x03u))); }
            pc = 0x097Cu; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x097Fu; break;
        case 0x097Fu:
            vm->cpu.ip = 0x097Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0918u : 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0986u; break;
        case 0x0986u:
            vm->cpu.ip = 0x0986u;
            st = pr_vm_call_near(vm, 0x0989u, 0x0068u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0989u:
            vm->cpu.ip = 0x0989u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x098Du; break;
        case 0x098Du:
            vm->cpu.ip = 0x098Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0990u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0992u; break;
        case 0x0992u:
            vm->cpu.ip = 0x0992u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0993u; break;
        case 0x0993u:
            vm->cpu.ip = 0x0993u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_07d4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_07d4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
