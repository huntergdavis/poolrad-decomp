#include "poolrad/batch16a_vm.h"

/* OVL_002F_0880: canonical_seg=0x002F entry=0x0880 reachable_end=0x09B4 (308 code B, 351 bound B) */
pr_vm_status pr_vm_body_ovl_002f_0880(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0880u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0881u; break;
        case 0x0881u:
            vm->cpu.ip = 0x0881u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0883u; break;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Eu));
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0889u; break;
        case 0x0889u:
            vm->cpu.ip = 0x0889u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Cu; break;
        case 0x088Cu:
            vm->cpu.ip = 0x088Cu;
            st = pr_vm_call_far(vm, 0x0891u, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0891u:
            vm->cpu.ip = 0x0891u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DE3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0895u; break;
        case 0x0895u:
            vm->cpu.ip = 0x0895u;
            st = pr_vm_call_far(vm, 0x089Au, 0x0068u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x08A1u; break;
        case 0x08A1u:
            vm->cpu.ip = 0x08A1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x08A4u; break;
        case 0x08A4u:
            vm->cpu.ip = 0x08A4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x08B1u; break;
        case 0x08B1u:
            vm->cpu.ip = 0x08B1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0913u : 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B6u; break;
        case 0x08B6u:
            vm->cpu.ip = 0x08B6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08B9u; break;
        case 0x08B9u:
            vm->cpu.ip = 0x08B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08BCu; break;
        case 0x08BCu:
            vm->cpu.ip = 0x08BCu;
            st = pr_vm_call_far(vm, 0x08C1u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08C4u; break;
        case 0x08C4u:
            vm->cpu.ip = 0x08C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08C7u; break;
        case 0x08C7u:
            vm->cpu.ip = 0x08C7u;
            st = pr_vm_call_far(vm, 0x08CCu, 0x00B0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08CFu; break;
        case 0x08CFu:
            vm->cpu.ip = 0x08CFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08FBu : 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Eu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08E6u; break;
        case 0x08E6u:
            vm->cpu.ip = 0x08E6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x08EBu; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            pc = pr_cc_be(&vm->cpu) ? 0x08FBu : 0x08F2u; break;
        case 0x08F2u:
            vm->cpu.ip = 0x08F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08F5u; break;
        case 0x08F5u:
            vm->cpu.ip = 0x08F5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x06u));
            pc = 0x08FBu; break;
        case 0x08FBu:
            vm->cpu.ip = 0x08FBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x08FEu; break;
        case 0x08FEu:
            vm->cpu.ip = 0x08FEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0901u; break;
        case 0x0901u:
            vm->cpu.ip = 0x0901u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x090Eu; break;
        case 0x090Eu:
            vm->cpu.ip = 0x090Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0911u; break;
        case 0x0911u:
            vm->cpu.ip = 0x0911u;
            pc = 0x08ABu; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0915u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0917u; break;
        case 0x0917u:
            vm->cpu.ip = 0x0917u;
            st = pr_vm_call_near(vm, 0x091Au, 0x0FFFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x091Au:
            vm->cpu.ip = 0x091Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0932u : 0x091Eu; break;
        case 0x091Eu:
            vm->cpu.ip = 0x091Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE3u));
            pc = 0x0921u; break;
        case 0x0921u:
            vm->cpu.ip = 0x0921u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0922u; break;
        case 0x0922u:
            vm->cpu.ip = 0x0922u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0923u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            vm->cpu.di = (uint16_t)(0x0858u);
            pc = 0x0926u; break;
        case 0x0926u:
            vm->cpu.ip = 0x0926u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0928u; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            st = pr_vm_call_far(vm, 0x092Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            st = pr_vm_call_far(vm, 0x0932u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0932u:
            vm->cpu.ip = 0x0932u;
            st = pr_vm_call_far(vm, 0x0937u, 0x00BAu, 0x23DBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x093Bu; break;
        case 0x093Bu:
            vm->cpu.ip = 0x093Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x093Fu; break;
        case 0x093Fu:
            vm->cpu.ip = 0x093Fu;
            pr_vm_cbw(vm);
            pc = 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0944u; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x094Cu; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            pr_vm_cbw(vm);
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0951u; break;
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0953u; break;
        case 0x0953u:
            vm->cpu.ip = 0x0953u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0956u; break;
        case 0x0956u:
            vm->cpu.ip = 0x0956u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0957u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            st = pr_vm_call_far(vm, 0x095Cu, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x095Cu:
            vm->cpu.ip = 0x095Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6814u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            pc = pr_cc_e(&vm->cpu) ? 0x096Au : 0x0963u; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6815u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0971u : 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0971u; break;
        case 0x0971u:
            vm->cpu.ip = 0x0971u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6814u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pc = pr_cc_be(&vm->cpu) ? 0x09AEu : 0x0978u; break;
        case 0x0978u:
            vm->cpu.ip = 0x0978u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6815u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x097Du; break;
        case 0x097Du:
            vm->cpu.ip = 0x097Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x09AEu : 0x097Fu; break;
        case 0x097Fu:
            vm->cpu.ip = 0x097Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0984u; break;
        case 0x0984u:
            vm->cpu.ip = 0x0984u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09AEu : 0x0986u; break;
        case 0x0986u:
            vm->cpu.ip = 0x0986u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x0989u; break;
        case 0x0989u:
            vm->cpu.ip = 0x0989u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x098Au; break;
        case 0x098Au:
            vm->cpu.ip = 0x098Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            vm->cpu.di = (uint16_t)(0x086Fu);
            pc = 0x098Eu; break;
        case 0x098Eu:
            vm->cpu.ip = 0x098Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x098Fu; break;
        case 0x098Fu:
            vm->cpu.ip = 0x098Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0990u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            st = pr_vm_call_far(vm, 0x0995u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0997u; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0998u; break;
        case 0x0998u:
            vm->cpu.ip = 0x0998u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x099Bu; break;
        case 0x099Bu:
            vm->cpu.ip = 0x099Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x099Eu; break;
        case 0x099Eu:
            vm->cpu.ip = 0x099Eu;
            st = pr_vm_call_far(vm, 0x09A3u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09A3u:
            vm->cpu.ip = 0x09A3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09AEu : 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09AAu; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x09AEu; break;
        case 0x09AEu:
            vm->cpu.ip = 0x09AEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x09B0u; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_0880(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x002Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_002f_0880(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
