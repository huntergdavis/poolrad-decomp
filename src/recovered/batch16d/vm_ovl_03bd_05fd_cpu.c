#include "poolrad/batch16d_vm.h"

/* OVL_03BD_05FD: canonical_seg=0x03BD entry=0x05FD reachable_end=0x0DB4 (1975 code B, 2059 bound B) */
pr_vm_status pr_vm_body_ovl_03bd_05fd(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x05FDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x05FDu:
            vm->cpu.ip = 0x05FDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0018u));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AACu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pc = pr_cc_e(&vm->cpu) ? 0x061Du : 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x060Du; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0611u; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0612u; break;
        case 0x0612u:
            vm->cpu.ip = 0x0612u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0617u; break;
        case 0x0617u:
            vm->cpu.ip = 0x0617u;
            st = pr_vm_call_near(vm, 0x061Au, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            pc = 0x0DAEu; break;
        case 0x061Du:
            vm->cpu.ip = 0x061Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x061Eu; break;
        case 0x061Eu:
            vm->cpu.ip = 0x061Eu;
            st = pr_vm_call_near(vm, 0x0621u, 0x0174u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0624u; break;
        case 0x0624u:
            vm->cpu.ip = 0x0624u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0626u; break;
        case 0x0626u:
            vm->cpu.ip = 0x0626u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0006u));
            pc = 0x0629u; break;
        case 0x0629u:
            vm->cpu.ip = 0x0629u;
            pr_vm_cwd(vm);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0630u; break;
        case 0x0630u:
            vm->cpu.ip = 0x0630u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0633u; break;
        case 0x0633u:
            vm->cpu.ip = 0x0633u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x063Bu; break;
        case 0x063Bu:
            vm->cpu.ip = 0x063Bu;
            pr_vm_cwd(vm);
            pc = 0x063Cu; break;
        case 0x063Cu:
            vm->cpu.ip = 0x063Cu;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0641u; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0645u; break;
        case 0x0645u:
            vm->cpu.ip = 0x0645u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0648u; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x064Cu; break;
        case 0x064Cu:
            vm->cpu.ip = 0x064Cu;
            pr_vm_cwd(vm);
            pc = 0x064Du; break;
        case 0x064Du:
            vm->cpu.ip = 0x064Du;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x0650u; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            pr_vm_cbw(vm);
            pc = 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x065Du; break;
        case 0x065Du:
            vm->cpu.ip = 0x065Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0660u; break;
        case 0x0660u:
            vm->cpu.ip = 0x0660u;
            pr_vm_cbw(vm);
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x0664u; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            pr_vm_cbw(vm);
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0676u; break;
        case 0x0676u:
            vm->cpu.ip = 0x0676u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0678u; break;
        case 0x0678u:
            vm->cpu.ip = 0x0678u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x067Au; break;
        case 0x067Au:
            vm->cpu.ip = 0x067Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x067Eu; break;
        case 0x067Eu:
            vm->cpu.ip = 0x067Eu;
            pr_vm_cbw(vm);
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x02u));
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0689u; break;
        case 0x0689u:
            vm->cpu.ip = 0x0689u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0696u; break;
        case 0x0696u:
            vm->cpu.ip = 0x0696u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u)));
            pc = 0x0699u; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x069Cu; break;
        case 0x069Cu:
            vm->cpu.ip = 0x069Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            pc = pr_cc_e(&vm->cpu) ? 0x06A6u : 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            pc = 0x0A19u; break;
        case 0x06A6u:
            vm->cpu.ip = 0x06A6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x06ACu; break;
        case 0x06ACu:
            vm->cpu.ip = 0x06ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x06AFu; break;
        case 0x06AFu:
            vm->cpu.ip = 0x06AFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x06B8u; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x06BBu; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x06C3u; break;
        case 0x06C3u:
            vm->cpu.ip = 0x06C3u;
            pc = pr_cc_b(&vm->cpu) ? 0x06C8u : 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            pc = 0x07C7u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x06CBu; break;
        case 0x06CBu:
            vm->cpu.ip = 0x06CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06CCu; break;
        case 0x06CCu:
            vm->cpu.ip = 0x06CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06D0u; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06D4u; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06D5u; break;
        case 0x06D5u:
            vm->cpu.ip = 0x06D5u;
            st = pr_vm_call_near(vm, 0x06D8u, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x06DBu; break;
        case 0x06DBu:
            vm->cpu.ip = 0x06DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x06DEu; break;
        case 0x06DEu:
            vm->cpu.ip = 0x06DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DFu; break;
        case 0x06DFu:
            vm->cpu.ip = 0x06DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x06E2u; break;
        case 0x06E2u:
            vm->cpu.ip = 0x06E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E3u; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06E4u; break;
        case 0x06E4u:
            vm->cpu.ip = 0x06E4u;
            st = pr_vm_call_near(vm, 0x06E7u, 0x031Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E7u:
            vm->cpu.ip = 0x06E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0703u : 0x06EBu; break;
        case 0x06EBu:
            vm->cpu.ip = 0x06EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x06EEu; break;
        case 0x06EEu:
            vm->cpu.ip = 0x06EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06F3u; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x06F6u; break;
        case 0x06F6u:
            vm->cpu.ip = 0x06F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06F8u; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            st = pr_vm_call_near(vm, 0x06FBu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0703u : 0x06FFu; break;
        case 0x06FFu:
            vm->cpu.ip = 0x06FFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pc = pr_cc_e(&vm->cpu) ? 0x0744u : 0x0709u; break;
        case 0x0709u:
            vm->cpu.ip = 0x0709u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pc = pr_cc_be(&vm->cpu) ? 0x0726u : 0x070Fu; break;
        case 0x070Fu:
            vm->cpu.ip = 0x070Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CBCu)));
            pc = 0x0712u; break;
        case 0x0712u:
            vm->cpu.ip = 0x0712u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0716u; break;
        case 0x0716u:
            vm->cpu.ip = 0x0716u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0717u; break;
        case 0x0717u:
            vm->cpu.ip = 0x0717u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CD0u))));
            pc = 0x071Au; break;
        case 0x071Au:
            vm->cpu.ip = 0x071Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x071Bu; break;
        case 0x071Bu:
            vm->cpu.ip = 0x071Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x071Fu; break;
        case 0x071Fu:
            vm->cpu.ip = 0x071Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x0721u; break;
        case 0x0721u:
            vm->cpu.ip = 0x0721u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0722u; break;
        case 0x0722u:
            vm->cpu.ip = 0x0722u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            st = pr_vm_call_near(vm, 0x0726u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x072Cu; break;
        case 0x072Cu:
            vm->cpu.ip = 0x072Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CAAu)));
            pc = 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0732u; break;
        case 0x0732u:
            vm->cpu.ip = 0x0732u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0733u; break;
        case 0x0733u:
            vm->cpu.ip = 0x0733u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CBEu))));
            pc = 0x0736u; break;
        case 0x0736u:
            vm->cpu.ip = 0x0736u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x073Au; break;
        case 0x073Au:
            vm->cpu.ip = 0x073Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x073Du; break;
        case 0x073Du:
            vm->cpu.ip = 0x073Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x073Fu; break;
        case 0x073Fu:
            vm->cpu.ip = 0x073Fu;
            st = pr_vm_call_near(vm, 0x0742u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            pc = 0x0799u; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0748u; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            pc = pr_cc_be(&vm->cpu) ? 0x0795u : 0x074Au; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x074Du; break;
        case 0x074Du:
            vm->cpu.ip = 0x074Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x074Fu; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0751u; break;
        case 0x0751u:
            vm->cpu.ip = 0x0751u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0755u; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            pr_vm_cbw(vm);
            pc = 0x0756u; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x075Du; break;
        case 0x075Du:
            vm->cpu.ip = 0x075Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0761u; break;
        case 0x0761u:
            vm->cpu.ip = 0x0761u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0763u; break;
        case 0x0763u:
            vm->cpu.ip = 0x0763u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0769u; break;
        case 0x0769u:
            vm->cpu.ip = 0x0769u;
            pr_vm_cbw(vm);
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x076Cu; break;
        case 0x076Cu:
            vm->cpu.ip = 0x076Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0771u; break;
        case 0x0771u:
            vm->cpu.ip = 0x0771u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0775u; break;
        case 0x0775u:
            vm->cpu.ip = 0x0775u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0776u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0777u; break;
        case 0x0777u:
            vm->cpu.ip = 0x0777u;
            st = pr_vm_call_near(vm, 0x077Au, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x077Au:
            vm->cpu.ip = 0x077Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0795u : 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CBCu)));
            pc = 0x0781u; break;
        case 0x0781u:
            vm->cpu.ip = 0x0781u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0784u; break;
        case 0x0784u:
            vm->cpu.ip = 0x0784u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0785u; break;
        case 0x0785u:
            vm->cpu.ip = 0x0785u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CD0u))));
            pc = 0x0789u; break;
        case 0x0789u:
            vm->cpu.ip = 0x0789u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x078Au; break;
        case 0x078Au:
            vm->cpu.ip = 0x078Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x078Du; break;
        case 0x078Du:
            vm->cpu.ip = 0x078Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x078Eu; break;
        case 0x078Eu:
            vm->cpu.ip = 0x078Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0791u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            st = pr_vm_call_near(vm, 0x0795u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x079Cu; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u))); }
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x07A3u; break;
        case 0x07A3u:
            vm->cpu.ip = 0x07A3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07A5u; break;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x07ABu; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            pr_vm_cbw(vm);
            pc = 0x07ACu; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x07B5u; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x07B9u; break;
        case 0x07B9u:
            vm->cpu.ip = 0x07B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x07BDu; break;
        case 0x07BDu:
            vm->cpu.ip = 0x07BDu;
            pr_vm_cbw(vm);
            pc = 0x07BEu; break;
        case 0x07BEu:
            vm->cpu.ip = 0x07BEu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x07C1u; break;
        case 0x07C1u:
            vm->cpu.ip = 0x07C1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x07C4u; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            pc = 0x06BFu; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x07CAu; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x07CDu; break;
        case 0x07CDu:
            vm->cpu.ip = 0x07CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x07D0u; break;
        case 0x07D0u:
            vm->cpu.ip = 0x07D0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x07D9u; break;
        case 0x07D9u:
            vm->cpu.ip = 0x07D9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x07DCu; break;
        case 0x07DCu:
            vm->cpu.ip = 0x07DCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x07E4u; break;
        case 0x07E4u:
            vm->cpu.ip = 0x07E4u;
            pc = pr_cc_b(&vm->cpu) ? 0x07E9u : 0x07E6u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            pc = 0x08E8u; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x07ECu; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x07F0u; break;
        case 0x07F0u:
            vm->cpu.ip = 0x07F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07F1u; break;
        case 0x07F1u:
            vm->cpu.ip = 0x07F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x07F4u; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            st = pr_vm_call_near(vm, 0x07F9u, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07FCu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0800u; break;
        case 0x0800u:
            vm->cpu.ip = 0x0800u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0804u; break;
        case 0x0804u:
            vm->cpu.ip = 0x0804u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0805u; break;
        case 0x0805u:
            vm->cpu.ip = 0x0805u;
            st = pr_vm_call_near(vm, 0x0808u, 0x031Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x080Au; break;
        case 0x080Au:
            vm->cpu.ip = 0x080Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0824u : 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0810u; break;
        case 0x0810u:
            vm->cpu.ip = 0x0810u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0814u; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0817u; break;
        case 0x0817u:
            vm->cpu.ip = 0x0817u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0818u; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            st = pr_vm_call_near(vm, 0x081Cu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x081Eu; break;
        case 0x081Eu:
            vm->cpu.ip = 0x081Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0824u : 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            pc = pr_cc_e(&vm->cpu) ? 0x0865u : 0x082Au; break;
        case 0x082Au:
            vm->cpu.ip = 0x082Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x082Eu; break;
        case 0x082Eu:
            vm->cpu.ip = 0x082Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0847u : 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CBCu)));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CD0u))));
            pc = 0x083Bu; break;
        case 0x083Bu:
            vm->cpu.ip = 0x083Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x083Cu; break;
        case 0x083Cu:
            vm->cpu.ip = 0x083Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0840u; break;
        case 0x0840u:
            vm->cpu.ip = 0x0840u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x0842u; break;
        case 0x0842u:
            vm->cpu.ip = 0x0842u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0843u; break;
        case 0x0843u:
            vm->cpu.ip = 0x0843u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0844u; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            st = pr_vm_call_near(vm, 0x0847u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x084Au; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x084Du; break;
        case 0x084Du:
            vm->cpu.ip = 0x084Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CAAu)));
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0853u; break;
        case 0x0853u:
            vm->cpu.ip = 0x0853u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0854u; break;
        case 0x0854u:
            vm->cpu.ip = 0x0854u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CBEu))));
            pc = 0x0857u; break;
        case 0x0857u:
            vm->cpu.ip = 0x0857u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0858u; break;
        case 0x0858u:
            vm->cpu.ip = 0x0858u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x085Cu; break;
        case 0x085Cu:
            vm->cpu.ip = 0x085Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x085Eu; break;
        case 0x085Eu:
            vm->cpu.ip = 0x085Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x085Fu; break;
        case 0x085Fu:
            vm->cpu.ip = 0x085Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0860u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            st = pr_vm_call_near(vm, 0x0863u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0863u:
            vm->cpu.ip = 0x0863u;
            pc = 0x08BAu; break;
        case 0x0865u:
            vm->cpu.ip = 0x0865u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0869u; break;
        case 0x0869u:
            vm->cpu.ip = 0x0869u;
            pc = pr_cc_be(&vm->cpu) ? 0x08B6u : 0x086Bu; break;
        case 0x086Bu:
            vm->cpu.ip = 0x086Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x086Eu; break;
        case 0x086Eu:
            vm->cpu.ip = 0x086Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0870u; break;
        case 0x0870u:
            vm->cpu.ip = 0x0870u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0876u; break;
        case 0x0876u:
            vm->cpu.ip = 0x0876u;
            pr_vm_cbw(vm);
            pc = 0x0877u; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0879u; break;
        case 0x0879u:
            vm->cpu.ip = 0x0879u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x087Cu; break;
        case 0x087Cu:
            vm->cpu.ip = 0x087Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x087Eu; break;
        case 0x087Eu:
            vm->cpu.ip = 0x087Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x087Fu; break;
        case 0x087Fu:
            vm->cpu.ip = 0x087Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0884u; break;
        case 0x0884u:
            vm->cpu.ip = 0x0884u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            pr_vm_cbw(vm);
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x088Du; break;
        case 0x088Du:
            vm->cpu.ip = 0x088Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0892u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0893u; break;
        case 0x0893u:
            vm->cpu.ip = 0x0893u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0896u; break;
        case 0x0896u:
            vm->cpu.ip = 0x0896u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0897u; break;
        case 0x0897u:
            vm->cpu.ip = 0x0897u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0898u; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            st = pr_vm_call_near(vm, 0x089Bu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x089Bu:
            vm->cpu.ip = 0x089Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            pc = pr_cc_e(&vm->cpu) ? 0x08B6u : 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CBCu)));
            pc = 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x08A5u; break;
        case 0x08A5u:
            vm->cpu.ip = 0x08A5u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x08A6u; break;
        case 0x08A6u:
            vm->cpu.ip = 0x08A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CD0u))));
            pc = 0x08AAu; break;
        case 0x08AAu:
            vm->cpu.ip = 0x08AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x08B1u; break;
        case 0x08B1u:
            vm->cpu.ip = 0x08B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B2u; break;
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            st = pr_vm_call_near(vm, 0x08B6u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08B6u:
            vm->cpu.ip = 0x08B6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x08BAu; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u))); }
            pc = 0x08C1u; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x08C4u; break;
        case 0x08C4u:
            vm->cpu.ip = 0x08C4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08C6u; break;
        case 0x08C6u:
            vm->cpu.ip = 0x08C6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x08C8u; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x08CCu; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            pr_vm_cbw(vm);
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x08D3u; break;
        case 0x08D3u:
            vm->cpu.ip = 0x08D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08D8u; break;
        case 0x08D8u:
            vm->cpu.ip = 0x08D8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x08DEu; break;
        case 0x08DEu:
            vm->cpu.ip = 0x08DEu;
            pr_vm_cbw(vm);
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pc = 0x07E0u; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x08EBu; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x08EEu; break;
        case 0x08EEu:
            vm->cpu.ip = 0x08EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x08F1u; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x08F4u; break;
        case 0x08F4u:
            vm->cpu.ip = 0x08F4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x08F8u; break;
        case 0x08F8u:
            vm->cpu.ip = 0x08F8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x08FDu; break;
        case 0x08FDu:
            vm->cpu.ip = 0x08FDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0901u; break;
        case 0x0901u:
            vm->cpu.ip = 0x0901u;
            pc = pr_cc_ae(&vm->cpu) ? 0x097Fu : 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0907u; break;
        case 0x0907u:
            vm->cpu.ip = 0x0907u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x090Eu; break;
        case 0x090Eu:
            vm->cpu.ip = 0x090Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x090Fu; break;
        case 0x090Fu:
            vm->cpu.ip = 0x090Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            st = pr_vm_call_near(vm, 0x0913u, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x091Au; break;
        case 0x091Au:
            vm->cpu.ip = 0x091Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0951u : 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0920u; break;
        case 0x0920u:
            vm->cpu.ip = 0x0920u;
            pc = pr_cc_ne(&vm->cpu) ? 0x093Au : 0x0922u; break;
        case 0x0922u:
            vm->cpu.ip = 0x0922u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CACu)));
            pc = 0x0925u; break;
        case 0x0925u:
            vm->cpu.ip = 0x0925u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0928u; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0929u; break;
        case 0x0929u:
            vm->cpu.ip = 0x0929u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC0u))));
            pc = 0x092Cu; break;
        case 0x092Cu:
            vm->cpu.ip = 0x092Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x0930u; break;
        case 0x0930u:
            vm->cpu.ip = 0x0930u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0934u; break;
        case 0x0934u:
            vm->cpu.ip = 0x0934u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0935u; break;
        case 0x0935u:
            vm->cpu.ip = 0x0935u;
            st = pr_vm_call_near(vm, 0x0938u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0938u:
            vm->cpu.ip = 0x0938u;
            pc = 0x0951u; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CACu)));
            pc = 0x093Du; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC0u))));
            pc = 0x0945u; break;
        case 0x0945u:
            vm->cpu.ip = 0x0945u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0946u; break;
        case 0x0946u:
            vm->cpu.ip = 0x0946u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x0949u; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x094Cu; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            st = pr_vm_call_near(vm, 0x0951u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u))); }
            pc = 0x0958u; break;
        case 0x0958u:
            vm->cpu.ip = 0x0958u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x095Bu; break;
        case 0x095Bu:
            vm->cpu.ip = 0x095Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x095Du; break;
        case 0x095Du:
            vm->cpu.ip = 0x095Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0963u; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            pr_vm_cbw(vm);
            pc = 0x0964u; break;
        case 0x0964u:
            vm->cpu.ip = 0x0964u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0967u; break;
        case 0x0967u:
            vm->cpu.ip = 0x0967u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0971u; break;
        case 0x0971u:
            vm->cpu.ip = 0x0971u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0975u; break;
        case 0x0975u:
            vm->cpu.ip = 0x0975u;
            pr_vm_cbw(vm);
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0979u; break;
        case 0x0979u:
            vm->cpu.ip = 0x0979u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x097Cu; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            pc = 0x08FDu; break;
        case 0x097Fu:
            vm->cpu.ip = 0x097Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0982u; break;
        case 0x0982u:
            vm->cpu.ip = 0x0982u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0988u; break;
        case 0x0988u:
            vm->cpu.ip = 0x0988u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x098Fu; break;
        case 0x098Fu:
            vm->cpu.ip = 0x098Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0991u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0994u; break;
        case 0x0994u:
            vm->cpu.ip = 0x0994u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0998u; break;
        case 0x0998u:
            vm->cpu.ip = 0x0998u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0A16u : 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x099Eu; break;
        case 0x099Eu:
            vm->cpu.ip = 0x099Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x09A1u; break;
        case 0x09A1u:
            vm->cpu.ip = 0x09A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A2u; break;
        case 0x09A2u:
            vm->cpu.ip = 0x09A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A6u; break;
        case 0x09A6u:
            vm->cpu.ip = 0x09A6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            st = pr_vm_call_near(vm, 0x09AAu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09ADu; break;
        case 0x09ADu:
            vm->cpu.ip = 0x09ADu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            pc = pr_cc_e(&vm->cpu) ? 0x09E8u : 0x09B3u; break;
        case 0x09B3u:
            vm->cpu.ip = 0x09B3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09B7u; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09D1u : 0x09B9u; break;
        case 0x09B9u:
            vm->cpu.ip = 0x09B9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CAEu)));
            pc = 0x09BCu; break;
        case 0x09BCu:
            vm->cpu.ip = 0x09BCu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x09BFu; break;
        case 0x09BFu:
            vm->cpu.ip = 0x09BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C0u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC2u))));
            pc = 0x09C3u; break;
        case 0x09C3u:
            vm->cpu.ip = 0x09C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x09C7u; break;
        case 0x09C7u:
            vm->cpu.ip = 0x09C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C8u; break;
        case 0x09C8u:
            vm->cpu.ip = 0x09C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x09CAu; break;
        case 0x09CAu:
            vm->cpu.ip = 0x09CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09CBu; break;
        case 0x09CBu:
            vm->cpu.ip = 0x09CBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09CCu; break;
        case 0x09CCu:
            vm->cpu.ip = 0x09CCu;
            st = pr_vm_call_near(vm, 0x09CFu, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            pc = 0x09E8u; break;
        case 0x09D1u:
            vm->cpu.ip = 0x09D1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CAEu)));
            pc = 0x09D4u; break;
        case 0x09D4u:
            vm->cpu.ip = 0x09D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09D9u; break;
        case 0x09D9u:
            vm->cpu.ip = 0x09D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC2u))));
            pc = 0x09DCu; break;
        case 0x09DCu:
            vm->cpu.ip = 0x09DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09DDu; break;
        case 0x09DDu:
            vm->cpu.ip = 0x09DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x09E0u; break;
        case 0x09E0u:
            vm->cpu.ip = 0x09E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x09E3u; break;
        case 0x09E3u:
            vm->cpu.ip = 0x09E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09E5u; break;
        case 0x09E5u:
            vm->cpu.ip = 0x09E5u;
            st = pr_vm_call_near(vm, 0x09E8u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09E8u:
            vm->cpu.ip = 0x09E8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x09EBu; break;
        case 0x09EBu:
            vm->cpu.ip = 0x09EBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0002u))); }
            pc = 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09F6u; break;
        case 0x09F6u:
            vm->cpu.ip = 0x09F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x09FAu; break;
        case 0x09FAu:
            vm->cpu.ip = 0x09FAu;
            pr_vm_cbw(vm);
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x09FEu; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A06u; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pr_vm_cbw(vm);
            pc = 0x0A0Du; break;
        case 0x0A0Du:
            vm->cpu.ip = 0x0A0Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0A10u; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A13u; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            pc = 0x0994u; break;
        case 0x0A16u:
            vm->cpu.ip = 0x0A16u;
            pc = 0x0D7Au; break;
        case 0x0A19u:
            vm->cpu.ip = 0x0A19u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0A1Bu; break;
        case 0x0A1Bu:
            vm->cpu.ip = 0x0A1Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A20u : 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            pc = 0x0BEFu; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A25u; break;
        case 0x0A25u:
            vm->cpu.ip = 0x0A25u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A27u; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0A2Bu; break;
        case 0x0A2Bu:
            vm->cpu.ip = 0x0A2Bu;
            pr_vm_cbw(vm);
            pc = 0x0A2Cu; break;
        case 0x0A2Cu:
            vm->cpu.ip = 0x0A2Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0A2Fu; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0A35u; break;
        case 0x0A35u:
            vm->cpu.ip = 0x0A35u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A37u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A39u; break;
        case 0x0A39u:
            vm->cpu.ip = 0x0A39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0A3Du; break;
        case 0x0A3Du:
            vm->cpu.ip = 0x0A3Du;
            pr_vm_cbw(vm);
            pc = 0x0A3Eu; break;
        case 0x0A3Eu:
            vm->cpu.ip = 0x0A3Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0A41u; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A44u; break;
        case 0x0A44u:
            vm->cpu.ip = 0x0A44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A49u; break;
        case 0x0A49u:
            vm->cpu.ip = 0x0A49u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0A4Fu; break;
        case 0x0A4Fu:
            vm->cpu.ip = 0x0A4Fu;
            pr_vm_cbw(vm);
            pc = 0x0A50u; break;
        case 0x0A50u:
            vm->cpu.ip = 0x0A50u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0A53u; break;
        case 0x0A53u:
            vm->cpu.ip = 0x0A53u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A56u; break;
        case 0x0A56u:
            vm->cpu.ip = 0x0A56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0A59u; break;
        case 0x0A59u:
            vm->cpu.ip = 0x0A59u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A5Bu; break;
        case 0x0A5Bu:
            vm->cpu.ip = 0x0A5Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pr_vm_cbw(vm);
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0A65u; break;
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A68u; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x0A6Cu; break;
        case 0x0A6Cu:
            vm->cpu.ip = 0x0A6Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0xFFFAu));
            pc = 0x0A71u; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0A75u; break;
        case 0x0A75u:
            vm->cpu.ip = 0x0A75u;
            pc = pr_cc_b(&vm->cpu) ? 0x0A7Au : 0x0A77u; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            pc = 0x0B06u; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A7Eu; break;
        case 0x0A7Eu:
            vm->cpu.ip = 0x0A7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0A81u; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A82u; break;
        case 0x0A82u:
            vm->cpu.ip = 0x0A82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0A85u; break;
        case 0x0A85u:
            vm->cpu.ip = 0x0A85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A87u; break;
        case 0x0A87u:
            vm->cpu.ip = 0x0A87u;
            st = pr_vm_call_near(vm, 0x0A8Au, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A8Du; break;
        case 0x0A8Du:
            vm->cpu.ip = 0x0A8Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AA9u : 0x0A93u; break;
        case 0x0A93u:
            vm->cpu.ip = 0x0A93u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CB0u)));
            pc = 0x0A96u; break;
        case 0x0A96u:
            vm->cpu.ip = 0x0A96u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0A99u; break;
        case 0x0A99u:
            vm->cpu.ip = 0x0A99u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A9Au; break;
        case 0x0A9Au:
            vm->cpu.ip = 0x0A9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC4u))));
            pc = 0x0A9Du; break;
        case 0x0A9Du:
            vm->cpu.ip = 0x0A9Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A9Eu; break;
        case 0x0A9Eu:
            vm->cpu.ip = 0x0A9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x0AA1u; break;
        case 0x0AA1u:
            vm->cpu.ip = 0x0AA1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA2u; break;
        case 0x0AA2u:
            vm->cpu.ip = 0x0AA2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0AA4u; break;
        case 0x0AA4u:
            vm->cpu.ip = 0x0AA4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA5u; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AA6u; break;
        case 0x0AA6u:
            vm->cpu.ip = 0x0AA6u;
            st = pr_vm_call_near(vm, 0x0AA9u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AA9u:
            vm->cpu.ip = 0x0AA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0AACu; break;
        case 0x0AACu:
            vm->cpu.ip = 0x0AACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AADu; break;
        case 0x0AADu:
            vm->cpu.ip = 0x0AADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0AB4u; break;
        case 0x0AB4u:
            vm->cpu.ip = 0x0AB4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB5u; break;
        case 0x0AB5u:
            vm->cpu.ip = 0x0AB5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AB6u; break;
        case 0x0AB6u:
            vm->cpu.ip = 0x0AB6u;
            st = pr_vm_call_near(vm, 0x0AB9u, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0ABCu; break;
        case 0x0ABCu:
            vm->cpu.ip = 0x0ABCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0AC0u; break;
        case 0x0AC0u:
            vm->cpu.ip = 0x0AC0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AD8u : 0x0AC2u; break;
        case 0x0AC2u:
            vm->cpu.ip = 0x0AC2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CB2u)));
            pc = 0x0AC5u; break;
        case 0x0AC5u:
            vm->cpu.ip = 0x0AC5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0AC8u; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AC9u; break;
        case 0x0AC9u:
            vm->cpu.ip = 0x0AC9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC6u))));
            pc = 0x0ACCu; break;
        case 0x0ACCu:
            vm->cpu.ip = 0x0ACCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x0AD0u; break;
        case 0x0AD0u:
            vm->cpu.ip = 0x0AD0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AD1u; break;
        case 0x0AD1u:
            vm->cpu.ip = 0x0AD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AD4u; break;
        case 0x0AD4u:
            vm->cpu.ip = 0x0AD4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AD5u; break;
        case 0x0AD5u:
            vm->cpu.ip = 0x0AD5u;
            st = pr_vm_call_near(vm, 0x0AD8u, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0ADBu; break;
        case 0x0ADBu:
            vm->cpu.ip = 0x0ADBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0003u))); }
            pc = 0x0ADFu; break;
        case 0x0ADFu:
            vm->cpu.ip = 0x0ADFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0AE2u; break;
        case 0x0AE2u:
            vm->cpu.ip = 0x0AE2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0AE4u; break;
        case 0x0AE4u:
            vm->cpu.ip = 0x0AE4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0AE6u; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            pr_vm_cbw(vm);
            pc = 0x0AEBu; break;
        case 0x0AEBu:
            vm->cpu.ip = 0x0AEBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0AF4u; break;
        case 0x0AF4u:
            vm->cpu.ip = 0x0AF4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0AF6u; break;
        case 0x0AF6u:
            vm->cpu.ip = 0x0AF6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0AFCu; break;
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            pr_vm_cbw(vm);
            pc = 0x0AFDu; break;
        case 0x0AFDu:
            vm->cpu.ip = 0x0AFDu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0B00u; break;
        case 0x0B00u:
            vm->cpu.ip = 0x0B00u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B03u; break;
        case 0x0B03u:
            vm->cpu.ip = 0x0B03u;
            pc = 0x0A71u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0B09u; break;
        case 0x0B09u:
            vm->cpu.ip = 0x0B09u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B0Bu; break;
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B0Du; break;
        case 0x0B0Du:
            vm->cpu.ip = 0x0B0Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0B11u; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            pr_vm_cbw(vm);
            pc = 0x0B12u; break;
        case 0x0B12u:
            vm->cpu.ip = 0x0B12u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0B15u; break;
        case 0x0B15u:
            vm->cpu.ip = 0x0B15u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B18u; break;
        case 0x0B18u:
            vm->cpu.ip = 0x0B18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0B1Bu; break;
        case 0x0B1Bu:
            vm->cpu.ip = 0x0B1Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B1Du; break;
        case 0x0B1Du:
            vm->cpu.ip = 0x0B1Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B1Fu; break;
        case 0x0B1Fu:
            vm->cpu.ip = 0x0B1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0B23u; break;
        case 0x0B23u:
            vm->cpu.ip = 0x0B23u;
            pr_vm_cbw(vm);
            pc = 0x0B24u; break;
        case 0x0B24u:
            vm->cpu.ip = 0x0B24u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B2Au; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B2Fu; break;
        case 0x0B2Fu:
            vm->cpu.ip = 0x0B2Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B31u; break;
        case 0x0B31u:
            vm->cpu.ip = 0x0B31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0B35u; break;
        case 0x0B35u:
            vm->cpu.ip = 0x0B35u;
            pr_vm_cbw(vm);
            pc = 0x0B36u; break;
        case 0x0B36u:
            vm->cpu.ip = 0x0B36u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B3Cu; break;
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0B3Fu; break;
        case 0x0B3Fu:
            vm->cpu.ip = 0x0B3Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B41u; break;
        case 0x0B41u:
            vm->cpu.ip = 0x0B41u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B43u; break;
        case 0x0B43u:
            vm->cpu.ip = 0x0B43u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            pr_vm_cbw(vm);
            pc = 0x0B48u; break;
        case 0x0B48u:
            vm->cpu.ip = 0x0B48u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0B4Bu; break;
        case 0x0B4Bu:
            vm->cpu.ip = 0x0B4Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B4Eu; break;
        case 0x0B4Eu:
            vm->cpu.ip = 0x0B4Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x0B52u; break;
        case 0x0B52u:
            vm->cpu.ip = 0x0B52u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0x0006u));
            pc = 0x0B57u; break;
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0B5Bu; break;
        case 0x0B5Bu:
            vm->cpu.ip = 0x0B5Bu;
            pc = pr_cc_b(&vm->cpu) ? 0x0B60u : 0x0B5Du; break;
        case 0x0B5Du:
            vm->cpu.ip = 0x0B5Du;
            pc = 0x0BECu; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0B63u; break;
        case 0x0B63u:
            vm->cpu.ip = 0x0B63u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B64u; break;
        case 0x0B64u:
            vm->cpu.ip = 0x0B64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0B67u; break;
        case 0x0B67u:
            vm->cpu.ip = 0x0B67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B68u; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0B6Bu; break;
        case 0x0B6Bu:
            vm->cpu.ip = 0x0B6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B6Cu; break;
        case 0x0B6Cu:
            vm->cpu.ip = 0x0B6Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B6Du; break;
        case 0x0B6Du:
            vm->cpu.ip = 0x0B6Du;
            st = pr_vm_call_near(vm, 0x0B70u, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B70u:
            vm->cpu.ip = 0x0B70u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B77u; break;
        case 0x0B77u:
            vm->cpu.ip = 0x0B77u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B8Fu : 0x0B79u; break;
        case 0x0B79u:
            vm->cpu.ip = 0x0B79u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CB0u)));
            pc = 0x0B7Cu; break;
        case 0x0B7Cu:
            vm->cpu.ip = 0x0B7Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0B7Fu; break;
        case 0x0B7Fu:
            vm->cpu.ip = 0x0B7Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B80u; break;
        case 0x0B80u:
            vm->cpu.ip = 0x0B80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC4u))));
            pc = 0x0B83u; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B84u; break;
        case 0x0B84u:
            vm->cpu.ip = 0x0B84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x0B87u; break;
        case 0x0B87u:
            vm->cpu.ip = 0x0B87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B8Bu; break;
        case 0x0B8Bu:
            vm->cpu.ip = 0x0B8Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            st = pr_vm_call_near(vm, 0x0B8Fu, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B8Fu:
            vm->cpu.ip = 0x0B8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0B92u; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B93u; break;
        case 0x0B93u:
            vm->cpu.ip = 0x0B93u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0B96u; break;
        case 0x0B96u:
            vm->cpu.ip = 0x0B96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B97u; break;
        case 0x0B97u:
            vm->cpu.ip = 0x0B97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0B9Au; break;
        case 0x0B9Au:
            vm->cpu.ip = 0x0B9Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B9Bu; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B9Cu; break;
        case 0x0B9Cu:
            vm->cpu.ip = 0x0B9Cu;
            st = pr_vm_call_near(vm, 0x0B9Fu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BA2u; break;
        case 0x0BA2u:
            vm->cpu.ip = 0x0BA2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BA6u; break;
        case 0x0BA6u:
            vm->cpu.ip = 0x0BA6u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BBEu : 0x0BA8u; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CB4u)));
            pc = 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BAFu; break;
        case 0x0BAFu:
            vm->cpu.ip = 0x0BAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CC8u))));
            pc = 0x0BB2u; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BB3u; break;
        case 0x0BB3u:
            vm->cpu.ip = 0x0BB3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BB7u; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0BB9u; break;
        case 0x0BB9u:
            vm->cpu.ip = 0x0BB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BBAu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BBBu; break;
        case 0x0BBBu:
            vm->cpu.ip = 0x0BBBu;
            st = pr_vm_call_near(vm, 0x0BBEu, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BBEu:
            vm->cpu.ip = 0x0BBEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0BC1u; break;
        case 0x0BC1u:
            vm->cpu.ip = 0x0BC1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x0003u))); }
            pc = 0x0BC5u; break;
        case 0x0BC5u:
            vm->cpu.ip = 0x0BC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0BC8u; break;
        case 0x0BC8u:
            vm->cpu.ip = 0x0BC8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0BCCu; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0BD0u; break;
        case 0x0BD0u:
            vm->cpu.ip = 0x0BD0u;
            pr_vm_cbw(vm);
            pc = 0x0BD1u; break;
        case 0x0BD1u:
            vm->cpu.ip = 0x0BD1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0BD4u; break;
        case 0x0BD4u:
            vm->cpu.ip = 0x0BD4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BD7u; break;
        case 0x0BD7u:
            vm->cpu.ip = 0x0BD7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0BDAu; break;
        case 0x0BDAu:
            vm->cpu.ip = 0x0BDAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BDCu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0BDEu; break;
        case 0x0BDEu:
            vm->cpu.ip = 0x0BDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0BE2u; break;
        case 0x0BE2u:
            vm->cpu.ip = 0x0BE2u;
            pr_vm_cbw(vm);
            pc = 0x0BE3u; break;
        case 0x0BE3u:
            vm->cpu.ip = 0x0BE3u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0BE6u; break;
        case 0x0BE6u:
            vm->cpu.ip = 0x0BE6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BE9u; break;
        case 0x0BE9u:
            vm->cpu.ip = 0x0BE9u;
            pc = 0x0B57u; break;
        case 0x0BECu:
            vm->cpu.ip = 0x0BECu;
            pc = 0x0D7Au; break;
        case 0x0BEFu:
            vm->cpu.ip = 0x0BEFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0BF1u; break;
        case 0x0BF1u:
            vm->cpu.ip = 0x0BF1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BF6u : 0x0BF3u; break;
        case 0x0BF3u:
            vm->cpu.ip = 0x0BF3u;
            pc = 0x0D7Au; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BFBu; break;
        case 0x0BFBu:
            vm->cpu.ip = 0x0BFBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0BFDu; break;
        case 0x0BFDu:
            vm->cpu.ip = 0x0BFDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0C01u; break;
        case 0x0C01u:
            vm->cpu.ip = 0x0C01u;
            pr_vm_cbw(vm);
            pc = 0x0C02u; break;
        case 0x0C02u:
            vm->cpu.ip = 0x0C02u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0C05u; break;
        case 0x0C05u:
            vm->cpu.ip = 0x0C05u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C08u; break;
        case 0x0C08u:
            vm->cpu.ip = 0x0C08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0C0Bu; break;
        case 0x0C0Bu:
            vm->cpu.ip = 0x0C0Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C0Du; break;
        case 0x0C0Du:
            vm->cpu.ip = 0x0C0Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C0Fu; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0C13u; break;
        case 0x0C13u:
            vm->cpu.ip = 0x0C13u;
            pr_vm_cbw(vm);
            pc = 0x0C14u; break;
        case 0x0C14u:
            vm->cpu.ip = 0x0C14u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0C17u; break;
        case 0x0C17u:
            vm->cpu.ip = 0x0C17u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C1Au; break;
        case 0x0C1Au:
            vm->cpu.ip = 0x0C1Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x0C1Eu; break;
        case 0x0C1Eu:
            vm->cpu.ip = 0x0C1Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0xFFF9u));
            pc = 0x0C23u; break;
        case 0x0C23u:
            vm->cpu.ip = 0x0C23u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0C27u; break;
        case 0x0C27u:
            vm->cpu.ip = 0x0C27u;
            pc = pr_cc_b(&vm->cpu) ? 0x0C2Cu : 0x0C29u; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            pc = 0x0CB8u; break;
        case 0x0C2Cu:
            vm->cpu.ip = 0x0C2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0C2Fu; break;
        case 0x0C2Fu:
            vm->cpu.ip = 0x0C2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C30u; break;
        case 0x0C30u:
            vm->cpu.ip = 0x0C30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0C33u; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C34u; break;
        case 0x0C34u:
            vm->cpu.ip = 0x0C34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0C37u; break;
        case 0x0C37u:
            vm->cpu.ip = 0x0C37u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C39u; break;
        case 0x0C39u:
            vm->cpu.ip = 0x0C39u;
            st = pr_vm_call_near(vm, 0x0C3Cu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C3Cu:
            vm->cpu.ip = 0x0C3Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C3Fu; break;
        case 0x0C3Fu:
            vm->cpu.ip = 0x0C3Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C43u; break;
        case 0x0C43u:
            vm->cpu.ip = 0x0C43u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C5Bu : 0x0C45u; break;
        case 0x0C45u:
            vm->cpu.ip = 0x0C45u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CB6u)));
            pc = 0x0C48u; break;
        case 0x0C48u:
            vm->cpu.ip = 0x0C48u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0C4Bu; break;
        case 0x0C4Bu:
            vm->cpu.ip = 0x0C4Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C4Cu; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CCAu))));
            pc = 0x0C4Fu; break;
        case 0x0C4Fu:
            vm->cpu.ip = 0x0C4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C50u; break;
        case 0x0C50u:
            vm->cpu.ip = 0x0C50u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x0C53u; break;
        case 0x0C53u:
            vm->cpu.ip = 0x0C53u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C54u; break;
        case 0x0C54u:
            vm->cpu.ip = 0x0C54u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x0C56u; break;
        case 0x0C56u:
            vm->cpu.ip = 0x0C56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C57u; break;
        case 0x0C57u:
            vm->cpu.ip = 0x0C57u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C58u; break;
        case 0x0C58u:
            vm->cpu.ip = 0x0C58u;
            st = pr_vm_call_near(vm, 0x0C5Bu, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C5Bu:
            vm->cpu.ip = 0x0C5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0C5Eu; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C5Fu; break;
        case 0x0C5Fu:
            vm->cpu.ip = 0x0C5Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0C62u; break;
        case 0x0C62u:
            vm->cpu.ip = 0x0C62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C63u; break;
        case 0x0C63u:
            vm->cpu.ip = 0x0C63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0C66u; break;
        case 0x0C66u:
            vm->cpu.ip = 0x0C66u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C67u; break;
        case 0x0C67u:
            vm->cpu.ip = 0x0C67u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C68u; break;
        case 0x0C68u:
            vm->cpu.ip = 0x0C68u;
            st = pr_vm_call_near(vm, 0x0C6Bu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C6Eu; break;
        case 0x0C6Eu:
            vm->cpu.ip = 0x0C6Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C72u; break;
        case 0x0C72u:
            vm->cpu.ip = 0x0C72u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C8Au : 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CB8u)));
            pc = 0x0C77u; break;
        case 0x0C77u:
            vm->cpu.ip = 0x0C77u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C7Bu; break;
        case 0x0C7Bu:
            vm->cpu.ip = 0x0C7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CCCu))));
            pc = 0x0C7Eu; break;
        case 0x0C7Eu:
            vm->cpu.ip = 0x0C7Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C7Fu; break;
        case 0x0C7Fu:
            vm->cpu.ip = 0x0C7Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x0C82u; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x0C85u; break;
        case 0x0C85u:
            vm->cpu.ip = 0x0C85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C86u; break;
        case 0x0C86u:
            vm->cpu.ip = 0x0C86u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C87u; break;
        case 0x0C87u:
            vm->cpu.ip = 0x0C87u;
            st = pr_vm_call_near(vm, 0x0C8Au, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C8Du; break;
        case 0x0C8Du:
            vm->cpu.ip = 0x0C8Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0007u))); }
            pc = 0x0C91u; break;
        case 0x0C91u:
            vm->cpu.ip = 0x0C91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0C94u; break;
        case 0x0C94u:
            vm->cpu.ip = 0x0C94u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C96u; break;
        case 0x0C96u:
            vm->cpu.ip = 0x0C96u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C98u; break;
        case 0x0C98u:
            vm->cpu.ip = 0x0C98u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0C9Cu; break;
        case 0x0C9Cu:
            vm->cpu.ip = 0x0C9Cu;
            pr_vm_cbw(vm);
            pc = 0x0C9Du; break;
        case 0x0C9Du:
            vm->cpu.ip = 0x0C9Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CA3u; break;
        case 0x0CA3u:
            vm->cpu.ip = 0x0CA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0CA6u; break;
        case 0x0CA6u:
            vm->cpu.ip = 0x0CA6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CA8u; break;
        case 0x0CA8u:
            vm->cpu.ip = 0x0CA8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0CAAu; break;
        case 0x0CAAu:
            vm->cpu.ip = 0x0CAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0CAEu; break;
        case 0x0CAEu:
            vm->cpu.ip = 0x0CAEu;
            pr_vm_cbw(vm);
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0CB2u; break;
        case 0x0CB2u:
            vm->cpu.ip = 0x0CB2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CB5u; break;
        case 0x0CB5u:
            vm->cpu.ip = 0x0CB5u;
            pc = 0x0C23u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0CBBu; break;
        case 0x0CBBu:
            vm->cpu.ip = 0x0CBBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CBDu; break;
        case 0x0CBDu:
            vm->cpu.ip = 0x0CBDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            pr_vm_cbw(vm);
            pc = 0x0CC4u; break;
        case 0x0CC4u:
            vm->cpu.ip = 0x0CC4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0CC7u; break;
        case 0x0CC7u:
            vm->cpu.ip = 0x0CC7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CCAu; break;
        case 0x0CCAu:
            vm->cpu.ip = 0x0CCAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0CD1u; break;
        case 0x0CD1u:
            vm->cpu.ip = 0x0CD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0CD5u; break;
        case 0x0CD5u:
            vm->cpu.ip = 0x0CD5u;
            pr_vm_cbw(vm);
            pc = 0x0CD6u; break;
        case 0x0CD6u:
            vm->cpu.ip = 0x0CD6u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0CD9u; break;
        case 0x0CD9u:
            vm->cpu.ip = 0x0CD9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CDCu; break;
        case 0x0CDCu:
            vm->cpu.ip = 0x0CDCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x00u));
            pc = 0x0CE0u; break;
        case 0x0CE0u:
            vm->cpu.ip = 0x0CE0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0x0007u));
            pc = 0x0CE5u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0CE9u; break;
        case 0x0CE9u:
            vm->cpu.ip = 0x0CE9u;
            pc = pr_cc_b(&vm->cpu) ? 0x0CEEu : 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pc = 0x0D7Au; break;
        case 0x0CEEu:
            vm->cpu.ip = 0x0CEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF2u; break;
        case 0x0CF2u:
            vm->cpu.ip = 0x0CF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0CF5u; break;
        case 0x0CF5u:
            vm->cpu.ip = 0x0CF5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF6u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0CF9u; break;
        case 0x0CF9u:
            vm->cpu.ip = 0x0CF9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CFAu; break;
        case 0x0CFAu:
            vm->cpu.ip = 0x0CFAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CFBu; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            st = pr_vm_call_near(vm, 0x0CFEu, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CFEu:
            vm->cpu.ip = 0x0CFEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D05u; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D1Du : 0x0D07u; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CB6u)));
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0D0Du; break;
        case 0x0D0Du:
            vm->cpu.ip = 0x0D0Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CCAu))));
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D12u; break;
        case 0x0D12u:
            vm->cpu.ip = 0x0D12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x0D15u; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D16u; break;
        case 0x0D16u:
            vm->cpu.ip = 0x0D16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x0D18u; break;
        case 0x0D18u:
            vm->cpu.ip = 0x0D18u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D19u; break;
        case 0x0D19u:
            vm->cpu.ip = 0x0D19u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D1Au; break;
        case 0x0D1Au:
            vm->cpu.ip = 0x0D1Au;
            st = pr_vm_call_near(vm, 0x0D1Du, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0D20u; break;
        case 0x0D20u:
            vm->cpu.ip = 0x0D20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D21u; break;
        case 0x0D21u:
            vm->cpu.ip = 0x0D21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0D24u; break;
        case 0x0D24u:
            vm->cpu.ip = 0x0D24u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0D28u; break;
        case 0x0D28u:
            vm->cpu.ip = 0x0D28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D2Au; break;
        case 0x0D2Au:
            vm->cpu.ip = 0x0D2Au;
            st = pr_vm_call_near(vm, 0x0D2Du, 0x047Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D30u; break;
        case 0x0D30u:
            vm->cpu.ip = 0x0D30u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D34u; break;
        case 0x0D34u:
            vm->cpu.ip = 0x0D34u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D4Cu : 0x0D36u; break;
        case 0x0D36u:
            vm->cpu.ip = 0x0D36u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x0CBAu)));
            pc = 0x0D39u; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x0D3Cu; break;
        case 0x0D3Cu:
            vm->cpu.ip = 0x0D3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D3Du; break;
        case 0x0D3Du:
            vm->cpu.ip = 0x0D3Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x0CCEu))));
            pc = 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D41u; break;
        case 0x0D41u:
            vm->cpu.ip = 0x0D41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x0D44u; break;
        case 0x0D44u:
            vm->cpu.ip = 0x0D44u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D45u; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0D47u; break;
        case 0x0D47u:
            vm->cpu.ip = 0x0D47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D49u; break;
        case 0x0D49u:
            vm->cpu.ip = 0x0D49u;
            st = pr_vm_call_near(vm, 0x0D4Cu, 0x0211u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D4Cu:
            vm->cpu.ip = 0x0D4Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0D4Fu; break;
        case 0x0D4Fu:
            vm->cpu.ip = 0x0D4Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x0007u))); }
            pc = 0x0D53u; break;
        case 0x0D53u:
            vm->cpu.ip = 0x0D53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D56u; break;
        case 0x0D56u:
            vm->cpu.ip = 0x0D56u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D58u; break;
        case 0x0D58u:
            vm->cpu.ip = 0x0D58u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0D5Eu; break;
        case 0x0D5Eu:
            vm->cpu.ip = 0x0D5Eu;
            pr_vm_cbw(vm);
            pc = 0x0D5Fu; break;
        case 0x0D5Fu:
            vm->cpu.ip = 0x0D5Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0D62u; break;
        case 0x0D62u:
            vm->cpu.ip = 0x0D62u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D65u; break;
        case 0x0D65u:
            vm->cpu.ip = 0x0D65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D68u; break;
        case 0x0D68u:
            vm->cpu.ip = 0x0D68u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D6Au; break;
        case 0x0D6Au:
            vm->cpu.ip = 0x0D6Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D6Cu; break;
        case 0x0D6Cu:
            vm->cpu.ip = 0x0D6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0D70u; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            pr_vm_cbw(vm);
            pc = 0x0D71u; break;
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0D74u; break;
        case 0x0D74u:
            vm->cpu.ip = 0x0D74u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D77u; break;
        case 0x0D77u:
            vm->cpu.ip = 0x0D77u;
            pc = 0x0CE5u; break;
        case 0x0D7Au:
            vm->cpu.ip = 0x0D7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D7Fu; break;
        case 0x0D7Fu:
            vm->cpu.ip = 0x0D7Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0D85u; break;
        case 0x0D85u:
            vm->cpu.ip = 0x0D85u;
            pr_vm_cbw(vm);
            pc = 0x0D86u; break;
        case 0x0D86u:
            vm->cpu.ip = 0x0D86u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0D89u; break;
        case 0x0D89u:
            vm->cpu.ip = 0x0D89u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0D8Cu; break;
        case 0x0D8Cu:
            vm->cpu.ip = 0x0D8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0D8Fu; break;
        case 0x0D8Fu:
            vm->cpu.ip = 0x0D8Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0D97u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            pr_vm_cbw(vm);
            pc = 0x0D98u; break;
        case 0x0D98u:
            vm->cpu.ip = 0x0D98u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0D9Bu; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D9Eu; break;
        case 0x0D9Eu:
            vm->cpu.ip = 0x0D9Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0DA1u; break;
        case 0x0DA1u:
            vm->cpu.ip = 0x0DA1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0DAAu : 0x0DA7u; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pc = 0x069Cu; break;
        case 0x0DAAu:
            vm->cpu.ip = 0x0DAAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DABu; break;
        case 0x0DABu:
            vm->cpu.ip = 0x0DABu;
            st = pr_vm_call_near(vm, 0x0DAEu, 0x05F3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DAEu:
            vm->cpu.ip = 0x0DAEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0DB0u; break;
        case 0x0DB0u:
            vm->cpu.ip = 0x0DB0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03bd_05fd(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03BDu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03bd_05fd(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
