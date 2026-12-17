#include "poolrad/batch16a_vm.h"

/* OVL_0031_07F2: canonical_seg=0x0031 entry=0x07F2 reachable_end=0x0B3C (842 code B, 842 bound B) */
pr_vm_status pr_vm_body_ovl_0031_07f2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x07F2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x07F3u; break;
        case 0x07F3u:
            vm->cpu.ip = 0x07F3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0206u));
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x07FBu; break;
        case 0x07FBu:
            vm->cpu.ip = 0x07FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07FCu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x07FEu; break;
        case 0x07FEu:
            vm->cpu.ip = 0x07FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0801u; break;
        case 0x0801u:
            vm->cpu.ip = 0x0801u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFBu));
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            vm->cpu.di = (uint16_t)(0x07D6u);
            pc = 0x080Bu; break;
        case 0x080Bu:
            vm->cpu.ip = 0x080Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x080Du; break;
        case 0x080Du:
            vm->cpu.ip = 0x080Du;
            st = pr_vm_call_far(vm, 0x0812u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFBu));
            pc = 0x0816u; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0817u; break;
        case 0x0817u:
            vm->cpu.ip = 0x0817u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0818u; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x081Bu; break;
        case 0x081Bu:
            vm->cpu.ip = 0x081Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u))));
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0826u; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0829u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            st = pr_vm_call_far(vm, 0x082Eu, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x082Eu:
            vm->cpu.ip = 0x082Eu;
            st = pr_vm_call_far(vm, 0x0833u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            vm->cpu.di = (uint16_t)(0x07F0u);
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            st = pr_vm_call_far(vm, 0x083Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x083Du:
            vm->cpu.ip = 0x083Du;
            st = pr_vm_call_far(vm, 0x0842u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0842u:
            vm->cpu.ip = 0x0842u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0848u; break;
        case 0x0848u:
            vm->cpu.ip = 0x0848u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            st = pr_vm_call_near(vm, 0x084Cu, 0x0FC1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x084Cu:
            vm->cpu.ip = 0x084Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x084Eu; break;
        case 0x084Eu:
            vm->cpu.ip = 0x084Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0853u : 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pc = 0x0B36u; break;
        case 0x0853u:
            vm->cpu.ip = 0x0853u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0856u; break;
        case 0x0856u:
            vm->cpu.ip = 0x0856u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u))));
            pc = 0x085Fu; break;
        case 0x085Fu:
            vm->cpu.ip = 0x085Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0861u; break;
        case 0x0861u:
            vm->cpu.ip = 0x0861u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0863u; break;
        case 0x0863u:
            vm->cpu.ip = 0x0863u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0865u; break;
        case 0x0865u:
            vm->cpu.ip = 0x0865u;
            pc = pr_cc_g(&vm->cpu) ? 0x086Au : 0x0867u; break;
        case 0x0867u:
            vm->cpu.ip = 0x0867u;
            pc = 0x0B29u; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x086Du; break;
        case 0x086Du:
            vm->cpu.ip = 0x086Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0877u; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            pc = pr_cc_g(&vm->cpu) ? 0x087Cu : 0x0879u; break;
        case 0x0879u:
            vm->cpu.ip = 0x0879u;
            pc = 0x0B29u; break;
        case 0x087Cu:
            vm->cpu.ip = 0x087Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x087Fu; break;
        case 0x087Fu:
            vm->cpu.ip = 0x087Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0884u; break;
        case 0x0884u:
            vm->cpu.ip = 0x0884u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0889u; break;
        case 0x0889u:
            vm->cpu.ip = 0x0889u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0898u : 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0893u; break;
        case 0x0893u:
            vm->cpu.ip = 0x0893u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0898u : 0x0895u; break;
        case 0x0895u:
            vm->cpu.ip = 0x0895u;
            pc = 0x0B29u; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x089Bu; break;
        case 0x089Bu:
            vm->cpu.ip = 0x089Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x08A0u; break;
        case 0x08A0u:
            vm->cpu.ip = 0x08A0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x08A5u; break;
        case 0x08A5u:
            vm->cpu.ip = 0x08A5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08C7u : 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08AAu; break;
        case 0x08AAu:
            vm->cpu.ip = 0x08AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08ADu; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08B0u; break;
        case 0x08B0u:
            vm->cpu.ip = 0x08B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x08B9u; break;
        case 0x08B9u:
            vm->cpu.ip = 0x08B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            st = pr_vm_call_far(vm, 0x08C2u, 0x0068u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08C5u; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            pc = 0x091Fu; break;
        case 0x08C7u:
            vm->cpu.ip = 0x08C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08C9u; break;
        case 0x08C9u:
            vm->cpu.ip = 0x08C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08CAu; break;
        case 0x08CAu:
            vm->cpu.ip = 0x08CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x08CCu; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            st = pr_vm_call_far(vm, 0x08D2u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08D2u:
            vm->cpu.ip = 0x08D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08DEu; break;
        case 0x08DEu:
            vm->cpu.ip = 0x08DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x08E4u; break;
        case 0x08E4u:
            vm->cpu.ip = 0x08E4u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pr_vm_cwd(vm);
            pc = 0x08E6u; break;
        case 0x08E6u:
            vm->cpu.ip = 0x08E6u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x08EBu; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x08EEu; break;
        case 0x08EEu:
            vm->cpu.ip = 0x08EEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x08F3u; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08F5u; break;
        case 0x08F5u:
            vm->cpu.ip = 0x08F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08FDu; break;
        case 0x08FDu:
            vm->cpu.ip = 0x08FDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0910u : 0x0905u; break;
        case 0x0905u:
            vm->cpu.ip = 0x0905u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0908u; break;
        case 0x0908u:
            vm->cpu.ip = 0x0908u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x090Du; break;
        case 0x090Du:
            vm->cpu.ip = 0x090Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0913u; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0915u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            pr_vm_cwd(vm);
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x0919u; break;
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x091Bu; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x091Fu; break;
        case 0x091Fu:
            vm->cpu.ip = 0x091Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x0923u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x092Fu; break;
        case 0x092Fu:
            vm->cpu.ip = 0x092Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x097Cu : 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0935u; break;
        case 0x0935u:
            vm->cpu.ip = 0x0935u;
            pc = pr_cc_ne(&vm->cpu) ? 0x097Cu : 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x093Au; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x093Du; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0944u; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0945u; break;
        case 0x0945u:
            vm->cpu.ip = 0x0945u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0949u; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x094Bu; break;
        case 0x094Bu:
            vm->cpu.ip = 0x094Bu;
            st = pr_vm_call_near(vm, 0x094Eu, 0x0675u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            pc = pr_cc_ne(&vm->cpu) ? 0x097Cu : 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0955u; break;
        case 0x0955u:
            vm->cpu.ip = 0x0955u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0977u : 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0965u; break;
        case 0x0965u:
            vm->cpu.ip = 0x0965u;
            pc = pr_cc_e(&vm->cpu) ? 0x0977u : 0x0967u; break;
        case 0x0967u:
            vm->cpu.ip = 0x0967u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            st = pr_vm_call_far(vm, 0x0972u, 0x0068u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0975u; break;
        case 0x0975u:
            vm->cpu.ip = 0x0975u;
            pc = 0x097Au; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            pc = 0x092Bu; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0980u; break;
        case 0x0980u:
            vm->cpu.ip = 0x0980u;
            pc = pr_cc_e(&vm->cpu) ? 0x09ADu : 0x0982u; break;
        case 0x0982u:
            vm->cpu.ip = 0x0982u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x098Au; break;
        case 0x098Au:
            vm->cpu.ip = 0x098Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x098Fu; break;
        case 0x098Fu:
            vm->cpu.ip = 0x098Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0992u; break;
        case 0x0992u:
            vm->cpu.ip = 0x0992u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0997u; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0014u), (uint8_t)(0x00u));
            pc = 0x099Cu; break;
        case 0x099Cu:
            vm->cpu.ip = 0x099Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x099Fu; break;
        case 0x099Fu:
            vm->cpu.ip = 0x099Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09A2u; break;
        case 0x09A2u:
            vm->cpu.ip = 0x09A2u;
            st = pr_vm_call_far(vm, 0x09A7u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09AAu; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pc = 0x0A9Au; break;
        case 0x09ADu:
            vm->cpu.ip = 0x09ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x09B0u; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09B2u; break;
        case 0x09B2u:
            vm->cpu.ip = 0x09B2u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x09B4u; break;
        case 0x09B4u:
            vm->cpu.ip = 0x09B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09B7u; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x09BCu; break;
        case 0x09BCu:
            vm->cpu.ip = 0x09BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u))));
            pc = 0x09C0u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09C2u; break;
        case 0x09C2u:
            vm->cpu.ip = 0x09C2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x09C6u; break;
        case 0x09C6u:
            vm->cpu.ip = 0x09C6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x09C8u; break;
        case 0x09C8u:
            vm->cpu.ip = 0x09C8u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x09CAu; break;
        case 0x09CAu:
            vm->cpu.ip = 0x09CAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x09CCu; break;
        case 0x09CCu:
            vm->cpu.ip = 0x09CCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x09CEu; break;
        case 0x09CEu:
            vm->cpu.ip = 0x09CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x02AEu))));
            pc = 0x09D2u; break;
        case 0x09D2u:
            vm->cpu.ip = 0x09D2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09D4u; break;
        case 0x09D4u:
            vm->cpu.ip = 0x09D4u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x09D6u; break;
        case 0x09D6u:
            vm->cpu.ip = 0x09D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x09D9u; break;
        case 0x09D9u:
            vm->cpu.ip = 0x09D9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09DBu; break;
        case 0x09DBu:
            vm->cpu.ip = 0x09DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x09DDu; break;
        case 0x09DDu:
            vm->cpu.ip = 0x09DDu;
            pr_vm_cwd(vm);
            pc = 0x09DEu; break;
        case 0x09DEu:
            vm->cpu.ip = 0x09DEu;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x09E3u; break;
        case 0x09E3u:
            vm->cpu.ip = 0x09E3u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09E7u; break;
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x09EBu; break;
        case 0x09EBu:
            vm->cpu.ip = 0x09EBu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A0Au : 0x09EDu; break;
        case 0x09EDu:
            vm->cpu.ip = 0x09EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x09F0u; break;
        case 0x09F0u:
            vm->cpu.ip = 0x09F0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x09F5u; break;
        case 0x09F5u:
            vm->cpu.ip = 0x09F5u;
            pr_vm_cwd(vm);
            pc = 0x09F6u; break;
        case 0x09F6u:
            vm->cpu.ip = 0x09F6u;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x09F9u; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x09FCu; break;
        case 0x09FCu:
            vm->cpu.ip = 0x09FCu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x09FEu; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x443Cu))));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A03u; break;
        case 0x0A03u:
            vm->cpu.ip = 0x0A03u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0A05u; break;
        case 0x0A05u:
            vm->cpu.ip = 0x0A05u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A0Au : 0x0A07u; break;
        case 0x0A07u:
            vm->cpu.ip = 0x0A07u;
            pc = 0x0A88u; break;
        case 0x0A0Au:
            vm->cpu.ip = 0x0A0Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x443Du); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A0Eu; break;
        case 0x0A0Eu:
            vm->cpu.ip = 0x0A0Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A11u; break;
        case 0x0A11u:
            vm->cpu.ip = 0x0A11u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0A16u; break;
        case 0x0A16u:
            vm->cpu.ip = 0x0A16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u))));
            pc = 0x0A1Au; break;
        case 0x0A1Au:
            vm->cpu.ip = 0x0A1Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A1Cu; break;
        case 0x0A1Cu:
            vm->cpu.ip = 0x0A1Cu;
            pr_vm_cwd(vm);
            pc = 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            vm->cpu.cx = (uint16_t)(0x0006u);
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0A22u; break;
        case 0x0A22u:
            vm->cpu.ip = 0x0A22u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0A24u; break;
        case 0x0A24u:
            vm->cpu.ip = 0x0A24u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A27u; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0A2Cu; break;
        case 0x0A2Cu:
            vm->cpu.ip = 0x0A2Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A30u; break;
        case 0x0A30u:
            vm->cpu.ip = 0x0A30u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x443Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0A35u; break;
        case 0x0A35u:
            vm->cpu.ip = 0x0A35u;
            pc = pr_cc_be(&vm->cpu) ? 0x0A88u : 0x0A37u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A3Au; break;
        case 0x0A3Au:
            vm->cpu.ip = 0x0A3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0A3Fu; break;
        case 0x0A3Fu:
            vm->cpu.ip = 0x0A3Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0A41u; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x0A49u; break;
        case 0x0A49u:
            vm->cpu.ip = 0x0A49u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x443Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0A4Eu; break;
        case 0x0A4Eu:
            vm->cpu.ip = 0x0A4Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0A63u : 0x0A50u; break;
        case 0x0A50u:
            vm->cpu.ip = 0x0A50u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A53u; break;
        case 0x0A53u:
            vm->cpu.ip = 0x0A53u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0A58u; break;
        case 0x0A58u:
            vm->cpu.ip = 0x0A58u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pc = 0x0A88u; break;
        case 0x0A63u:
            vm->cpu.ip = 0x0A63u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A66u; break;
        case 0x0A66u:
            vm->cpu.ip = 0x0A66u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A69u; break;
        case 0x0A69u:
            vm->cpu.ip = 0x0A69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A6Cu; break;
        case 0x0A6Cu:
            vm->cpu.ip = 0x0A6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A6Fu; break;
        case 0x0A6Fu:
            vm->cpu.ip = 0x0A6Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0A71u; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A72u; break;
        case 0x0A72u:
            vm->cpu.ip = 0x0A72u;
            st = pr_vm_call_far(vm, 0x0A77u, 0x0068u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0A79u; break;
        case 0x0A79u:
            vm->cpu.ip = 0x0A79u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A88u : 0x0A7Bu; break;
        case 0x0A7Bu:
            vm->cpu.ip = 0x0A7Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A7Eu; break;
        case 0x0A7Eu:
            vm->cpu.ip = 0x0A7Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A81u; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A82u; break;
        case 0x0A82u:
            vm->cpu.ip = 0x0A82u;
            st = pr_vm_call_near(vm, 0x0A85u, 0x0F4Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A85u:
            vm->cpu.ip = 0x0A85u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A88u; break;
        case 0x0A88u:
            vm->cpu.ip = 0x0A88u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0A8Cu; break;
        case 0x0A8Cu:
            vm->cpu.ip = 0x0A8Cu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0A96u : 0x0A8Eu; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            pc = 0x0A9Au; break;
        case 0x0A96u:
            vm->cpu.ip = 0x0A96u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0A9Au; break;
        case 0x0A9Au:
            vm->cpu.ip = 0x0A9Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A9Eu; break;
        case 0x0A9Eu:
            vm->cpu.ip = 0x0A9Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0AA3u : 0x0AA0u; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            pc = 0x0B27u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0AA6u; break;
        case 0x0AA6u:
            vm->cpu.ip = 0x0AA6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AA9u; break;
        case 0x0AA9u:
            vm->cpu.ip = 0x0AA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0AACu; break;
        case 0x0AACu:
            vm->cpu.ip = 0x0AACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AADu; break;
        case 0x0AADu:
            vm->cpu.ip = 0x0AADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0AAFu; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0AB2u; break;
        case 0x0AB2u:
            vm->cpu.ip = 0x0AB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB3u; break;
        case 0x0AB3u:
            vm->cpu.ip = 0x0AB3u;
            st = pr_vm_call_far(vm, 0x0AB8u, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0ABBu; break;
        case 0x0ABBu:
            vm->cpu.ip = 0x0ABBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0ABEu; break;
        case 0x0ABEu:
            vm->cpu.ip = 0x0ABEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AC1u; break;
        case 0x0AC1u:
            vm->cpu.ip = 0x0AC1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0AC6u; break;
        case 0x0AC6u:
            vm->cpu.ip = 0x0AC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x0ACAu; break;
        case 0x0ACAu:
            vm->cpu.ip = 0x0ACAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ACBu; break;
        case 0x0ACBu:
            vm->cpu.ip = 0x0ACBu;
            st = pr_vm_call_far(vm, 0x0AD0u, 0x0068u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AD0u:
            vm->cpu.ip = 0x0AD0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0AD9u; break;
        case 0x0AD9u:
            vm->cpu.ip = 0x0AD9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AEBu : 0x0ADBu; break;
        case 0x0ADBu:
            vm->cpu.ip = 0x0ADBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0ADEu; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AE1u; break;
        case 0x0AE1u:
            vm->cpu.ip = 0x0AE1u;
            st = pr_vm_call_far(vm, 0x0AE6u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            pc = 0x0B27u; break;
        case 0x0AEBu:
            vm->cpu.ip = 0x0AEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AF4u; break;
        case 0x0AF4u:
            vm->cpu.ip = 0x0AF4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0AF9u; break;
        case 0x0AF9u:
            vm->cpu.ip = 0x0AF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x0AFDu; break;
        case 0x0AFDu:
            vm->cpu.ip = 0x0AFDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            st = pr_vm_call_far(vm, 0x0B03u, 0x0068u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B03u:
            vm->cpu.ip = 0x0B03u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B06u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B1Cu : 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B11u; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            st = pr_vm_call_far(vm, 0x0B19u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B1Cu; break;
        case 0x0B1Cu:
            vm->cpu.ip = 0x0B1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B1Fu; break;
        case 0x0B1Fu:
            vm->cpu.ip = 0x0B1Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B22u; break;
        case 0x0B22u:
            vm->cpu.ip = 0x0B22u;
            st = pr_vm_call_far(vm, 0x0B27u, 0x00B0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pc = 0x0B36u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B2Cu; break;
        case 0x0B2Cu:
            vm->cpu.ip = 0x0B2Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B2Fu; break;
        case 0x0B2Fu:
            vm->cpu.ip = 0x0B2Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B30u; break;
        case 0x0B30u:
            vm->cpu.ip = 0x0B30u;
            st = pr_vm_call_near(vm, 0x0B33u, 0x0F4Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B33u:
            vm->cpu.ip = 0x0B33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B36u; break;
        case 0x0B36u:
            vm->cpu.ip = 0x0B36u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_07f2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_07f2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
