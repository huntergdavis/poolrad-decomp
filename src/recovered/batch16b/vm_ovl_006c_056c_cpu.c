#include "poolrad/batch16b_vm.h"

/* OVL_006C_056C: canonical_seg=0x006C entry=0x056C reachable_end=0x1ED2 (6502 code B, 6603 bound B) */
pr_vm_status pr_vm_body_ovl_006c_056c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x056Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x056Du; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0134u));
            pc = 0x0573u; break;
        case 0x0573u:
            vm->cpu.ip = 0x0573u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0577u; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            st = pr_vm_call_far(vm, 0x057Cu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x057Cu:
            vm->cpu.ip = 0x057Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x057Fu; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0582u; break;
        case 0x0582u:
            vm->cpu.ip = 0x0582u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x058Au; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Bu; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Eu; break;
        case 0x058Eu:
            vm->cpu.ip = 0x058Eu;
            st = pr_vm_call_far(vm, 0x0593u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.es));
            pc = 0x059Cu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x01u));
            pc = 0x05A0u; break;
        case 0x05A0u:
            vm->cpu.ip = 0x05A0u;
            pc = 0x05A5u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05A5u; break;
        case 0x05A5u:
            vm->cpu.ip = 0x05A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05AAu; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05ACu; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3CF5u))));
            pc = 0x05B0u; break;
        case 0x05B0u:
            vm->cpu.ip = 0x05B0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0008u));
            pc = 0x05B5u; break;
        case 0x05B5u:
            vm->cpu.ip = 0x05B5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x05B7u; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x05BEu; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3CF5u))));
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x05D6u; break;
        case 0x05D6u:
            vm->cpu.ip = 0x05D6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x05DBu; break;
        case 0x05DBu:
            vm->cpu.ip = 0x05DBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x05DFu; break;
        case 0x05DFu:
            vm->cpu.ip = 0x05DFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x05A2u : 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x05E4u; break;
        case 0x05E4u:
            vm->cpu.ip = 0x05E4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A9u), (uint8_t)(0x32u));
            pc = 0x05EAu; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Du), (uint8_t)(0x28u));
            pc = 0x05F2u; break;
        case 0x05F2u:
            vm->cpu.ip = 0x05F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x00u));
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0607u; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu), (uint8_t)(0x01u));
            pc = 0x060Du; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu), (uint8_t)(0x01u));
            pc = 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0619u; break;
        case 0x0619u:
            vm->cpu.ip = 0x0619u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Cu), (uint8_t)(0x01u));
            pc = 0x061Eu; break;
        case 0x061Eu:
            vm->cpu.ip = 0x061Eu;
            vm->cpu.ax = (uint16_t)(0x0100u);
            pc = 0x0621u; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            st = pr_vm_call_far(vm, 0x0627u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ABu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            vm->cpu.ax = (uint16_t)(0x0007u);
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0633u; break;
        case 0x0633u:
            vm->cpu.ip = 0x0633u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0637u; break;
        case 0x0637u:
            vm->cpu.ip = 0x0637u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            st = pr_vm_call_far(vm, 0x063Du, 0x03C5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0640u; break;
        case 0x0640u:
            vm->cpu.ip = 0x0640u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x01u));
            pc = 0x0645u; break;
        case 0x0645u:
            vm->cpu.ip = 0x0645u;
            vm->cpu.di = (uint16_t)(0x04F1u);
            pc = 0x0648u; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0649u; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x064Du; break;
        case 0x064Du:
            vm->cpu.ip = 0x064Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            st = pr_vm_call_far(vm, 0x0658u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0658u:
            vm->cpu.ip = 0x0658u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x01u));
            pc = 0x065Cu; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            pc = 0x0661u; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x0664u; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0666u; break;
        case 0x0666u:
            vm->cpu.ip = 0x0666u;
            pc = pr_cc_l(&vm->cpu) ? 0x06B8u : 0x0668u; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x066Au; break;
        case 0x066Au:
            vm->cpu.ip = 0x066Au;
            pc = pr_cc_g(&vm->cpu) ? 0x06B8u : 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            pr_vm_cbw(vm);
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0674u; break;
        case 0x0674u:
            vm->cpu.ip = 0x0674u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0677u; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            st = pr_vm_call_far(vm, 0x067Cu, 0x03C5u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x067Cu:
            vm->cpu.ip = 0x067Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDDu));
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0687u; break;
        case 0x0687u:
            vm->cpu.ip = 0x0687u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            vm->cpu.di = (uint16_t)(0x04FBu);
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x068Du; break;
        case 0x068Du:
            vm->cpu.ip = 0x068Du;
            st = pr_vm_call_far(vm, 0x0692u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x0695u; break;
        case 0x0695u:
            vm->cpu.ip = 0x0695u;
            pr_vm_cbw(vm);
            pc = 0x0696u; break;
        case 0x0696u:
            vm->cpu.ip = 0x0696u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x0699u; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x069Du; break;
        case 0x069Du:
            vm->cpu.ip = 0x069Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0F03u));
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x06A2u; break;
        case 0x06A2u:
            vm->cpu.ip = 0x06A2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            st = pr_vm_call_far(vm, 0x06A8u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06A8u:
            vm->cpu.ip = 0x06A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x06ACu; break;
        case 0x06ACu:
            vm->cpu.ip = 0x06ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06ADu; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x06B0u; break;
        case 0x06B0u:
            vm->cpu.ip = 0x06B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            st = pr_vm_call_far(vm, 0x06B6u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            pc = 0x0707u; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x06BAu; break;
        case 0x06BAu:
            vm->cpu.ip = 0x06BAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0707u : 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            pr_vm_cbw(vm);
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C2u; break;
        case 0x06C2u:
            vm->cpu.ip = 0x06C2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x06C8u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            st = pr_vm_call_far(vm, 0x06CDu, 0x03C5u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06CDu:
            vm->cpu.ip = 0x06CDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x06D0u; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDDu));
            pc = 0x06D7u; break;
        case 0x06D7u:
            vm->cpu.ip = 0x06D7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            vm->cpu.di = (uint16_t)(0x04FBu);
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06DEu; break;
        case 0x06DEu:
            vm->cpu.ip = 0x06DEu;
            st = pr_vm_call_far(vm, 0x06E3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_vm_cbw(vm);
            pc = 0x06E7u; break;
        case 0x06E7u:
            vm->cpu.ip = 0x06E7u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x06EAu; break;
        case 0x06EAu:
            vm->cpu.ip = 0x06EAu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x06ECu; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x06EEu; break;
        case 0x06EEu:
            vm->cpu.ip = 0x06EEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0F03u));
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x06F3u; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06F4u; break;
        case 0x06F4u:
            vm->cpu.ip = 0x06F4u;
            st = pr_vm_call_far(vm, 0x06F9u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06F9u:
            vm->cpu.ip = 0x06F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x06FCu; break;
        case 0x06FCu:
            vm->cpu.ip = 0x06FCu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0701u; break;
        case 0x0701u:
            vm->cpu.ip = 0x0701u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0702u; break;
        case 0x0702u:
            vm->cpu.ip = 0x0702u;
            st = pr_vm_call_far(vm, 0x0707u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0710u : 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pc = 0x065Eu; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0713u; break;
        case 0x0713u:
            vm->cpu.ip = 0x0713u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0716u; break;
        case 0x0716u:
            vm->cpu.ip = 0x0716u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0719u; break;
        case 0x0719u:
            vm->cpu.ip = 0x0719u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0x0001u));
            pc = 0x0721u; break;
        case 0x0721u:
            vm->cpu.ip = 0x0721u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint8_t)(0x01u));
            pc = 0x0725u; break;
        case 0x0725u:
            vm->cpu.ip = 0x0725u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu), (uint8_t)(0x01u));
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x072Cu; break;
        case 0x072Cu:
            vm->cpu.ip = 0x072Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x072Eu; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x0731u; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0732u; break;
        case 0x0732u:
            vm->cpu.ip = 0x0732u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0733u; break;
        case 0x0733u:
            vm->cpu.ip = 0x0733u;
            st = pr_vm_call_far(vm, 0x0738u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0738u:
            vm->cpu.ip = 0x0738u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x073Cu; break;
        case 0x073Cu:
            vm->cpu.ip = 0x073Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x073Du; break;
        case 0x073Du:
            vm->cpu.ip = 0x073Du;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x0740u; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0741u; break;
        case 0x0741u:
            vm->cpu.ip = 0x0741u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            st = pr_vm_call_far(vm, 0x0747u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0749u; break;
        case 0x0749u:
            vm->cpu.ip = 0x0749u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x074Au; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x074Cu; break;
        case 0x074Cu:
            vm->cpu.ip = 0x074Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x074Du; break;
        case 0x074Du:
            vm->cpu.ip = 0x074Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x074Fu; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0753u; break;
        case 0x0753u:
            vm->cpu.ip = 0x0753u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0755u; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0756u; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0759u; break;
        case 0x0759u:
            vm->cpu.ip = 0x0759u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x075Cu; break;
        case 0x075Cu:
            vm->cpu.ip = 0x075Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x075Fu; break;
        case 0x075Fu:
            vm->cpu.ip = 0x075Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0762u; break;
        case 0x0762u:
            vm->cpu.ip = 0x0762u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu))));
            pc = 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0766u; break;
        case 0x0766u:
            vm->cpu.ip = 0x0766u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x0769u; break;
        case 0x0769u:
            vm->cpu.ip = 0x0769u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x076Bu; break;
        case 0x076Bu:
            vm->cpu.ip = 0x076Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x076Eu; break;
        case 0x076Eu:
            vm->cpu.ip = 0x076Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0770u; break;
        case 0x0770u:
            vm->cpu.ip = 0x0770u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0773u; break;
        case 0x0773u:
            vm->cpu.ip = 0x0773u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0774u; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0775u; break;
        case 0x0775u:
            vm->cpu.ip = 0x0775u;
            st = pr_vm_call_far(vm, 0x077Au, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x077Au:
            vm->cpu.ip = 0x077Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x077Du; break;
        case 0x077Du:
            vm->cpu.ip = 0x077Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0781u; break;
        case 0x0781u:
            vm->cpu.ip = 0x0781u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0786u : 0x0783u; break;
        case 0x0783u:
            vm->cpu.ip = 0x0783u;
            pc = 0x1ECEu; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x078Au; break;
        case 0x078Au:
            vm->cpu.ip = 0x078Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0729u : 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0006u); }
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0795u : 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0798u; break;
        case 0x0798u:
            vm->cpu.ip = 0x0798u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x079Bu; break;
        case 0x079Bu:
            vm->cpu.ip = 0x079Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.es));
            pc = 0x079Eu; break;
        case 0x079Eu:
            vm->cpu.ip = 0x079Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x07A1u; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07A8u; break;
        case 0x07A8u:
            vm->cpu.ip = 0x07A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x07ABu; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07EDu : 0x07B3u; break;
        case 0x07B3u:
            vm->cpu.ip = 0x07B3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x01u));
            pc = 0x07BCu; break;
        case 0x07BCu:
            vm->cpu.ip = 0x07BCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x07BFu; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07C2u; break;
        case 0x07C2u:
            vm->cpu.ip = 0x07C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x5Au));
            pc = 0x07C4u; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07C5u; break;
        case 0x07C5u:
            vm->cpu.ip = 0x07C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x07C7u; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07C8u; break;
        case 0x07C8u:
            vm->cpu.ip = 0x07C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x07CAu; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07CBu; break;
        case 0x07CBu:
            vm->cpu.ip = 0x07CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x07CDu; break;
        case 0x07CDu:
            vm->cpu.ip = 0x07CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            st = pr_vm_call_far(vm, 0x07D3u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x07D6u; break;
        case 0x07D6u:
            vm->cpu.ip = 0x07D6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07D9u; break;
        case 0x07D9u:
            vm->cpu.ip = 0x07D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x61u));
            pc = 0x07DBu; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DCu; break;
        case 0x07DCu:
            vm->cpu.ip = 0x07DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DFu; break;
        case 0x07DFu:
            vm->cpu.ip = 0x07DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x07E1u; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x07E4u; break;
        case 0x07E4u:
            vm->cpu.ip = 0x07E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            st = pr_vm_call_far(vm, 0x07EAu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            pc = 0x0919u; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x07EFu; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0859u : 0x07F1u; break;
        case 0x07F1u:
            vm->cpu.ip = 0x07F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x07F4u; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x01u));
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x07FDu; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0800u; break;
        case 0x0800u:
            vm->cpu.ip = 0x0800u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x5Au));
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0805u; break;
        case 0x0805u:
            vm->cpu.ip = 0x0805u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x080Bu; break;
        case 0x080Bu:
            vm->cpu.ip = 0x080Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            st = pr_vm_call_far(vm, 0x0811u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0811u:
            vm->cpu.ip = 0x0811u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0814u; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0817u; break;
        case 0x0817u:
            vm->cpu.ip = 0x0817u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x61u));
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x081Du; break;
        case 0x081Du:
            vm->cpu.ip = 0x081Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0822u; break;
        case 0x0822u:
            vm->cpu.ip = 0x0822u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            st = pr_vm_call_far(vm, 0x0828u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x082Bu; break;
        case 0x082Bu:
            vm->cpu.ip = 0x082Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x082Eu; break;
        case 0x082Eu:
            vm->cpu.ip = 0x082Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Au));
            pc = 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0831u; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0834u; break;
        case 0x0834u:
            vm->cpu.ip = 0x0834u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x083Au; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            st = pr_vm_call_far(vm, 0x083Fu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0842u; break;
        case 0x0842u:
            vm->cpu.ip = 0x0842u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Fu));
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0848u; break;
        case 0x0848u:
            vm->cpu.ip = 0x0848u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x084Au; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x084Bu; break;
        case 0x084Bu:
            vm->cpu.ip = 0x084Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x084Du; break;
        case 0x084Du:
            vm->cpu.ip = 0x084Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x084Eu; break;
        case 0x084Eu:
            vm->cpu.ip = 0x084Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0851u; break;
        case 0x0851u:
            vm->cpu.ip = 0x0851u;
            st = pr_vm_call_far(vm, 0x0856u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0856u:
            vm->cpu.ip = 0x0856u;
            pc = 0x0919u; break;
        case 0x0859u:
            vm->cpu.ip = 0x0859u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x08C4u : 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0860u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x01u));
            pc = 0x0866u; break;
        case 0x0866u:
            vm->cpu.ip = 0x0866u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0869u; break;
        case 0x0869u:
            vm->cpu.ip = 0x0869u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x086Cu; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x61u));
            pc = 0x086Eu; break;
        case 0x086Eu:
            vm->cpu.ip = 0x086Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x086Fu; break;
        case 0x086Fu:
            vm->cpu.ip = 0x086Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0871u; break;
        case 0x0871u:
            vm->cpu.ip = 0x0871u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0875u; break;
        case 0x0875u:
            vm->cpu.ip = 0x0875u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0877u; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0878u; break;
        case 0x0878u:
            vm->cpu.ip = 0x0878u;
            st = pr_vm_call_far(vm, 0x087Du, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x087Du:
            vm->cpu.ip = 0x087Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0880u; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0883u; break;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x0885u; break;
        case 0x0885u:
            vm->cpu.ip = 0x0885u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0889u; break;
        case 0x0889u:
            vm->cpu.ip = 0x0889u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Cu; break;
        case 0x088Cu:
            vm->cpu.ip = 0x088Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Fu; break;
        case 0x088Fu:
            vm->cpu.ip = 0x088Fu;
            st = pr_vm_call_far(vm, 0x0894u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0894u:
            vm->cpu.ip = 0x0894u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0897u; break;
        case 0x0897u:
            vm->cpu.ip = 0x0897u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x089Au; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Fu));
            pc = 0x089Cu; break;
        case 0x089Cu:
            vm->cpu.ip = 0x089Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08A0u; break;
        case 0x08A0u:
            vm->cpu.ip = 0x08A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08A3u; break;
        case 0x08A3u:
            vm->cpu.ip = 0x08A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08A5u; break;
        case 0x08A5u:
            vm->cpu.ip = 0x08A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08A6u; break;
        case 0x08A6u:
            vm->cpu.ip = 0x08A6u;
            st = pr_vm_call_far(vm, 0x08ABu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08B1u; break;
        case 0x08B1u:
            vm->cpu.ip = 0x08B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x30u));
            pc = 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B4u; break;
        case 0x08B4u:
            vm->cpu.ip = 0x08B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x08B6u; break;
        case 0x08B6u:
            vm->cpu.ip = 0x08B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x08B9u; break;
        case 0x08B9u:
            vm->cpu.ip = 0x08B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08BAu; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08BCu; break;
        case 0x08BCu:
            vm->cpu.ip = 0x08BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            st = pr_vm_call_far(vm, 0x08C2u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            pc = 0x0919u; break;
        case 0x08C4u:
            vm->cpu.ip = 0x08C4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x08C6u; break;
        case 0x08C6u:
            vm->cpu.ip = 0x08C6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08EAu : 0x08C8u; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x08CBu; break;
        case 0x08CBu:
            vm->cpu.ip = 0x08CBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x02u));
            pc = 0x08D1u; break;
        case 0x08D1u:
            vm->cpu.ip = 0x08D1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08D4u; break;
        case 0x08D4u:
            vm->cpu.ip = 0x08D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Bu));
            pc = 0x08D9u; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x08DCu; break;
        case 0x08DCu:
            vm->cpu.ip = 0x08DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E0u; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            st = pr_vm_call_far(vm, 0x08E8u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            pc = 0x0919u; break;
        case 0x08EAu:
            vm->cpu.ip = 0x08EAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0910u : 0x08EEu; break;
        case 0x08EEu:
            vm->cpu.ip = 0x08EEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x08F1u; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x02u));
            pc = 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08FDu; break;
        case 0x08FDu:
            vm->cpu.ip = 0x08FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Cu));
            pc = 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0900u; break;
        case 0x0900u:
            vm->cpu.ip = 0x0900u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0902u; break;
        case 0x0902u:
            vm->cpu.ip = 0x0902u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0905u; break;
        case 0x0905u:
            vm->cpu.ip = 0x0905u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0908u; break;
        case 0x0908u:
            vm->cpu.ip = 0x0908u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0909u; break;
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            st = pr_vm_call_far(vm, 0x090Eu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x090Eu:
            vm->cpu.ip = 0x090Eu;
            pc = 0x0919u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0913u; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u), (uint8_t)(0x02u));
            pc = 0x0919u; break;
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x091Du; break;
        case 0x091Du:
            vm->cpu.ip = 0x091Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x091Eu; break;
        case 0x091Eu:
            vm->cpu.ip = 0x091Eu;
            st = pr_vm_call_far(vm, 0x0923u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0926u; break;
        case 0x0926u:
            vm->cpu.ip = 0x0926u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x092Cu; break;
        case 0x092Cu:
            vm->cpu.ip = 0x092Cu;
            st = pr_vm_call_far(vm, 0x0931u, 0x03C5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0934u; break;
        case 0x0934u:
            vm->cpu.ip = 0x0934u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x01u));
            pc = 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            vm->cpu.di = (uint16_t)(0x04FFu);
            pc = 0x093Cu; break;
        case 0x093Cu:
            vm->cpu.ip = 0x093Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x093Du; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x093Eu; break;
        case 0x093Eu:
            vm->cpu.ip = 0x093Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0946u; break;
        case 0x0946u:
            vm->cpu.ip = 0x0946u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0947u; break;
        case 0x0947u:
            vm->cpu.ip = 0x0947u;
            st = pr_vm_call_far(vm, 0x094Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(0x00u));
            pc = 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            pc = 0x0955u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0955u; break;
        case 0x0955u:
            vm->cpu.ip = 0x0955u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x0958u; break;
        case 0x0958u:
            vm->cpu.ip = 0x0958u;
            pr_vm_cbw(vm);
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x095Bu; break;
        case 0x095Bu:
            vm->cpu.ip = 0x095Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x095Eu; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            st = pr_vm_call_far(vm, 0x0966u, 0x03C5u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0969u; break;
        case 0x0969u:
            vm->cpu.ip = 0x0969u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x096Cu; break;
        case 0x096Cu:
            vm->cpu.ip = 0x096Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDDu));
            pc = 0x0970u; break;
        case 0x0970u:
            vm->cpu.ip = 0x0970u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0971u; break;
        case 0x0971u:
            vm->cpu.ip = 0x0971u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0972u; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            vm->cpu.di = (uint16_t)(0x04FBu);
            pc = 0x0975u; break;
        case 0x0975u:
            vm->cpu.ip = 0x0975u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0977u; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            st = pr_vm_call_far(vm, 0x097Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x097Fu; break;
        case 0x097Fu:
            vm->cpu.ip = 0x097Fu;
            pr_vm_cbw(vm);
            pc = 0x0980u; break;
        case 0x0980u:
            vm->cpu.ip = 0x0980u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0987u; break;
        case 0x0987u:
            vm->cpu.ip = 0x0987u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0FECu));
            pc = 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x098Cu; break;
        case 0x098Cu:
            vm->cpu.ip = 0x098Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x098Du; break;
        case 0x098Du:
            vm->cpu.ip = 0x098Du;
            st = pr_vm_call_far(vm, 0x0992u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0992u:
            vm->cpu.ip = 0x0992u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0995u; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0996u; break;
        case 0x0996u:
            vm->cpu.ip = 0x0996u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0997u; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x099Bu; break;
        case 0x099Bu:
            vm->cpu.ip = 0x099Bu;
            st = pr_vm_call_far(vm, 0x09A0u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09A0u:
            vm->cpu.ip = 0x09A0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x09A4u; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0952u : 0x09A6u; break;
        case 0x09A6u:
            vm->cpu.ip = 0x09A6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x09A9u; break;
        case 0x09A9u:
            vm->cpu.ip = 0x09A9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x09ACu; break;
        case 0x09ACu:
            vm->cpu.ip = 0x09ACu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x09AFu; break;
        case 0x09AFu:
            vm->cpu.ip = 0x09AFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x09B2u; break;
        case 0x09B2u:
            vm->cpu.ip = 0x09B2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0x0001u));
            pc = 0x09B7u; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu), (uint8_t)(0x01u));
            pc = 0x09BBu; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint8_t)(0x01u));
            pc = 0x09BFu; break;
        case 0x09BFu:
            vm->cpu.ip = 0x09BFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x09C2u; break;
        case 0x09C2u:
            vm->cpu.ip = 0x09C2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09C3u; break;
        case 0x09C3u:
            vm->cpu.ip = 0x09C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x09C7u; break;
        case 0x09C7u:
            vm->cpu.ip = 0x09C7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09C8u; break;
        case 0x09C8u:
            vm->cpu.ip = 0x09C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09C9u; break;
        case 0x09C9u:
            vm->cpu.ip = 0x09C9u;
            st = pr_vm_call_far(vm, 0x09CEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09CEu:
            vm->cpu.ip = 0x09CEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x09D1u; break;
        case 0x09D1u:
            vm->cpu.ip = 0x09D1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D2u; break;
        case 0x09D2u:
            vm->cpu.ip = 0x09D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D3u; break;
        case 0x09D3u:
            vm->cpu.ip = 0x09D3u;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x09D6u; break;
        case 0x09D6u:
            vm->cpu.ip = 0x09D6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            st = pr_vm_call_far(vm, 0x09DDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09DDu:
            vm->cpu.ip = 0x09DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x09DFu; break;
        case 0x09DFu:
            vm->cpu.ip = 0x09DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E0u; break;
        case 0x09E0u:
            vm->cpu.ip = 0x09E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x09E2u; break;
        case 0x09E2u:
            vm->cpu.ip = 0x09E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E3u; break;
        case 0x09E3u:
            vm->cpu.ip = 0x09E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x09E5u; break;
        case 0x09E5u:
            vm->cpu.ip = 0x09E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E6u; break;
        case 0x09E6u:
            vm->cpu.ip = 0x09E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09E8u; break;
        case 0x09E8u:
            vm->cpu.ip = 0x09E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E9u; break;
        case 0x09E9u:
            vm->cpu.ip = 0x09E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x09EBu; break;
        case 0x09EBu:
            vm->cpu.ip = 0x09EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x09EEu; break;
        case 0x09EEu:
            vm->cpu.ip = 0x09EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x09F1u; break;
        case 0x09F1u:
            vm->cpu.ip = 0x09F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x09F5u; break;
        case 0x09F5u:
            vm->cpu.ip = 0x09F5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x09F8u; break;
        case 0x09F8u:
            vm->cpu.ip = 0x09F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu))));
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09FCu; break;
        case 0x09FCu:
            vm->cpu.ip = 0x09FCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x09FFu; break;
        case 0x09FFu:
            vm->cpu.ip = 0x09FFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A00u; break;
        case 0x0A00u:
            vm->cpu.ip = 0x0A00u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A05u; break;
        case 0x0A05u:
            vm->cpu.ip = 0x0A05u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A06u; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A0Au; break;
        case 0x0A0Au:
            vm->cpu.ip = 0x0A0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A0Bu; break;
        case 0x0A0Bu:
            vm->cpu.ip = 0x0A0Bu;
            st = pr_vm_call_far(vm, 0x0A10u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A13u; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A17u; break;
        case 0x0A17u:
            vm->cpu.ip = 0x0A17u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A1Cu : 0x0A19u; break;
        case 0x0A19u:
            vm->cpu.ip = 0x0A19u;
            pc = 0x1ECEu; break;
        case 0x0A1Cu:
            vm->cpu.ip = 0x0A1Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09BFu : 0x0A22u; break;
        case 0x0A22u:
            vm->cpu.ip = 0x0A22u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x0A25u; break;
        case 0x0A25u:
            vm->cpu.ip = 0x0A25u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0A26u; break;
        case 0x0A26u:
            vm->cpu.ip = 0x0A26u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0A29u; break;
        case 0x0A29u:
            vm->cpu.ip = 0x0A29u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A2Eu; break;
        case 0x0A2Eu:
            vm->cpu.ip = 0x0A2Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0A31u; break;
        case 0x0A31u:
            vm->cpu.ip = 0x0A31u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A33u; break;
        case 0x0A33u:
            vm->cpu.ip = 0x0A33u;
            st = pr_vm_call_far(vm, 0x0A38u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A38u:
            vm->cpu.ip = 0x0A38u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0A3Fu; break;
        case 0x0A3Fu:
            vm->cpu.ip = 0x0A3Fu;
            pr_vm_cbw(vm);
            pc = 0x0A40u; break;
        case 0x0A40u:
            vm->cpu.ip = 0x0A40u;
            vm->cpu.dx = (uint16_t)(0x000Cu);
            pc = 0x0A43u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E17u))));
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A4Eu; break;
        case 0x0A4Eu:
            vm->cpu.ip = 0x0A4Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u))));
            pc = 0x0A51u; break;
        case 0x0A51u:
            vm->cpu.ip = 0x0A51u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A53u; break;
        case 0x0A53u:
            vm->cpu.ip = 0x0A53u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0A54u; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A55u; break;
        case 0x0A55u:
            vm->cpu.ip = 0x0A55u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0A58u; break;
        case 0x0A58u:
            vm->cpu.ip = 0x0A58u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A59u; break;
        case 0x0A59u:
            vm->cpu.ip = 0x0A59u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A5Au; break;
        case 0x0A5Au:
            vm->cpu.ip = 0x0A5Au;
            st = pr_vm_call_far(vm, 0x0A5Fu, 0x03C5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A5Fu:
            vm->cpu.ip = 0x0A5Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x01u));
            pc = 0x0A67u; break;
        case 0x0A67u:
            vm->cpu.ip = 0x0A67u;
            vm->cpu.di = (uint16_t)(0x050Bu);
            pc = 0x0A6Au; break;
        case 0x0A6Au:
            vm->cpu.ip = 0x0A6Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A6Cu; break;
        case 0x0A6Cu:
            vm->cpu.ip = 0x0A6Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0A6Fu; break;
        case 0x0A6Fu:
            vm->cpu.ip = 0x0A6Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0A70u; break;
        case 0x0A70u:
            vm->cpu.ip = 0x0A70u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A71u; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0A74u; break;
        case 0x0A74u:
            vm->cpu.ip = 0x0A74u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A75u; break;
        case 0x0A75u:
            vm->cpu.ip = 0x0A75u;
            st = pr_vm_call_far(vm, 0x0A7Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u))));
            pc = 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A80u; break;
        case 0x0A80u:
            vm->cpu.ip = 0x0A80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A82u; break;
        case 0x0A82u:
            vm->cpu.ip = 0x0A82u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0A85u; break;
        case 0x0A85u:
            vm->cpu.ip = 0x0A85u;
            pc = pr_cc_a(&vm->cpu) ? 0x0AFBu : 0x0A87u; break;
        case 0x0A87u:
            vm->cpu.ip = 0x0A87u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A8Au; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            pc = 0x0A8Fu; break;
        case 0x0A8Cu:
            vm->cpu.ip = 0x0A8Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A8Fu; break;
        case 0x0A8Fu:
            vm->cpu.ip = 0x0A8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A95u; break;
        case 0x0A95u:
            vm->cpu.ip = 0x0A95u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0A98u; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0A9Bu; break;
        case 0x0A9Bu:
            vm->cpu.ip = 0x0A9Bu;
            st = pr_vm_call_far(vm, 0x0AA0u, 0x03C5u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0AA6u; break;
        case 0x0AA6u:
            vm->cpu.ip = 0x0AA6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDCu));
            pc = 0x0AAAu; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AABu; break;
        case 0x0AABu:
            vm->cpu.ip = 0x0AABu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AACu; break;
        case 0x0AACu:
            vm->cpu.ip = 0x0AACu;
            vm->cpu.di = (uint16_t)(0x04FBu);
            pc = 0x0AAFu; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            st = pr_vm_call_far(vm, 0x0AB6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB6u:
            vm->cpu.ip = 0x0AB6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0AB9u; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0ABBu; break;
        case 0x0ABBu:
            vm->cpu.ip = 0x0ABBu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0ABDu; break;
        case 0x0ABDu:
            vm->cpu.ip = 0x0ABDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0AC0u; break;
        case 0x0AC0u:
            vm->cpu.ip = 0x0AC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0AC4u; break;
        case 0x0AC4u:
            vm->cpu.ip = 0x0AC4u;
            pr_vm_cbw(vm);
            pc = 0x0AC5u; break;
        case 0x0AC5u:
            vm->cpu.ip = 0x0AC5u;
            vm->cpu.dx = (uint16_t)(0x000Cu);
            pc = 0x0AC8u; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0ACAu; break;
        case 0x0ACAu:
            vm->cpu.ip = 0x0ACAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0ACCu; break;
        case 0x0ACCu:
            vm->cpu.ip = 0x0ACCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0ACEu; break;
        case 0x0ACEu:
            vm->cpu.ip = 0x0ACEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E17u))));
            pc = 0x0AD2u; break;
        case 0x0AD2u:
            vm->cpu.ip = 0x0AD2u;
            pr_vm_cbw(vm);
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            vm->cpu.dx = (uint16_t)(0x001Bu);
            pc = 0x0AD6u; break;
        case 0x0AD6u:
            vm->cpu.ip = 0x0AD6u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0AD8u; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0ADAu; break;
        case 0x0ADAu:
            vm->cpu.ip = 0x0ADAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0D38u));
            pc = 0x0ADEu; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0ADFu; break;
        case 0x0ADFu:
            vm->cpu.ip = 0x0ADFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AE0u; break;
        case 0x0AE0u:
            vm->cpu.ip = 0x0AE0u;
            st = pr_vm_call_far(vm, 0x0AE5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AE5u:
            vm->cpu.ip = 0x0AE5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0AE8u; break;
        case 0x0AE8u:
            vm->cpu.ip = 0x0AE8u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0AEDu; break;
        case 0x0AEDu:
            vm->cpu.ip = 0x0AEDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            st = pr_vm_call_far(vm, 0x0AF3u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AF3u:
            vm->cpu.ip = 0x0AF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0AF6u; break;
        case 0x0AF6u:
            vm->cpu.ip = 0x0AF6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0AF9u; break;
        case 0x0AF9u:
            vm->cpu.ip = 0x0AF9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A8Cu : 0x0AFBu; break;
        case 0x0AFBu:
            vm->cpu.ip = 0x0AFBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B04u; break;
        case 0x0B04u:
            vm->cpu.ip = 0x0B04u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0B07u; break;
        case 0x0B07u:
            vm->cpu.ip = 0x0B07u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0x0001u));
            pc = 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu), (uint8_t)(0x01u));
            pc = 0x0B10u; break;
        case 0x0B10u:
            vm->cpu.ip = 0x0B10u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint8_t)(0x01u));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B18u; break;
        case 0x0B18u:
            vm->cpu.ip = 0x0B18u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B19u; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x0B1Cu; break;
        case 0x0B1Cu:
            vm->cpu.ip = 0x0B1Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B1Du; break;
        case 0x0B1Du:
            vm->cpu.ip = 0x0B1Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B1Eu; break;
        case 0x0B1Eu:
            vm->cpu.ip = 0x0B1Eu;
            st = pr_vm_call_far(vm, 0x0B23u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B23u:
            vm->cpu.ip = 0x0B23u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x0B26u; break;
        case 0x0B26u:
            vm->cpu.ip = 0x0B26u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B28u; break;
        case 0x0B28u:
            vm->cpu.ip = 0x0B28u;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x0B2Bu; break;
        case 0x0B2Bu:
            vm->cpu.ip = 0x0B2Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B2Cu; break;
        case 0x0B2Cu:
            vm->cpu.ip = 0x0B2Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            st = pr_vm_call_far(vm, 0x0B32u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B32u:
            vm->cpu.ip = 0x0B32u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0B34u; break;
        case 0x0B34u:
            vm->cpu.ip = 0x0B34u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B35u; break;
        case 0x0B35u:
            vm->cpu.ip = 0x0B35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0B37u; break;
        case 0x0B37u:
            vm->cpu.ip = 0x0B37u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0B3Au; break;
        case 0x0B3Au:
            vm->cpu.ip = 0x0B3Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B3Bu; break;
        case 0x0B3Bu:
            vm->cpu.ip = 0x0B3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0B3Du; break;
        case 0x0B3Du:
            vm->cpu.ip = 0x0B3Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B3Eu; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0B40u; break;
        case 0x0B40u:
            vm->cpu.ip = 0x0B40u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B41u; break;
        case 0x0B41u:
            vm->cpu.ip = 0x0B41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0B43u; break;
        case 0x0B43u:
            vm->cpu.ip = 0x0B43u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B44u; break;
        case 0x0B44u:
            vm->cpu.ip = 0x0B44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0B46u; break;
        case 0x0B46u:
            vm->cpu.ip = 0x0B46u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0B4Au; break;
        case 0x0B4Au:
            vm->cpu.ip = 0x0B4Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0B4Du; break;
        case 0x0B4Du:
            vm->cpu.ip = 0x0B4Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu))));
            pc = 0x0B50u; break;
        case 0x0B50u:
            vm->cpu.ip = 0x0B50u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B51u; break;
        case 0x0B51u:
            vm->cpu.ip = 0x0B51u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B55u; break;
        case 0x0B55u:
            vm->cpu.ip = 0x0B55u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B56u; break;
        case 0x0B56u:
            vm->cpu.ip = 0x0B56u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x0B59u; break;
        case 0x0B59u:
            vm->cpu.ip = 0x0B59u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B5Au; break;
        case 0x0B5Au:
            vm->cpu.ip = 0x0B5Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B5Bu; break;
        case 0x0B5Bu:
            vm->cpu.ip = 0x0B5Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0B5Eu; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B5Fu; break;
        case 0x0B5Fu:
            vm->cpu.ip = 0x0B5Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B60u; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            st = pr_vm_call_far(vm, 0x0B65u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B68u; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B6Cu; break;
        case 0x0B6Cu:
            vm->cpu.ip = 0x0B6Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B71u : 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pc = 0x1ECEu; break;
        case 0x0B71u:
            vm->cpu.ip = 0x0B71u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x0B75u; break;
        case 0x0B75u:
            vm->cpu.ip = 0x0B75u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B14u : 0x0B77u; break;
        case 0x0B77u:
            vm->cpu.ip = 0x0B77u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0B7Au; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.es));
            pc = 0x0B80u; break;
        case 0x0B80u:
            vm->cpu.ip = 0x0B80u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x0B83u; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0B86u; break;
        case 0x0B86u:
            vm->cpu.ip = 0x0B86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            pr_vm_cbw(vm);
            pc = 0x0B8Bu; break;
        case 0x0B8Bu:
            vm->cpu.ip = 0x0B8Bu;
            vm->cpu.dx = (uint16_t)(0x000Cu);
            pc = 0x0B8Eu; break;
        case 0x0B8Eu:
            vm->cpu.ip = 0x0B8Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0B90u; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B92u; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0B94u; break;
        case 0x0B94u:
            vm->cpu.ip = 0x0B94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E17u))));
            pc = 0x0B98u; break;
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0B9Bu; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B9Fu; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BA2u; break;
        case 0x0BA2u:
            vm->cpu.ip = 0x0BA2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0073u), (uint8_t)(0x01u));
            pc = 0x0BA7u; break;
        case 0x0BA7u:
            vm->cpu.ip = 0x0BA7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BAAu; break;
        case 0x0BAAu:
            vm->cpu.ip = 0x0BAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0BB0u; break;
        case 0x0BB0u:
            vm->cpu.ip = 0x0BB0u;
            pc = pr_cc_l(&vm->cpu) ? 0x0BCCu : 0x0BB2u; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x0BB4u; break;
        case 0x0BB4u:
            vm->cpu.ip = 0x0BB4u;
            pc = pr_cc_g(&vm->cpu) ? 0x0BCCu : 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BB9u; break;
        case 0x0BB9u:
            vm->cpu.ip = 0x0BB9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x0BBDu; break;
        case 0x0BBDu:
            vm->cpu.ip = 0x0BBDu;
            pr_vm_cbw(vm);
            pc = 0x0BBEu; break;
        case 0x0BBEu:
            vm->cpu.ip = 0x0BBEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BC1u; break;
        case 0x0BC1u:
            vm->cpu.ip = 0x0BC1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0BC3u; break;
        case 0x0BC3u:
            vm->cpu.ip = 0x0BC3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u), (uint8_t)(0x01u));
            pc = 0x0BC9u; break;
        case 0x0BC9u:
            vm->cpu.ip = 0x0BC9u;
            pc = 0x0CB8u; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x0BCEu; break;
        case 0x0BCEu:
            vm->cpu.ip = 0x0BCEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BE5u : 0x0BD0u; break;
        case 0x0BD0u:
            vm->cpu.ip = 0x0BD0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BD3u; break;
        case 0x0BD3u:
            vm->cpu.ip = 0x0BD3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u), (uint8_t)(0x01u));
            pc = 0x0BD9u; break;
        case 0x0BD9u:
            vm->cpu.ip = 0x0BD9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BDCu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0098u), (uint8_t)(0x01u));
            pc = 0x0BE2u; break;
        case 0x0BE2u:
            vm->cpu.ip = 0x0BE2u;
            pc = 0x0CB8u; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x0BE7u; break;
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C07u : 0x0BE9u; break;
        case 0x0BE9u:
            vm->cpu.ip = 0x0BE9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BECu; break;
        case 0x0BECu:
            vm->cpu.ip = 0x0BECu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u), (uint8_t)(0x01u));
            pc = 0x0BF2u; break;
        case 0x0BF2u:
            vm->cpu.ip = 0x0BF2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BF5u; break;
        case 0x0BF5u:
            vm->cpu.ip = 0x0BF5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0098u), (uint8_t)(0x01u));
            pc = 0x0BFBu; break;
        case 0x0BFBu:
            vm->cpu.ip = 0x0BFBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0BFEu; break;
        case 0x0BFEu:
            vm->cpu.ip = 0x0BFEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Bu), (uint8_t)(0x01u));
            pc = 0x0C04u; break;
        case 0x0C04u:
            vm->cpu.ip = 0x0C04u;
            pc = 0x0CB8u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x0C09u; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C20u : 0x0C0Bu; break;
        case 0x0C0Bu:
            vm->cpu.ip = 0x0C0Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C0Eu; break;
        case 0x0C0Eu:
            vm->cpu.ip = 0x0C0Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u), (uint8_t)(0x01u));
            pc = 0x0C14u; break;
        case 0x0C14u:
            vm->cpu.ip = 0x0C14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C17u; break;
        case 0x0C17u:
            vm->cpu.ip = 0x0C17u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Au), (uint8_t)(0x01u));
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            pc = 0x0CB8u; break;
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Bu);
            pc = 0x0C22u; break;
        case 0x0C22u:
            vm->cpu.ip = 0x0C22u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C39u : 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C27u; break;
        case 0x0C27u:
            vm->cpu.ip = 0x0C27u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u), (uint8_t)(0x01u));
            pc = 0x0C2Du; break;
        case 0x0C2Du:
            vm->cpu.ip = 0x0C2Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C30u; break;
        case 0x0C30u:
            vm->cpu.ip = 0x0C30u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Bu), (uint8_t)(0x01u));
            pc = 0x0C36u; break;
        case 0x0C36u:
            vm->cpu.ip = 0x0C36u;
            pc = 0x0CB8u; break;
        case 0x0C39u:
            vm->cpu.ip = 0x0C39u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Cu);
            pc = 0x0C3Bu; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C51u : 0x0C3Du; break;
        case 0x0C3Du:
            vm->cpu.ip = 0x0C3Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C40u; break;
        case 0x0C40u:
            vm->cpu.ip = 0x0C40u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u), (uint8_t)(0x01u));
            pc = 0x0C46u; break;
        case 0x0C46u:
            vm->cpu.ip = 0x0C46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C49u; break;
        case 0x0C49u:
            vm->cpu.ip = 0x0C49u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Cu), (uint8_t)(0x01u));
            pc = 0x0C4Fu; break;
        case 0x0C4Fu:
            vm->cpu.ip = 0x0C4Fu;
            pc = 0x0CB8u; break;
        case 0x0C51u:
            vm->cpu.ip = 0x0C51u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x0C53u; break;
        case 0x0C53u:
            vm->cpu.ip = 0x0C53u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C69u : 0x0C55u; break;
        case 0x0C55u:
            vm->cpu.ip = 0x0C55u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C58u; break;
        case 0x0C58u:
            vm->cpu.ip = 0x0C58u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0098u), (uint8_t)(0x01u));
            pc = 0x0C5Eu; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C61u; break;
        case 0x0C61u:
            vm->cpu.ip = 0x0C61u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Bu), (uint8_t)(0x01u));
            pc = 0x0C67u; break;
        case 0x0C67u:
            vm->cpu.ip = 0x0C67u;
            pc = 0x0CB8u; break;
        case 0x0C69u:
            vm->cpu.ip = 0x0C69u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x0C6Bu; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C81u : 0x0C6Du; break;
        case 0x0C6Du:
            vm->cpu.ip = 0x0C6Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C70u; break;
        case 0x0C70u:
            vm->cpu.ip = 0x0C70u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0098u), (uint8_t)(0x01u));
            pc = 0x0C76u; break;
        case 0x0C76u:
            vm->cpu.ip = 0x0C76u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C79u; break;
        case 0x0C79u:
            vm->cpu.ip = 0x0C79u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Cu), (uint8_t)(0x01u));
            pc = 0x0C7Fu; break;
        case 0x0C7Fu:
            vm->cpu.ip = 0x0C7Fu;
            pc = 0x0CB8u; break;
        case 0x0C81u:
            vm->cpu.ip = 0x0C81u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CA2u : 0x0C85u; break;
        case 0x0C85u:
            vm->cpu.ip = 0x0C85u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C88u; break;
        case 0x0C88u:
            vm->cpu.ip = 0x0C88u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0098u), (uint8_t)(0x01u));
            pc = 0x0C8Eu; break;
        case 0x0C8Eu:
            vm->cpu.ip = 0x0C8Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C91u; break;
        case 0x0C91u:
            vm->cpu.ip = 0x0C91u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Bu), (uint8_t)(0x01u));
            pc = 0x0C97u; break;
        case 0x0C97u:
            vm->cpu.ip = 0x0C97u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0C9Au; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Cu), (uint8_t)(0x01u));
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            pc = 0x0CB8u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CB8u : 0x0CA6u; break;
        case 0x0CA6u:
            vm->cpu.ip = 0x0CA6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0CA9u; break;
        case 0x0CA9u:
            vm->cpu.ip = 0x0CA9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Bu), (uint8_t)(0x01u));
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0CB2u; break;
        case 0x0CB2u:
            vm->cpu.ip = 0x0CB2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Cu), (uint8_t)(0x01u));
            pc = 0x0CB8u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0CBBu; break;
        case 0x0CBBu:
            vm->cpu.ip = 0x0CBBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x009Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CC1u; break;
        case 0x0CC1u:
            vm->cpu.ip = 0x0CC1u;
            pc = pr_cc_le(&vm->cpu) ? 0x0CCEu : 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0CC6u; break;
        case 0x0CC6u:
            vm->cpu.ip = 0x0CC6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0CC9u; break;
        case 0x0CC9u:
            vm->cpu.ip = 0x0CC9u;
            st = pr_vm_call_far(vm, 0x0CCEu, 0x00ACu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CCEu:
            vm->cpu.ip = 0x0CCEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0CD1u; break;
        case 0x0CD1u:
            vm->cpu.ip = 0x0CD1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B0u), (uint8_t)(0x00u));
            pc = 0x0CD7u; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0CDAu; break;
        case 0x0CDAu:
            vm->cpu.ip = 0x0CDAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Du), (uint8_t)(0x00u));
            pc = 0x0CDFu; break;
        case 0x0CDFu:
            vm->cpu.ip = 0x0CDFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(0x00u));
            pc = 0x0CE3u; break;
        case 0x0CE3u:
            vm->cpu.ip = 0x0CE3u;
            pc = 0x0CE8u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0CE8u; break;
        case 0x0CE8u:
            vm->cpu.ip = 0x0CE8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_vm_cbw(vm);
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0CEFu; break;
        case 0x0CEFu:
            vm->cpu.ip = 0x0CEFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CF7u; break;
        case 0x0CF7u:
            vm->cpu.ip = 0x0CF7u;
            pc = pr_cc_le(&vm->cpu) ? 0x0D5Fu : 0x0CF9u; break;
        case 0x0CF9u:
            vm->cpu.ip = 0x0CF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0CFCu; break;
        case 0x0CFCu:
            vm->cpu.ip = 0x0CFCu;
            pr_vm_cbw(vm);
            pc = 0x0CFDu; break;
        case 0x0CFDu:
            vm->cpu.ip = 0x0CFDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0D00u; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x0D07u; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            pr_vm_cbw(vm);
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0D0Du; break;
        case 0x0D0Du:
            vm->cpu.ip = 0x0D0Du;
            pr_vm_cbw(vm);
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0D13u; break;
        case 0x0D13u:
            vm->cpu.ip = 0x0D13u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D15u; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0D17u; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3C7Cu))));
            pc = 0x0D1Bu; break;
        case 0x0D1Bu:
            vm->cpu.ip = 0x0D1Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0D1Eu; break;
        case 0x0D1Eu:
            vm->cpu.ip = 0x0D1Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Du)));
            pc = 0x0D22u; break;
        case 0x0D22u:
            vm->cpu.ip = 0x0D22u;
            pc = pr_cc_be(&vm->cpu) ? 0x0D4Du : 0x0D24u; break;
        case 0x0D24u:
            vm->cpu.ip = 0x0D24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0D27u; break;
        case 0x0D27u:
            vm->cpu.ip = 0x0D27u;
            pr_vm_cbw(vm);
            pc = 0x0D28u; break;
        case 0x0D28u:
            vm->cpu.ip = 0x0D28u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x0D32u; break;
        case 0x0D32u:
            vm->cpu.ip = 0x0D32u;
            pr_vm_cbw(vm);
            pc = 0x0D33u; break;
        case 0x0D33u:
            vm->cpu.ip = 0x0D33u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D35u; break;
        case 0x0D35u:
            vm->cpu.ip = 0x0D35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0D38u; break;
        case 0x0D38u:
            vm->cpu.ip = 0x0D38u;
            pr_vm_cbw(vm);
            pc = 0x0D39u; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x0D3Cu; break;
        case 0x0D3Cu:
            vm->cpu.ip = 0x0D3Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0D3Eu; break;
        case 0x0D3Eu:
            vm->cpu.ip = 0x0D3Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0D42u; break;
        case 0x0D42u:
            vm->cpu.ip = 0x0D42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3C7Cu))));
            pc = 0x0D46u; break;
        case 0x0D46u:
            vm->cpu.ip = 0x0D46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0D49u; break;
        case 0x0D49u:
            vm->cpu.ip = 0x0D49u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Du), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D4Du; break;
        case 0x0D4Du:
            vm->cpu.ip = 0x0D4Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x0D50u; break;
        case 0x0D50u:
            vm->cpu.ip = 0x0D50u;
            pr_vm_cbw(vm);
            pc = 0x0D51u; break;
        case 0x0D51u:
            vm->cpu.ip = 0x0D51u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D53u; break;
        case 0x0D53u:
            vm->cpu.ip = 0x0D53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x05D6u))));
            pc = 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B0u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x0D5Fu; break;
        case 0x0D5Fu:
            vm->cpu.ip = 0x0D5Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x0D63u; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CE5u : 0x0D65u; break;
        case 0x0D65u:
            vm->cpu.ip = 0x0D65u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0D68u; break;
        case 0x0D68u:
            vm->cpu.ip = 0x0D68u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            st = pr_vm_call_far(vm, 0x0D70u, 0x00ACu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D74u; break;
        case 0x0D74u:
            vm->cpu.ip = 0x0D74u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D75u; break;
        case 0x0D75u:
            vm->cpu.ip = 0x0D75u;
            st = pr_vm_call_far(vm, 0x0D7Au, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D7Au:
            vm->cpu.ip = 0x0D7Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pr_vm_cbw(vm);
            pc = 0x0D82u; break;
        case 0x0D82u:
            vm->cpu.ip = 0x0D82u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x0D85u; break;
        case 0x0D85u:
            vm->cpu.ip = 0x0D85u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D89u; break;
        case 0x0D89u:
            vm->cpu.ip = 0x0D89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3FE7u))));
            pc = 0x0D8Du; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D90u; break;
        case 0x0D90u:
            vm->cpu.ip = 0x0D90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u))));
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D95u; break;
        case 0x0D95u:
            vm->cpu.ip = 0x0D95u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0D96u; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D97u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D9Bu; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D9Cu; break;
        case 0x0D9Cu:
            vm->cpu.ip = 0x0D9Cu;
            st = pr_vm_call_far(vm, 0x0DA1u, 0x03C5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA1u:
            vm->cpu.ip = 0x0DA1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0DA4u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x01u));
            pc = 0x0DA9u; break;
        case 0x0DA9u:
            vm->cpu.ip = 0x0DA9u;
            vm->cpu.di = (uint16_t)(0x0516u);
            pc = 0x0DACu; break;
        case 0x0DACu:
            vm->cpu.ip = 0x0DACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DAEu; break;
        case 0x0DAEu:
            vm->cpu.ip = 0x0DAEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0DB2u; break;
        case 0x0DB2u:
            vm->cpu.ip = 0x0DB2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DB3u; break;
        case 0x0DB3u:
            vm->cpu.ip = 0x0DB3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0DB6u; break;
        case 0x0DB6u:
            vm->cpu.ip = 0x0DB6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            st = pr_vm_call_far(vm, 0x0DBCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DBCu:
            vm->cpu.ip = 0x0DBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u))));
            pc = 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DC2u; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0DC7u; break;
        case 0x0DC7u:
            vm->cpu.ip = 0x0DC7u;
            pc = pr_cc_a(&vm->cpu) ? 0x0E3Du : 0x0DC9u; break;
        case 0x0DC9u:
            vm->cpu.ip = 0x0DC9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DCCu; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            pc = 0x0DD1u; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0DD1u; break;
        case 0x0DD1u:
            vm->cpu.ip = 0x0DD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0DD4u; break;
        case 0x0DD4u:
            vm->cpu.ip = 0x0DD4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DD6u; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DD7u; break;
        case 0x0DD7u:
            vm->cpu.ip = 0x0DD7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            st = pr_vm_call_far(vm, 0x0DE2u, 0x03C5u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0DE5u; break;
        case 0x0DE5u:
            vm->cpu.ip = 0x0DE5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0DE8u; break;
        case 0x0DE8u:
            vm->cpu.ip = 0x0DE8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDCu));
            pc = 0x0DECu; break;
        case 0x0DECu:
            vm->cpu.ip = 0x0DECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DEDu; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DEEu; break;
        case 0x0DEEu:
            vm->cpu.ip = 0x0DEEu;
            vm->cpu.di = (uint16_t)(0x04FBu);
            pc = 0x0DF1u; break;
        case 0x0DF1u:
            vm->cpu.ip = 0x0DF1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DF2u; break;
        case 0x0DF2u:
            vm->cpu.ip = 0x0DF2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DF3u; break;
        case 0x0DF3u:
            vm->cpu.ip = 0x0DF3u;
            st = pr_vm_call_far(vm, 0x0DF8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0DFBu; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DFDu; break;
        case 0x0DFDu:
            vm->cpu.ip = 0x0DFDu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0DFFu; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0E02u; break;
        case 0x0E02u:
            vm->cpu.ip = 0x0E02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x0E06u; break;
        case 0x0E06u:
            vm->cpu.ip = 0x0E06u;
            pr_vm_cbw(vm);
            pc = 0x0E07u; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x0E0Au; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0E0Cu; break;
        case 0x0E0Cu:
            vm->cpu.ip = 0x0E0Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0E0Eu; break;
        case 0x0E0Eu:
            vm->cpu.ip = 0x0E0Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0E10u; break;
        case 0x0E10u:
            vm->cpu.ip = 0x0E10u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3FE7u))));
            pc = 0x0E14u; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            pr_vm_cbw(vm);
            pc = 0x0E15u; break;
        case 0x0E15u:
            vm->cpu.ip = 0x0E15u;
            vm->cpu.dx = (uint16_t)(0x0011u);
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0F53u));
            pc = 0x0E20u; break;
        case 0x0E20u:
            vm->cpu.ip = 0x0E20u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0E21u; break;
        case 0x0E21u:
            vm->cpu.ip = 0x0E21u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            st = pr_vm_call_far(vm, 0x0E27u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0E2Au; break;
        case 0x0E2Au:
            vm->cpu.ip = 0x0E2Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E2Cu; break;
        case 0x0E2Cu:
            vm->cpu.ip = 0x0E2Cu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0E2Fu; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E30u; break;
        case 0x0E30u:
            vm->cpu.ip = 0x0E30u;
            st = pr_vm_call_far(vm, 0x0E35u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x0E38u; break;
        case 0x0E38u:
            vm->cpu.ip = 0x0E38u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x0E3Bu; break;
        case 0x0E3Bu:
            vm->cpu.ip = 0x0E3Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DCEu : 0x0E3Du; break;
        case 0x0E3Du:
            vm->cpu.ip = 0x0E3Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0E40u; break;
        case 0x0E40u:
            vm->cpu.ip = 0x0E40u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0E43u; break;
        case 0x0E43u:
            vm->cpu.ip = 0x0E43u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E46u; break;
        case 0x0E46u:
            vm->cpu.ip = 0x0E46u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E49u; break;
        case 0x0E49u:
            vm->cpu.ip = 0x0E49u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(0x0001u));
            pc = 0x0E4Eu; break;
        case 0x0E4Eu:
            vm->cpu.ip = 0x0E4Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu), (uint8_t)(0x01u));
            pc = 0x0E52u; break;
        case 0x0E52u:
            vm->cpu.ip = 0x0E52u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint8_t)(0x01u));
            pc = 0x0E56u; break;
        case 0x0E56u:
            vm->cpu.ip = 0x0E56u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x0E59u; break;
        case 0x0E59u:
            vm->cpu.ip = 0x0E59u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E5Au; break;
        case 0x0E5Au:
            vm->cpu.ip = 0x0E5Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E5Bu; break;
        case 0x0E5Bu:
            vm->cpu.ip = 0x0E5Bu;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x0E5Eu; break;
        case 0x0E5Eu:
            vm->cpu.ip = 0x0E5Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E5Fu; break;
        case 0x0E5Fu:
            vm->cpu.ip = 0x0E5Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E60u; break;
        case 0x0E60u:
            vm->cpu.ip = 0x0E60u;
            st = pr_vm_call_far(vm, 0x0E65u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E65u:
            vm->cpu.ip = 0x0E65u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x0E68u; break;
        case 0x0E68u:
            vm->cpu.ip = 0x0E68u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E69u; break;
        case 0x0E69u:
            vm->cpu.ip = 0x0E69u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E6Au; break;
        case 0x0E6Au:
            vm->cpu.ip = 0x0E6Au;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x0E6Du; break;
        case 0x0E6Du:
            vm->cpu.ip = 0x0E6Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E6Eu; break;
        case 0x0E6Eu:
            vm->cpu.ip = 0x0E6Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E6Fu; break;
        case 0x0E6Fu:
            vm->cpu.ip = 0x0E6Fu;
            st = pr_vm_call_far(vm, 0x0E74u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E74u:
            vm->cpu.ip = 0x0E74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0E76u; break;
        case 0x0E76u:
            vm->cpu.ip = 0x0E76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E77u; break;
        case 0x0E77u:
            vm->cpu.ip = 0x0E77u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0E79u; break;
        case 0x0E79u:
            vm->cpu.ip = 0x0E79u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E7Au; break;
        case 0x0E7Au:
            vm->cpu.ip = 0x0E7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0E7Cu; break;
        case 0x0E7Cu:
            vm->cpu.ip = 0x0E7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E7Du; break;
        case 0x0E7Du:
            vm->cpu.ip = 0x0E7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E7Fu; break;
        case 0x0E7Fu:
            vm->cpu.ip = 0x0E7Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0E82u; break;
        case 0x0E82u:
            vm->cpu.ip = 0x0E82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E83u; break;
        case 0x0E83u:
            vm->cpu.ip = 0x0E83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0E85u; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E86u; break;
        case 0x0E86u:
            vm->cpu.ip = 0x0E86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E89u; break;
        case 0x0E89u:
            vm->cpu.ip = 0x0E89u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0E8Cu; break;
        case 0x0E8Cu:
            vm->cpu.ip = 0x0E8Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0E8Fu; break;
        case 0x0E8Fu:
            vm->cpu.ip = 0x0E8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDEu))));
            pc = 0x0E92u; break;
        case 0x0E92u:
            vm->cpu.ip = 0x0E92u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E93u; break;
        case 0x0E93u:
            vm->cpu.ip = 0x0E93u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x0E96u; break;
        case 0x0E96u:
            vm->cpu.ip = 0x0E96u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E98u; break;
        case 0x0E98u:
            vm->cpu.ip = 0x0E98u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x0E9Bu; break;
        case 0x0E9Bu:
            vm->cpu.ip = 0x0E9Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E9Du; break;
        case 0x0E9Du:
            vm->cpu.ip = 0x0E9Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0EA0u; break;
        case 0x0EA0u:
            vm->cpu.ip = 0x0EA0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EA1u; break;
        case 0x0EA1u:
            vm->cpu.ip = 0x0EA1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            st = pr_vm_call_far(vm, 0x0EA7u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EA7u:
            vm->cpu.ip = 0x0EA7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EAAu; break;
        case 0x0EAAu:
            vm->cpu.ip = 0x0EAAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EAEu; break;
        case 0x0EAEu:
            vm->cpu.ip = 0x0EAEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EB3u : 0x0EB0u; break;
        case 0x0EB0u:
            vm->cpu.ip = 0x0EB0u;
            pc = 0x1ECEu; break;
        case 0x0EB3u:
            vm->cpu.ip = 0x0EB3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x0EB7u; break;
        case 0x0EB7u:
            vm->cpu.ip = 0x0EB7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E56u : 0x0EB9u; break;
        case 0x0EB9u:
            vm->cpu.ip = 0x0EB9u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x0EBCu; break;
        case 0x0EBCu:
            vm->cpu.ip = 0x0EBCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0EBFu; break;
        case 0x0EBFu:
            vm->cpu.ip = 0x0EBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x0EC3u; break;
        case 0x0EC3u:
            vm->cpu.ip = 0x0EC3u;
            pr_vm_cbw(vm);
            pc = 0x0EC4u; break;
        case 0x0EC4u:
            vm->cpu.ip = 0x0EC4u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0EC9u; break;
        case 0x0EC9u:
            vm->cpu.ip = 0x0EC9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0ECBu; break;
        case 0x0ECBu:
            vm->cpu.ip = 0x0ECBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0ECDu; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3FE7u))));
            pc = 0x0ED1u; break;
        case 0x0ED1u:
            vm->cpu.ip = 0x0ED1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0ED9u; break;
        case 0x0ED9u:
            vm->cpu.ip = 0x0ED9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0EDCu; break;
        case 0x0EDCu:
            vm->cpu.ip = 0x0EDCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EDDu; break;
        case 0x0EDDu:
            vm->cpu.ip = 0x0EDDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EDEu; break;
        case 0x0EDEu:
            vm->cpu.ip = 0x0EDEu;
            st = pr_vm_call_far(vm, 0x0EE3u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0EE6u; break;
        case 0x0EE6u:
            vm->cpu.ip = 0x0EE6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x0EEBu; break;
        case 0x0EEBu:
            vm->cpu.ip = 0x0EEBu;
            pc = pr_cc_g(&vm->cpu) ? 0x0F3Du : 0x0EEDu; break;
        case 0x0EEDu:
            vm->cpu.ip = 0x0EEDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0EF0u; break;
        case 0x0EF0u:
            vm->cpu.ip = 0x0EF0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x0EF4u; break;
        case 0x0EF4u:
            vm->cpu.ip = 0x0EF4u;
            pr_vm_cbw(vm);
            pc = 0x0EF5u; break;
        case 0x0EF5u:
            vm->cpu.ip = 0x0EF5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0EF7u; break;
        case 0x0EF7u:
            vm->cpu.ip = 0x0EF7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0EF9u; break;
        case 0x0EF9u:
            vm->cpu.ip = 0x0EF9u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0EFBu; break;
        case 0x0EFBu:
            vm->cpu.ip = 0x0EFBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0EFEu; break;
        case 0x0EFEu:
            vm->cpu.ip = 0x0EFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0F02u; break;
        case 0x0F02u:
            vm->cpu.ip = 0x0F02u;
            pr_vm_cbw(vm);
            pc = 0x0F03u; break;
        case 0x0F03u:
            vm->cpu.ip = 0x0F03u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x0F06u; break;
        case 0x0F06u:
            vm->cpu.ip = 0x0F06u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0F08u; break;
        case 0x0F08u:
            vm->cpu.ip = 0x0F08u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F0Au; break;
        case 0x0F0Au:
            vm->cpu.ip = 0x0F0Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x3E5Bu));
            pc = 0x0F10u; break;
        case 0x0F10u:
            vm->cpu.ip = 0x0F10u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x0F13u; break;
        case 0x0F13u:
            vm->cpu.ip = 0x0F13u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.ds));
            pc = 0x0F16u; break;
        case 0x0F16u:
            vm->cpu.ip = 0x0F16u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F19u; break;
        case 0x0F19u:
            vm->cpu.ip = 0x0F19u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F1Eu; break;
        case 0x0F1Eu:
            vm->cpu.ip = 0x0F1Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F21u; break;
        case 0x0F21u:
            vm->cpu.ip = 0x0F21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x0F25u; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F26u; break;
        case 0x0F26u:
            vm->cpu.ip = 0x0F26u;
            st = pr_vm_call_far(vm, 0x0F2Bu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F2Bu:
            vm->cpu.ip = 0x0F2Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F30u; break;
        case 0x0F30u:
            vm->cpu.ip = 0x0F30u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0F36u; break;
        case 0x0F36u:
            vm->cpu.ip = 0x0F36u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F3Au; break;
        case 0x0F3Au:
            vm->cpu.ip = 0x0F3Au;
            pc = 0x11E1u; break;
        case 0x0F3Du:
            vm->cpu.ip = 0x0F3Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.es));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F49u; break;
        case 0x0F49u:
            vm->cpu.ip = 0x0F49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x0F4Du; break;
        case 0x0F4Du:
            vm->cpu.ip = 0x0F4Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x0F4Fu; break;
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FA0u : 0x0F51u; break;
        case 0x0F51u:
            vm->cpu.ip = 0x0F51u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F54u; break;
        case 0x0F54u:
            vm->cpu.ip = 0x0F54u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0F58u; break;
        case 0x0F58u:
            vm->cpu.ip = 0x0F58u;
            pr_vm_cbw(vm);
            pc = 0x0F59u; break;
        case 0x0F59u:
            vm->cpu.ip = 0x0F59u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x0F5Cu; break;
        case 0x0F5Cu:
            vm->cpu.ip = 0x0F5Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0F5Eu; break;
        case 0x0F5Eu:
            vm->cpu.ip = 0x0F5Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F60u; break;
        case 0x0F60u:
            vm->cpu.ip = 0x0F60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Du))));
            pc = 0x0F64u; break;
        case 0x0F64u:
            vm->cpu.ip = 0x0F64u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F66u; break;
        case 0x0F66u:
            vm->cpu.ip = 0x0F66u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F68u; break;
        case 0x0F68u:
            vm->cpu.ip = 0x0F68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0F6Fu; break;
        case 0x0F6Fu:
            vm->cpu.ip = 0x0F6Fu;
            pr_vm_cbw(vm);
            pc = 0x0F70u; break;
        case 0x0F70u:
            vm->cpu.ip = 0x0F70u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0F75u; break;
        case 0x0F75u:
            vm->cpu.ip = 0x0F75u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F77u; break;
        case 0x0F77u:
            vm->cpu.ip = 0x0F77u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Eu))));
            pc = 0x0F7Bu; break;
        case 0x0F7Bu:
            vm->cpu.ip = 0x0F7Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F7Du; break;
        case 0x0F7Du:
            vm->cpu.ip = 0x0F7Du;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F81u; break;
        case 0x0F81u:
            vm->cpu.ip = 0x0F81u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F84u; break;
        case 0x0F84u:
            vm->cpu.ip = 0x0F84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0F88u; break;
        case 0x0F88u:
            vm->cpu.ip = 0x0F88u;
            pr_vm_cbw(vm);
            pc = 0x0F89u; break;
        case 0x0F89u:
            vm->cpu.ip = 0x0F89u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x0F8Cu; break;
        case 0x0F8Cu:
            vm->cpu.ip = 0x0F8Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0F8Eu; break;
        case 0x0F8Eu:
            vm->cpu.ip = 0x0F8Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F90u; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Bu)));
            pc = 0x0F94u; break;
        case 0x0F94u:
            vm->cpu.ip = 0x0F94u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0F96u; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0F99u; break;
        case 0x0F99u:
            vm->cpu.ip = 0x0F99u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F9Du; break;
        case 0x0F9Du:
            vm->cpu.ip = 0x0F9Du;
            pc = 0x11E1u; break;
        case 0x0FA0u:
            vm->cpu.ip = 0x0FA0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x0FA2u; break;
        case 0x0FA2u:
            vm->cpu.ip = 0x0FA2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FF3u : 0x0FA4u; break;
        case 0x0FA4u:
            vm->cpu.ip = 0x0FA4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0FA7u; break;
        case 0x0FA7u:
            vm->cpu.ip = 0x0FA7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0FABu; break;
        case 0x0FABu:
            vm->cpu.ip = 0x0FABu;
            pr_vm_cbw(vm);
            pc = 0x0FACu; break;
        case 0x0FACu:
            vm->cpu.ip = 0x0FACu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x0FAFu; break;
        case 0x0FAFu:
            vm->cpu.ip = 0x0FAFu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0FB1u; break;
        case 0x0FB1u:
            vm->cpu.ip = 0x0FB1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FB3u; break;
        case 0x0FB3u:
            vm->cpu.ip = 0x0FB3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Du))));
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FB9u; break;
        case 0x0FB9u:
            vm->cpu.ip = 0x0FB9u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0FBBu; break;
        case 0x0FBBu:
            vm->cpu.ip = 0x0FBBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0FBEu; break;
        case 0x0FBEu:
            vm->cpu.ip = 0x0FBEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            pr_vm_cbw(vm);
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x0FC6u; break;
        case 0x0FC6u:
            vm->cpu.ip = 0x0FC6u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FCAu; break;
        case 0x0FCAu:
            vm->cpu.ip = 0x0FCAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Eu))));
            pc = 0x0FCEu; break;
        case 0x0FCEu:
            vm->cpu.ip = 0x0FCEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FD0u; break;
        case 0x0FD0u:
            vm->cpu.ip = 0x0FD0u;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x0FD2u; break;
        case 0x0FD2u:
            vm->cpu.ip = 0x0FD2u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0FD7u; break;
        case 0x0FD7u:
            vm->cpu.ip = 0x0FD7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0FDBu; break;
        case 0x0FDBu:
            vm->cpu.ip = 0x0FDBu;
            pr_vm_cbw(vm);
            pc = 0x0FDCu; break;
        case 0x0FDCu:
            vm->cpu.ip = 0x0FDCu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x0FDFu; break;
        case 0x0FDFu:
            vm->cpu.ip = 0x0FDFu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0FE1u; break;
        case 0x0FE1u:
            vm->cpu.ip = 0x0FE1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Bu)));
            pc = 0x0FE7u; break;
        case 0x0FE7u:
            vm->cpu.ip = 0x0FE7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0FECu; break;
        case 0x0FECu:
            vm->cpu.ip = 0x0FECu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FF0u; break;
        case 0x0FF0u:
            vm->cpu.ip = 0x0FF0u;
            pc = 0x11E1u; break;
        case 0x0FF3u:
            vm->cpu.ip = 0x0FF3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Bu);
            pc = 0x0FF5u; break;
        case 0x0FF5u:
            vm->cpu.ip = 0x0FF5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1046u : 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x0FFAu; break;
        case 0x0FFAu:
            vm->cpu.ip = 0x0FFAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0FFEu; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_vm_cbw(vm);
            pc = 0x0FFFu; break;
        case 0x0FFFu:
            vm->cpu.ip = 0x0FFFu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x1002u; break;
        case 0x1002u:
            vm->cpu.ip = 0x1002u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1004u; break;
        case 0x1004u:
            vm->cpu.ip = 0x1004u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1006u; break;
        case 0x1006u:
            vm->cpu.ip = 0x1006u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Du))));
            pc = 0x100Au; break;
        case 0x100Au:
            vm->cpu.ip = 0x100Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x100Cu; break;
        case 0x100Cu:
            vm->cpu.ip = 0x100Cu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x100Eu; break;
        case 0x100Eu:
            vm->cpu.ip = 0x100Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1011u; break;
        case 0x1011u:
            vm->cpu.ip = 0x1011u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            pr_vm_cbw(vm);
            pc = 0x1016u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x101Bu; break;
        case 0x101Bu:
            vm->cpu.ip = 0x101Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x101Du; break;
        case 0x101Du:
            vm->cpu.ip = 0x101Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Eu))));
            pc = 0x1021u; break;
        case 0x1021u:
            vm->cpu.ip = 0x1021u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x1025u; break;
        case 0x1025u:
            vm->cpu.ip = 0x1025u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1027u; break;
        case 0x1027u:
            vm->cpu.ip = 0x1027u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x102Au; break;
        case 0x102Au:
            vm->cpu.ip = 0x102Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x102Eu; break;
        case 0x102Eu:
            vm->cpu.ip = 0x102Eu;
            pr_vm_cbw(vm);
            pc = 0x102Fu; break;
        case 0x102Fu:
            vm->cpu.ip = 0x102Fu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x1032u; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1034u; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Bu)));
            pc = 0x103Au; break;
        case 0x103Au:
            vm->cpu.ip = 0x103Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x103Cu; break;
        case 0x103Cu:
            vm->cpu.ip = 0x103Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x103Fu; break;
        case 0x103Fu:
            vm->cpu.ip = 0x103Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x1043u; break;
        case 0x1043u:
            vm->cpu.ip = 0x1043u;
            pc = 0x11E1u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Cu);
            pc = 0x1048u; break;
        case 0x1048u:
            vm->cpu.ip = 0x1048u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1099u : 0x104Au; break;
        case 0x104Au:
            vm->cpu.ip = 0x104Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x104Du; break;
        case 0x104Du:
            vm->cpu.ip = 0x104Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1051u; break;
        case 0x1051u:
            vm->cpu.ip = 0x1051u;
            pr_vm_cbw(vm);
            pc = 0x1052u; break;
        case 0x1052u:
            vm->cpu.ip = 0x1052u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x1055u; break;
        case 0x1055u:
            vm->cpu.ip = 0x1055u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1057u; break;
        case 0x1057u:
            vm->cpu.ip = 0x1057u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1059u; break;
        case 0x1059u:
            vm->cpu.ip = 0x1059u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Du))));
            pc = 0x105Du; break;
        case 0x105Du:
            vm->cpu.ip = 0x105Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x105Fu; break;
        case 0x105Fu:
            vm->cpu.ip = 0x105Fu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1061u; break;
        case 0x1061u:
            vm->cpu.ip = 0x1061u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            pr_vm_cbw(vm);
            pc = 0x1069u; break;
        case 0x1069u:
            vm->cpu.ip = 0x1069u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x106Cu; break;
        case 0x106Cu:
            vm->cpu.ip = 0x106Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x106Eu; break;
        case 0x106Eu:
            vm->cpu.ip = 0x106Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Eu))));
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1076u; break;
        case 0x1076u:
            vm->cpu.ip = 0x1076u;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x1078u; break;
        case 0x1078u:
            vm->cpu.ip = 0x1078u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x107Au; break;
        case 0x107Au:
            vm->cpu.ip = 0x107Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x107Du; break;
        case 0x107Du:
            vm->cpu.ip = 0x107Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1081u; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            pr_vm_cbw(vm);
            pc = 0x1082u; break;
        case 0x1082u:
            vm->cpu.ip = 0x1082u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x1085u; break;
        case 0x1085u:
            vm->cpu.ip = 0x1085u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1087u; break;
        case 0x1087u:
            vm->cpu.ip = 0x1087u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1089u; break;
        case 0x1089u:
            vm->cpu.ip = 0x1089u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E5Bu)));
            pc = 0x108Du; break;
        case 0x108Du:
            vm->cpu.ip = 0x108Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x108Fu; break;
        case 0x108Fu:
            vm->cpu.ip = 0x108Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x1096u; break;
        case 0x1096u:
            vm->cpu.ip = 0x1096u;
            pc = 0x11E1u; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x109Bu; break;
        case 0x109Bu:
            vm->cpu.ip = 0x109Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x10ECu : 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x10A0u; break;
        case 0x10A0u:
            vm->cpu.ip = 0x10A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x10A4u; break;
        case 0x10A4u:
            vm->cpu.ip = 0x10A4u;
            pr_vm_cbw(vm);
            pc = 0x10A5u; break;
        case 0x10A5u:
            vm->cpu.ip = 0x10A5u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x10A8u; break;
        case 0x10A8u:
            vm->cpu.ip = 0x10A8u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x10AAu; break;
        case 0x10AAu:
            vm->cpu.ip = 0x10AAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x10ACu; break;
        case 0x10ACu:
            vm->cpu.ip = 0x10ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E71u))));
            pc = 0x10B0u; break;
        case 0x10B0u:
            vm->cpu.ip = 0x10B0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x10B2u; break;
        case 0x10B2u:
            vm->cpu.ip = 0x10B2u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x10B4u; break;
        case 0x10B4u:
            vm->cpu.ip = 0x10B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x10B7u; break;
        case 0x10B7u:
            vm->cpu.ip = 0x10B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x10BBu; break;
        case 0x10BBu:
            vm->cpu.ip = 0x10BBu;
            pr_vm_cbw(vm);
            pc = 0x10BCu; break;
        case 0x10BCu:
            vm->cpu.ip = 0x10BCu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x10BFu; break;
        case 0x10BFu:
            vm->cpu.ip = 0x10BFu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x10C1u; break;
        case 0x10C1u:
            vm->cpu.ip = 0x10C1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x10C3u; break;
        case 0x10C3u:
            vm->cpu.ip = 0x10C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E72u))));
            pc = 0x10C7u; break;
        case 0x10C7u:
            vm->cpu.ip = 0x10C7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x10C9u; break;
        case 0x10C9u:
            vm->cpu.ip = 0x10C9u;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x10CBu; break;
        case 0x10CBu:
            vm->cpu.ip = 0x10CBu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x10CDu; break;
        case 0x10CDu:
            vm->cpu.ip = 0x10CDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x10D0u; break;
        case 0x10D0u:
            vm->cpu.ip = 0x10D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x10D4u; break;
        case 0x10D4u:
            vm->cpu.ip = 0x10D4u;
            pr_vm_cbw(vm);
            pc = 0x10D5u; break;
        case 0x10D5u:
            vm->cpu.ip = 0x10D5u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x10D8u; break;
        case 0x10D8u:
            vm->cpu.ip = 0x10D8u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x10DAu; break;
        case 0x10DAu:
            vm->cpu.ip = 0x10DAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x10DCu; break;
        case 0x10DCu:
            vm->cpu.ip = 0x10DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E6Fu)));
            pc = 0x10E0u; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x10E2u; break;
        case 0x10E2u:
            vm->cpu.ip = 0x10E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x10E5u; break;
        case 0x10E5u:
            vm->cpu.ip = 0x10E5u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x10E9u; break;
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            pc = 0x11E1u; break;
        case 0x10ECu:
            vm->cpu.ip = 0x10ECu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x10EEu; break;
        case 0x10EEu:
            vm->cpu.ip = 0x10EEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x113Fu : 0x10F0u; break;
        case 0x10F0u:
            vm->cpu.ip = 0x10F0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x10F3u; break;
        case 0x10F3u:
            vm->cpu.ip = 0x10F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x10F7u; break;
        case 0x10F7u:
            vm->cpu.ip = 0x10F7u;
            pr_vm_cbw(vm);
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x10FFu; break;
        case 0x10FFu:
            vm->cpu.ip = 0x10FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E65u))));
            pc = 0x1103u; break;
        case 0x1103u:
            vm->cpu.ip = 0x1103u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1105u; break;
        case 0x1105u:
            vm->cpu.ip = 0x1105u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x110Eu; break;
        case 0x110Eu:
            vm->cpu.ip = 0x110Eu;
            pr_vm_cbw(vm);
            pc = 0x110Fu; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x1112u; break;
        case 0x1112u:
            vm->cpu.ip = 0x1112u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1116u; break;
        case 0x1116u:
            vm->cpu.ip = 0x1116u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E66u))));
            pc = 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x111Cu; break;
        case 0x111Cu:
            vm->cpu.ip = 0x111Cu;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x111Eu; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1120u; break;
        case 0x1120u:
            vm->cpu.ip = 0x1120u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1123u; break;
        case 0x1123u:
            vm->cpu.ip = 0x1123u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1127u; break;
        case 0x1127u:
            vm->cpu.ip = 0x1127u;
            pr_vm_cbw(vm);
            pc = 0x1128u; break;
        case 0x1128u:
            vm->cpu.ip = 0x1128u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x112Bu; break;
        case 0x112Bu:
            vm->cpu.ip = 0x112Bu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x112Du; break;
        case 0x112Du:
            vm->cpu.ip = 0x112Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x112Fu; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E63u)));
            pc = 0x1133u; break;
        case 0x1133u:
            vm->cpu.ip = 0x1133u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1135u; break;
        case 0x1135u:
            vm->cpu.ip = 0x1135u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1138u; break;
        case 0x1138u:
            vm->cpu.ip = 0x1138u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            pc = 0x11E1u; break;
        case 0x113Fu:
            vm->cpu.ip = 0x113Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x1141u; break;
        case 0x1141u:
            vm->cpu.ip = 0x1141u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1191u : 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1146u; break;
        case 0x1146u:
            vm->cpu.ip = 0x1146u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x114Au; break;
        case 0x114Au:
            vm->cpu.ip = 0x114Au;
            pr_vm_cbw(vm);
            pc = 0x114Bu; break;
        case 0x114Bu:
            vm->cpu.ip = 0x114Bu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x114Eu; break;
        case 0x114Eu:
            vm->cpu.ip = 0x114Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1150u; break;
        case 0x1150u:
            vm->cpu.ip = 0x1150u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1152u; break;
        case 0x1152u:
            vm->cpu.ip = 0x1152u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E71u))));
            pc = 0x1156u; break;
        case 0x1156u:
            vm->cpu.ip = 0x1156u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1158u; break;
        case 0x1158u:
            vm->cpu.ip = 0x1158u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x115Au; break;
        case 0x115Au:
            vm->cpu.ip = 0x115Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x115Du; break;
        case 0x115Du:
            vm->cpu.ip = 0x115Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1161u; break;
        case 0x1161u:
            vm->cpu.ip = 0x1161u;
            pr_vm_cbw(vm);
            pc = 0x1162u; break;
        case 0x1162u:
            vm->cpu.ip = 0x1162u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x1165u; break;
        case 0x1165u:
            vm->cpu.ip = 0x1165u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1167u; break;
        case 0x1167u:
            vm->cpu.ip = 0x1167u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1169u; break;
        case 0x1169u:
            vm->cpu.ip = 0x1169u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E72u))));
            pc = 0x116Du; break;
        case 0x116Du:
            vm->cpu.ip = 0x116Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x116Fu; break;
        case 0x116Fu:
            vm->cpu.ip = 0x116Fu;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x1171u; break;
        case 0x1171u:
            vm->cpu.ip = 0x1171u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1173u; break;
        case 0x1173u:
            vm->cpu.ip = 0x1173u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1176u; break;
        case 0x1176u:
            vm->cpu.ip = 0x1176u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x117Au; break;
        case 0x117Au:
            vm->cpu.ip = 0x117Au;
            pr_vm_cbw(vm);
            pc = 0x117Bu; break;
        case 0x117Bu:
            vm->cpu.ip = 0x117Bu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x117Eu; break;
        case 0x117Eu:
            vm->cpu.ip = 0x117Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1180u; break;
        case 0x1180u:
            vm->cpu.ip = 0x1180u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1182u; break;
        case 0x1182u:
            vm->cpu.ip = 0x1182u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E6Fu)));
            pc = 0x1186u; break;
        case 0x1186u:
            vm->cpu.ip = 0x1186u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1188u; break;
        case 0x1188u:
            vm->cpu.ip = 0x1188u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x118Fu; break;
        case 0x118Fu:
            vm->cpu.ip = 0x118Fu;
            pc = 0x11E1u; break;
        case 0x1191u:
            vm->cpu.ip = 0x1191u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x1193u; break;
        case 0x1193u:
            vm->cpu.ip = 0x1193u;
            pc = pr_cc_ne(&vm->cpu) ? 0x11E1u : 0x1195u; break;
        case 0x1195u:
            vm->cpu.ip = 0x1195u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1198u; break;
        case 0x1198u:
            vm->cpu.ip = 0x1198u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x119Cu; break;
        case 0x119Cu:
            vm->cpu.ip = 0x119Cu;
            pr_vm_cbw(vm);
            pc = 0x119Du; break;
        case 0x119Du:
            vm->cpu.ip = 0x119Du;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x11A0u; break;
        case 0x11A0u:
            vm->cpu.ip = 0x11A0u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x11A2u; break;
        case 0x11A2u:
            vm->cpu.ip = 0x11A2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x11A4u; break;
        case 0x11A4u:
            vm->cpu.ip = 0x11A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E71u))));
            pc = 0x11A8u; break;
        case 0x11A8u:
            vm->cpu.ip = 0x11A8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11AAu; break;
        case 0x11AAu:
            vm->cpu.ip = 0x11AAu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x11ACu; break;
        case 0x11ACu:
            vm->cpu.ip = 0x11ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x11AFu; break;
        case 0x11AFu:
            vm->cpu.ip = 0x11AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x11B3u; break;
        case 0x11B3u:
            vm->cpu.ip = 0x11B3u;
            pr_vm_cbw(vm);
            pc = 0x11B4u; break;
        case 0x11B4u:
            vm->cpu.ip = 0x11B4u;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x11B7u; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x11B9u; break;
        case 0x11B9u:
            vm->cpu.ip = 0x11B9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x11BBu; break;
        case 0x11BBu:
            vm->cpu.ip = 0x11BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E72u))));
            pc = 0x11BFu; break;
        case 0x11BFu:
            vm->cpu.ip = 0x11BFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11C1u; break;
        case 0x11C1u:
            vm->cpu.ip = 0x11C1u;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x11C3u; break;
        case 0x11C3u:
            vm->cpu.ip = 0x11C3u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x11C5u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x11C8u; break;
        case 0x11C8u:
            vm->cpu.ip = 0x11C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x11CCu; break;
        case 0x11CCu:
            vm->cpu.ip = 0x11CCu;
            pr_vm_cbw(vm);
            pc = 0x11CDu; break;
        case 0x11CDu:
            vm->cpu.ip = 0x11CDu;
            vm->cpu.dx = (uint16_t)(0x001Cu);
            pc = 0x11D0u; break;
        case 0x11D0u:
            vm->cpu.ip = 0x11D0u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x11D2u; break;
        case 0x11D2u:
            vm->cpu.ip = 0x11D2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x11D4u; break;
        case 0x11D4u:
            vm->cpu.ip = 0x11D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3E6Fu)));
            pc = 0x11D8u; break;
        case 0x11D8u:
            vm->cpu.ip = 0x11D8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x11DAu; break;
        case 0x11DAu:
            vm->cpu.ip = 0x11DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x11DDu; break;
        case 0x11DDu:
            vm->cpu.ip = 0x11DDu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint16_t)(vm->cpu.ax));
            pc = 0x11E1u; break;
        case 0x11E1u:
            vm->cpu.ip = 0x11E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x11E4u; break;
        case 0x11E4u:
            vm->cpu.ip = 0x11E4u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x11E8u; break;
        case 0x11E8u:
            vm->cpu.ip = 0x11E8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x11EEu; break;
        case 0x11EEu:
            vm->cpu.ip = 0x11EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x11F1u; break;
        case 0x11F1u:
            vm->cpu.ip = 0x11F1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x11F4u; break;
        case 0x11F4u:
            vm->cpu.ip = 0x11F4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x11F7u; break;
        case 0x11F7u:
            vm->cpu.ip = 0x11F7u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x11FBu; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            st = pr_vm_call_far(vm, 0x1200u, 0x0085u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1200u:
            vm->cpu.ip = 0x1200u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1203u; break;
        case 0x1203u:
            vm->cpu.ip = 0x1203u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u), (uint8_t)(0x00u));
            pc = 0x1208u; break;
        case 0x1208u:
            vm->cpu.ip = 0x1208u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(0x00u));
            pc = 0x120Cu; break;
        case 0x120Cu:
            vm->cpu.ip = 0x120Cu;
            pc = 0x1211u; break;
        case 0x120Eu:
            vm->cpu.ip = 0x120Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1211u; break;
        case 0x1211u:
            vm->cpu.ip = 0x1211u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1214u; break;
        case 0x1214u:
            vm->cpu.ip = 0x1214u;
            pr_vm_cbw(vm);
            pc = 0x1215u; break;
        case 0x1215u:
            vm->cpu.ip = 0x1215u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1218u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x121Au; break;
        case 0x121Au:
            vm->cpu.ip = 0x121Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(0x00u));
            pc = 0x121Fu; break;
        case 0x121Fu:
            vm->cpu.ip = 0x121Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(0x01u));
            pc = 0x1223u; break;
        case 0x1223u:
            vm->cpu.ip = 0x1223u;
            pc = 0x1228u; break;
        case 0x1225u:
            vm->cpu.ip = 0x1225u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1228u; break;
        case 0x1228u:
            vm->cpu.ip = 0x1228u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x122Au; break;
        case 0x122Au:
            vm->cpu.ip = 0x122Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Bu; break;
        case 0x122Bu:
            vm->cpu.ip = 0x122Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x122Du; break;
        case 0x122Du:
            vm->cpu.ip = 0x122Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Eu; break;
        case 0x122Eu:
            vm->cpu.ip = 0x122Eu;
            st = pr_vm_call_far(vm, 0x1233u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1233u:
            vm->cpu.ip = 0x1233u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1236u; break;
        case 0x1236u:
            vm->cpu.ip = 0x1236u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x1239u; break;
        case 0x1239u:
            vm->cpu.ip = 0x1239u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x123Bu; break;
        case 0x123Bu:
            vm->cpu.ip = 0x123Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1252u : 0x123Du; break;
        case 0x123Du:
            vm->cpu.ip = 0x123Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1240u; break;
        case 0x1240u:
            vm->cpu.ip = 0x1240u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1242u; break;
        case 0x1242u:
            vm->cpu.ip = 0x1242u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1249u : 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1247u; break;
        case 0x1247u:
            vm->cpu.ip = 0x1247u;
            pc = 0x1250u; break;
        case 0x1249u:
            vm->cpu.ip = 0x1249u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x124Bu; break;
        case 0x124Bu:
            vm->cpu.ip = 0x124Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1250u : 0x124Du; break;
        case 0x124Du:
            vm->cpu.ip = 0x124Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1250u; break;
        case 0x1250u:
            vm->cpu.ip = 0x1250u;
            pc = 0x12A5u; break;
        case 0x1252u:
            vm->cpu.ip = 0x1252u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1254u; break;
        case 0x1254u:
            vm->cpu.ip = 0x1254u;
            pc = pr_cc_ne(&vm->cpu) ? 0x126Bu : 0x1256u; break;
        case 0x1256u:
            vm->cpu.ip = 0x1256u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1259u; break;
        case 0x1259u:
            vm->cpu.ip = 0x1259u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x125Bu; break;
        case 0x125Bu:
            vm->cpu.ip = 0x125Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1262u : 0x125Du; break;
        case 0x125Du:
            vm->cpu.ip = 0x125Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1260u; break;
        case 0x1260u:
            vm->cpu.ip = 0x1260u;
            pc = 0x1269u; break;
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1264u; break;
        case 0x1264u:
            vm->cpu.ip = 0x1264u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1269u : 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1269u; break;
        case 0x1269u:
            vm->cpu.ip = 0x1269u;
            pc = 0x12A5u; break;
        case 0x126Bu:
            vm->cpu.ip = 0x126Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x126Du; break;
        case 0x126Du:
            vm->cpu.ip = 0x126Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1284u : 0x126Fu; break;
        case 0x126Fu:
            vm->cpu.ip = 0x126Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1272u; break;
        case 0x1272u:
            vm->cpu.ip = 0x1272u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1274u; break;
        case 0x1274u:
            vm->cpu.ip = 0x1274u;
            pc = pr_cc_ne(&vm->cpu) ? 0x127Bu : 0x1276u; break;
        case 0x1276u:
            vm->cpu.ip = 0x1276u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1279u; break;
        case 0x1279u:
            vm->cpu.ip = 0x1279u;
            pc = 0x1282u; break;
        case 0x127Bu:
            vm->cpu.ip = 0x127Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x127Du; break;
        case 0x127Du:
            vm->cpu.ip = 0x127Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1282u : 0x127Fu; break;
        case 0x127Fu:
            vm->cpu.ip = 0x127Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1282u; break;
        case 0x1282u:
            vm->cpu.ip = 0x1282u;
            pc = 0x12A5u; break;
        case 0x1284u:
            vm->cpu.ip = 0x1284u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x1286u; break;
        case 0x1286u:
            vm->cpu.ip = 0x1286u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12A5u : 0x1288u; break;
        case 0x1288u:
            vm->cpu.ip = 0x1288u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x128Bu; break;
        case 0x128Bu:
            vm->cpu.ip = 0x128Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x128Du; break;
        case 0x128Du:
            vm->cpu.ip = 0x128Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1294u : 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1292u; break;
        case 0x1292u:
            vm->cpu.ip = 0x1292u;
            pc = 0x12A5u; break;
        case 0x1294u:
            vm->cpu.ip = 0x1294u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1296u; break;
        case 0x1296u:
            vm->cpu.ip = 0x1296u;
            pc = pr_cc_ne(&vm->cpu) ? 0x129Du : 0x1298u; break;
        case 0x1298u:
            vm->cpu.ip = 0x1298u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x129Bu; break;
        case 0x129Bu:
            vm->cpu.ip = 0x129Bu;
            pc = 0x12A5u; break;
        case 0x129Du:
            vm->cpu.ip = 0x129Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x129Fu; break;
        case 0x129Fu:
            vm->cpu.ip = 0x129Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x12A5u : 0x12A1u; break;
        case 0x12A1u:
            vm->cpu.ip = 0x12A1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x12A5u; break;
        case 0x12A5u:
            vm->cpu.ip = 0x12A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x12A8u; break;
        case 0x12A8u:
            vm->cpu.ip = 0x12A8u;
            pr_vm_cbw(vm);
            pc = 0x12A9u; break;
        case 0x12A9u:
            vm->cpu.ip = 0x12A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x12ACu; break;
        case 0x12ACu:
            vm->cpu.ip = 0x12ACu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x12AEu; break;
        case 0x12AEu:
            vm->cpu.ip = 0x12AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x12B2u; break;
        case 0x12B2u:
            vm->cpu.ip = 0x12B2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x12B5u; break;
        case 0x12B5u:
            vm->cpu.ip = 0x12B5u;
            pc = pr_cc_ae(&vm->cpu) ? 0x12C7u : 0x12B7u; break;
        case 0x12B7u:
            vm->cpu.ip = 0x12B7u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x12BAu; break;
        case 0x12BAu:
            vm->cpu.ip = 0x12BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x12BDu; break;
        case 0x12BDu:
            vm->cpu.ip = 0x12BDu;
            pr_vm_cbw(vm);
            pc = 0x12BEu; break;
        case 0x12BEu:
            vm->cpu.ip = 0x12BEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x12C1u; break;
        case 0x12C1u:
            vm->cpu.ip = 0x12C1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x12C3u; break;
        case 0x12C3u:
            vm->cpu.ip = 0x12C3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x12C7u; break;
        case 0x12C7u:
            vm->cpu.ip = 0x12C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x12CBu; break;
        case 0x12CBu:
            vm->cpu.ip = 0x12CBu;
            pc = pr_cc_e(&vm->cpu) ? 0x12D0u : 0x12CDu; break;
        case 0x12CDu:
            vm->cpu.ip = 0x12CDu;
            pc = 0x1225u; break;
        case 0x12D0u:
            vm->cpu.ip = 0x12D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x12D3u; break;
        case 0x12D3u:
            vm->cpu.ip = 0x12D3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x12D6u; break;
        case 0x12D6u:
            vm->cpu.ip = 0x12D6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.es));
            pc = 0x12D9u; break;
        case 0x12D9u:
            vm->cpu.ip = 0x12D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x12DCu; break;
        case 0x12DCu:
            vm->cpu.ip = 0x12DCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x12DEu; break;
        case 0x12DEu:
            vm->cpu.ip = 0x12DEu;
            pc = pr_cc_e(&vm->cpu) ? 0x12E3u : 0x12E0u; break;
        case 0x12E0u:
            vm->cpu.ip = 0x12E0u;
            pc = 0x1551u; break;
        case 0x12E3u:
            vm->cpu.ip = 0x12E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x12E6u; break;
        case 0x12E6u:
            vm->cpu.ip = 0x12E6u;
            pr_vm_cbw(vm);
            pc = 0x12E7u; break;
        case 0x12E7u:
            vm->cpu.ip = 0x12E7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x12EAu; break;
        case 0x12EAu:
            vm->cpu.ip = 0x12EAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x12ECu; break;
        case 0x12ECu:
            vm->cpu.ip = 0x12ECu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12F1u; break;
        case 0x12F1u:
            vm->cpu.ip = 0x12F1u;
            pc = pr_cc_be(&vm->cpu) ? 0x131Cu : 0x12F3u; break;
        case 0x12F3u:
            vm->cpu.ip = 0x12F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x12F6u; break;
        case 0x12F6u:
            vm->cpu.ip = 0x12F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x12FAu; break;
        case 0x12FAu:
            vm->cpu.ip = 0x12FAu;
            pr_vm_cbw(vm);
            pc = 0x12FBu; break;
        case 0x12FBu:
            vm->cpu.ip = 0x12FBu;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1300u; break;
        case 0x1300u:
            vm->cpu.ip = 0x1300u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1302u; break;
        case 0x1302u:
            vm->cpu.ip = 0x1302u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F31u)));
            pc = 0x1306u; break;
        case 0x1306u:
            vm->cpu.ip = 0x1306u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1309u; break;
        case 0x1309u:
            vm->cpu.ip = 0x1309u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x130Du; break;
        case 0x130Du:
            vm->cpu.ip = 0x130Du;
            pc = pr_cc_ae(&vm->cpu) ? 0x131Cu : 0x130Fu; break;
        case 0x130Fu:
            vm->cpu.ip = 0x130Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1312u; break;
        case 0x1312u:
            vm->cpu.ip = 0x1312u;
            pr_vm_cbw(vm);
            pc = 0x1313u; break;
        case 0x1313u:
            vm->cpu.ip = 0x1313u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1316u; break;
        case 0x1316u:
            vm->cpu.ip = 0x1316u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1318u; break;
        case 0x1318u:
            vm->cpu.ip = 0x1318u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x131Cu; break;
        case 0x131Cu:
            vm->cpu.ip = 0x131Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x131Fu; break;
        case 0x131Fu:
            vm->cpu.ip = 0x131Fu;
            pr_vm_cbw(vm);
            pc = 0x1320u; break;
        case 0x1320u:
            vm->cpu.ip = 0x1320u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1325u; break;
        case 0x1325u:
            vm->cpu.ip = 0x1325u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x132Au; break;
        case 0x132Au:
            vm->cpu.ip = 0x132Au;
            pc = pr_cc_be(&vm->cpu) ? 0x1355u : 0x132Cu; break;
        case 0x132Cu:
            vm->cpu.ip = 0x132Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x132Fu; break;
        case 0x132Fu:
            vm->cpu.ip = 0x132Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1333u; break;
        case 0x1333u:
            vm->cpu.ip = 0x1333u;
            pr_vm_cbw(vm);
            pc = 0x1334u; break;
        case 0x1334u:
            vm->cpu.ip = 0x1334u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1337u; break;
        case 0x1337u:
            vm->cpu.ip = 0x1337u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1339u; break;
        case 0x1339u:
            vm->cpu.ip = 0x1339u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x133Bu; break;
        case 0x133Bu:
            vm->cpu.ip = 0x133Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F33u)));
            pc = 0x133Fu; break;
        case 0x133Fu:
            vm->cpu.ip = 0x133Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1342u; break;
        case 0x1342u:
            vm->cpu.ip = 0x1342u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x1346u; break;
        case 0x1346u:
            vm->cpu.ip = 0x1346u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1355u : 0x1348u; break;
        case 0x1348u:
            vm->cpu.ip = 0x1348u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x134Bu; break;
        case 0x134Bu:
            vm->cpu.ip = 0x134Bu;
            pr_vm_cbw(vm);
            pc = 0x134Cu; break;
        case 0x134Cu:
            vm->cpu.ip = 0x134Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x134Fu; break;
        case 0x134Fu:
            vm->cpu.ip = 0x134Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1351u; break;
        case 0x1351u:
            vm->cpu.ip = 0x1351u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1355u; break;
        case 0x1355u:
            vm->cpu.ip = 0x1355u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1358u; break;
        case 0x1358u:
            vm->cpu.ip = 0x1358u;
            pr_vm_cbw(vm);
            pc = 0x1359u; break;
        case 0x1359u:
            vm->cpu.ip = 0x1359u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x135Cu; break;
        case 0x135Cu:
            vm->cpu.ip = 0x135Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x135Eu; break;
        case 0x135Eu:
            vm->cpu.ip = 0x135Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1363u; break;
        case 0x1363u:
            vm->cpu.ip = 0x1363u;
            pc = pr_cc_be(&vm->cpu) ? 0x138Fu : 0x1365u; break;
        case 0x1365u:
            vm->cpu.ip = 0x1365u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1368u; break;
        case 0x1368u:
            vm->cpu.ip = 0x1368u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x136Cu; break;
        case 0x136Cu:
            vm->cpu.ip = 0x136Cu;
            pr_vm_cbw(vm);
            pc = 0x136Du; break;
        case 0x136Du:
            vm->cpu.ip = 0x136Du;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1370u; break;
        case 0x1370u:
            vm->cpu.ip = 0x1370u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1372u; break;
        case 0x1372u:
            vm->cpu.ip = 0x1372u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1374u; break;
        case 0x1374u:
            vm->cpu.ip = 0x1374u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F35u)));
            pc = 0x1378u; break;
        case 0x1378u:
            vm->cpu.ip = 0x1378u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x137Bu; break;
        case 0x137Bu:
            vm->cpu.ip = 0x137Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x137Fu; break;
        case 0x137Fu:
            vm->cpu.ip = 0x137Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x138Fu : 0x1381u; break;
        case 0x1381u:
            vm->cpu.ip = 0x1381u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1384u; break;
        case 0x1384u:
            vm->cpu.ip = 0x1384u;
            pr_vm_cbw(vm);
            pc = 0x1385u; break;
        case 0x1385u:
            vm->cpu.ip = 0x1385u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1388u; break;
        case 0x1388u:
            vm->cpu.ip = 0x1388u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x138Au; break;
        case 0x138Au:
            vm->cpu.ip = 0x138Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x138Fu; break;
        case 0x138Fu:
            vm->cpu.ip = 0x138Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            pr_vm_cbw(vm);
            pc = 0x1393u; break;
        case 0x1393u:
            vm->cpu.ip = 0x1393u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1396u; break;
        case 0x1396u:
            vm->cpu.ip = 0x1396u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1398u; break;
        case 0x1398u:
            vm->cpu.ip = 0x1398u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x139Du; break;
        case 0x139Du:
            vm->cpu.ip = 0x139Du;
            pc = pr_cc_be(&vm->cpu) ? 0x13C8u : 0x139Fu; break;
        case 0x139Fu:
            vm->cpu.ip = 0x139Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x13A2u; break;
        case 0x13A2u:
            vm->cpu.ip = 0x13A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x13A6u; break;
        case 0x13A6u:
            vm->cpu.ip = 0x13A6u;
            pr_vm_cbw(vm);
            pc = 0x13A7u; break;
        case 0x13A7u:
            vm->cpu.ip = 0x13A7u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x13AAu; break;
        case 0x13AAu:
            vm->cpu.ip = 0x13AAu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x13ACu; break;
        case 0x13ACu:
            vm->cpu.ip = 0x13ACu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13AEu; break;
        case 0x13AEu:
            vm->cpu.ip = 0x13AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F37u)));
            pc = 0x13B2u; break;
        case 0x13B2u:
            vm->cpu.ip = 0x13B2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x13B5u; break;
        case 0x13B5u:
            vm->cpu.ip = 0x13B5u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x13B9u; break;
        case 0x13B9u:
            vm->cpu.ip = 0x13B9u;
            pc = pr_cc_ae(&vm->cpu) ? 0x13C8u : 0x13BBu; break;
        case 0x13BBu:
            vm->cpu.ip = 0x13BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x13BEu; break;
        case 0x13BEu:
            vm->cpu.ip = 0x13BEu;
            pr_vm_cbw(vm);
            pc = 0x13BFu; break;
        case 0x13BFu:
            vm->cpu.ip = 0x13BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x13C2u; break;
        case 0x13C2u:
            vm->cpu.ip = 0x13C2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x13C4u; break;
        case 0x13C4u:
            vm->cpu.ip = 0x13C4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x13C8u; break;
        case 0x13C8u:
            vm->cpu.ip = 0x13C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x13CBu; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x13D0u; break;
        case 0x13D0u:
            vm->cpu.ip = 0x13D0u;
            pr_vm_cbw(vm);
            pc = 0x13D1u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x13D3u; break;
        case 0x13D3u:
            vm->cpu.ip = 0x13D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x13D6u; break;
        case 0x13D6u:
            vm->cpu.ip = 0x13D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x13DAu; break;
        case 0x13DAu:
            vm->cpu.ip = 0x13DAu;
            pr_vm_cbw(vm);
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13DDu; break;
        case 0x13DDu:
            vm->cpu.ip = 0x13DDu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x13DFu; break;
        case 0x13DFu:
            vm->cpu.ip = 0x13DFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x13E1u; break;
        case 0x13E1u:
            vm->cpu.ip = 0x13E1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x13E3u; break;
        case 0x13E3u:
            vm->cpu.ip = 0x13E3u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA3u))));
            pc = 0x13E7u; break;
        case 0x13E7u:
            vm->cpu.ip = 0x13E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x13EAu; break;
        case 0x13EAu:
            vm->cpu.ip = 0x13EAu;
            pr_vm_cbw(vm);
            pc = 0x13EBu; break;
        case 0x13EBu:
            vm->cpu.ip = 0x13EBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x13EEu; break;
        case 0x13EEu:
            vm->cpu.ip = 0x13EEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x13F0u; break;
        case 0x13F0u:
            vm->cpu.ip = 0x13F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x13F4u; break;
        case 0x13F4u:
            vm->cpu.ip = 0x13F4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x13F6u; break;
        case 0x13F6u:
            vm->cpu.ip = 0x13F6u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1424u : 0x13F8u; break;
        case 0x13F8u:
            vm->cpu.ip = 0x13F8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x13FBu; break;
        case 0x13FBu:
            vm->cpu.ip = 0x13FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x1400u; break;
        case 0x1400u:
            vm->cpu.ip = 0x1400u;
            pr_vm_cbw(vm);
            pc = 0x1401u; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1403u; break;
        case 0x1403u:
            vm->cpu.ip = 0x1403u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1406u; break;
        case 0x1406u:
            vm->cpu.ip = 0x1406u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x140Au; break;
        case 0x140Au:
            vm->cpu.ip = 0x140Au;
            pr_vm_cbw(vm);
            pc = 0x140Bu; break;
        case 0x140Bu:
            vm->cpu.ip = 0x140Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x140Du; break;
        case 0x140Du:
            vm->cpu.ip = 0x140Du;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x140Fu; break;
        case 0x140Fu:
            vm->cpu.ip = 0x140Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1411u; break;
        case 0x1411u:
            vm->cpu.ip = 0x1411u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1413u; break;
        case 0x1413u:
            vm->cpu.ip = 0x1413u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA3u))));
            pc = 0x1417u; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x141Au; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            pr_vm_cbw(vm);
            pc = 0x141Bu; break;
        case 0x141Bu:
            vm->cpu.ip = 0x141Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x141Eu; break;
        case 0x141Eu:
            vm->cpu.ip = 0x141Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1420u; break;
        case 0x1420u:
            vm->cpu.ip = 0x1420u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1424u; break;
        case 0x1424u:
            vm->cpu.ip = 0x1424u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1427u; break;
        case 0x1427u:
            vm->cpu.ip = 0x1427u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x142Cu; break;
        case 0x142Cu:
            vm->cpu.ip = 0x142Cu;
            pr_vm_cbw(vm);
            pc = 0x142Du; break;
        case 0x142Du:
            vm->cpu.ip = 0x142Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x142Fu; break;
        case 0x142Fu:
            vm->cpu.ip = 0x142Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1432u; break;
        case 0x1432u:
            vm->cpu.ip = 0x1432u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            pr_vm_cbw(vm);
            pc = 0x1437u; break;
        case 0x1437u:
            vm->cpu.ip = 0x1437u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1439u; break;
        case 0x1439u:
            vm->cpu.ip = 0x1439u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x143Bu; break;
        case 0x143Bu:
            vm->cpu.ip = 0x143Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x143Du; break;
        case 0x143Du:
            vm->cpu.ip = 0x143Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x143Fu; break;
        case 0x143Fu:
            vm->cpu.ip = 0x143Fu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA5u))));
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1446u; break;
        case 0x1446u:
            vm->cpu.ip = 0x1446u;
            pr_vm_cbw(vm);
            pc = 0x1447u; break;
        case 0x1447u:
            vm->cpu.ip = 0x1447u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x144Au; break;
        case 0x144Au:
            vm->cpu.ip = 0x144Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x144Cu; break;
        case 0x144Cu:
            vm->cpu.ip = 0x144Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1450u; break;
        case 0x1450u:
            vm->cpu.ip = 0x1450u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1452u; break;
        case 0x1452u:
            vm->cpu.ip = 0x1452u;
            pc = pr_cc_be(&vm->cpu) ? 0x1480u : 0x1454u; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1457u; break;
        case 0x1457u:
            vm->cpu.ip = 0x1457u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x145Cu; break;
        case 0x145Cu:
            vm->cpu.ip = 0x145Cu;
            pr_vm_cbw(vm);
            pc = 0x145Du; break;
        case 0x145Du:
            vm->cpu.ip = 0x145Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x145Fu; break;
        case 0x145Fu:
            vm->cpu.ip = 0x145Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1462u; break;
        case 0x1462u:
            vm->cpu.ip = 0x1462u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1466u; break;
        case 0x1466u:
            vm->cpu.ip = 0x1466u;
            pr_vm_cbw(vm);
            pc = 0x1467u; break;
        case 0x1467u:
            vm->cpu.ip = 0x1467u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1469u; break;
        case 0x1469u:
            vm->cpu.ip = 0x1469u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x146Bu; break;
        case 0x146Bu:
            vm->cpu.ip = 0x146Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x146Du; break;
        case 0x146Du:
            vm->cpu.ip = 0x146Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x146Fu; break;
        case 0x146Fu:
            vm->cpu.ip = 0x146Fu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA5u))));
            pc = 0x1473u; break;
        case 0x1473u:
            vm->cpu.ip = 0x1473u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1476u; break;
        case 0x1476u:
            vm->cpu.ip = 0x1476u;
            pr_vm_cbw(vm);
            pc = 0x1477u; break;
        case 0x1477u:
            vm->cpu.ip = 0x1477u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x147Au; break;
        case 0x147Au:
            vm->cpu.ip = 0x147Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x147Cu; break;
        case 0x147Cu:
            vm->cpu.ip = 0x147Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1480u; break;
        case 0x1480u:
            vm->cpu.ip = 0x1480u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1483u; break;
        case 0x1483u:
            vm->cpu.ip = 0x1483u;
            pr_vm_cbw(vm);
            pc = 0x1484u; break;
        case 0x1484u:
            vm->cpu.ip = 0x1484u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1486u; break;
        case 0x1486u:
            vm->cpu.ip = 0x1486u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1489u; break;
        case 0x1489u:
            vm->cpu.ip = 0x1489u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x148Du; break;
        case 0x148Du:
            vm->cpu.ip = 0x148Du;
            pr_vm_cbw(vm);
            pc = 0x148Eu; break;
        case 0x148Eu:
            vm->cpu.ip = 0x148Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1490u; break;
        case 0x1490u:
            vm->cpu.ip = 0x1490u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1492u; break;
        case 0x1492u:
            vm->cpu.ip = 0x1492u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1494u; break;
        case 0x1494u:
            vm->cpu.ip = 0x1494u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1496u; break;
        case 0x1496u:
            vm->cpu.ip = 0x1496u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1498u; break;
        case 0x1498u:
            vm->cpu.ip = 0x1498u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x149Au; break;
        case 0x149Au:
            vm->cpu.ip = 0x149Au;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x149Eu; break;
        case 0x149Eu:
            vm->cpu.ip = 0x149Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x14A1u; break;
        case 0x14A1u:
            vm->cpu.ip = 0x14A1u;
            pr_vm_cbw(vm);
            pc = 0x14A2u; break;
        case 0x14A2u:
            vm->cpu.ip = 0x14A2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x14A5u; break;
        case 0x14A5u:
            vm->cpu.ip = 0x14A5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x14A7u; break;
        case 0x14A7u:
            vm->cpu.ip = 0x14A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x14ABu; break;
        case 0x14ABu:
            vm->cpu.ip = 0x14ABu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x14ADu; break;
        case 0x14ADu:
            vm->cpu.ip = 0x14ADu;
            pc = pr_cc_ae(&vm->cpu) ? 0x14DAu : 0x14AFu; break;
        case 0x14AFu:
            vm->cpu.ip = 0x14AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x14B2u; break;
        case 0x14B2u:
            vm->cpu.ip = 0x14B2u;
            pr_vm_cbw(vm);
            pc = 0x14B3u; break;
        case 0x14B3u:
            vm->cpu.ip = 0x14B3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x14B5u; break;
        case 0x14B5u:
            vm->cpu.ip = 0x14B5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x14BCu; break;
        case 0x14BCu:
            vm->cpu.ip = 0x14BCu;
            pr_vm_cbw(vm);
            pc = 0x14BDu; break;
        case 0x14BDu:
            vm->cpu.ip = 0x14BDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x14BFu; break;
        case 0x14BFu:
            vm->cpu.ip = 0x14BFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x14C1u; break;
        case 0x14C1u:
            vm->cpu.ip = 0x14C1u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x14C3u; break;
        case 0x14C3u:
            vm->cpu.ip = 0x14C3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x14C5u; break;
        case 0x14C5u:
            vm->cpu.ip = 0x14C5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x14C7u; break;
        case 0x14C7u:
            vm->cpu.ip = 0x14C7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x14C9u; break;
        case 0x14C9u:
            vm->cpu.ip = 0x14C9u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x14CDu; break;
        case 0x14CDu:
            vm->cpu.ip = 0x14CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x14D0u; break;
        case 0x14D0u:
            vm->cpu.ip = 0x14D0u;
            pr_vm_cbw(vm);
            pc = 0x14D1u; break;
        case 0x14D1u:
            vm->cpu.ip = 0x14D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x14D4u; break;
        case 0x14D4u:
            vm->cpu.ip = 0x14D4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x14D6u; break;
        case 0x14D6u:
            vm->cpu.ip = 0x14D6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x14DAu; break;
        case 0x14DAu:
            vm->cpu.ip = 0x14DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x14DDu; break;
        case 0x14DDu:
            vm->cpu.ip = 0x14DDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x12u); }
            pc = 0x14E2u; break;
        case 0x14E2u:
            vm->cpu.ip = 0x14E2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x154Eu : 0x14E4u; break;
        case 0x14E4u:
            vm->cpu.ip = 0x14E4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x14E7u; break;
        case 0x14E7u:
            vm->cpu.ip = 0x14E7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0098u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x14EDu; break;
        case 0x14EDu:
            vm->cpu.ip = 0x14EDu;
            pc = pr_cc_le(&vm->cpu) ? 0x154Eu : 0x14EFu; break;
        case 0x14EFu:
            vm->cpu.ip = 0x14EFu;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x14F2u; break;
        case 0x14F2u:
            vm->cpu.ip = 0x14F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14F3u; break;
        case 0x14F3u:
            vm->cpu.ip = 0x14F3u;
            st = pr_vm_call_far(vm, 0x14F8u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14F8u:
            vm->cpu.ip = 0x14F8u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x14F9u; break;
        case 0x14F9u:
            vm->cpu.ip = 0x14F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x14FCu; break;
        case 0x14FCu:
            vm->cpu.ip = 0x14FCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1500u; break;
        case 0x1500u:
            vm->cpu.ip = 0x1500u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1503u; break;
        case 0x1503u:
            vm->cpu.ip = 0x1503u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x1508u; break;
        case 0x1508u:
            vm->cpu.ip = 0x1508u;
            pr_vm_cbw(vm);
            pc = 0x1509u; break;
        case 0x1509u:
            vm->cpu.ip = 0x1509u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x150Bu; break;
        case 0x150Bu:
            vm->cpu.ip = 0x150Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x150Eu; break;
        case 0x150Eu:
            vm->cpu.ip = 0x150Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1512u; break;
        case 0x1512u:
            vm->cpu.ip = 0x1512u;
            pr_vm_cbw(vm);
            pc = 0x1513u; break;
        case 0x1513u:
            vm->cpu.ip = 0x1513u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1515u; break;
        case 0x1515u:
            vm->cpu.ip = 0x1515u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1517u; break;
        case 0x1517u:
            vm->cpu.ip = 0x1517u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1519u; break;
        case 0x1519u:
            vm->cpu.ip = 0x1519u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x151Bu; break;
        case 0x151Bu:
            vm->cpu.ip = 0x151Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA7u))));
            pc = 0x151Fu; break;
        case 0x151Fu:
            vm->cpu.ip = 0x151Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1522u; break;
        case 0x1522u:
            vm->cpu.ip = 0x1522u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u)));
            pc = 0x1526u; break;
        case 0x1526u:
            vm->cpu.ip = 0x1526u;
            pc = pr_cc_ae(&vm->cpu) ? 0x154Eu : 0x1528u; break;
        case 0x1528u:
            vm->cpu.ip = 0x1528u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x152Bu; break;
        case 0x152Bu:
            vm->cpu.ip = 0x152Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x1530u; break;
        case 0x1530u:
            vm->cpu.ip = 0x1530u;
            pr_vm_cbw(vm);
            pc = 0x1531u; break;
        case 0x1531u:
            vm->cpu.ip = 0x1531u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1533u; break;
        case 0x1533u:
            vm->cpu.ip = 0x1533u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1536u; break;
        case 0x1536u:
            vm->cpu.ip = 0x1536u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x153Au; break;
        case 0x153Au:
            vm->cpu.ip = 0x153Au;
            pr_vm_cbw(vm);
            pc = 0x153Bu; break;
        case 0x153Bu:
            vm->cpu.ip = 0x153Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x153Du; break;
        case 0x153Du:
            vm->cpu.ip = 0x153Du;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x153Fu; break;
        case 0x153Fu:
            vm->cpu.ip = 0x153Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1541u; break;
        case 0x1541u:
            vm->cpu.ip = 0x1541u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1543u; break;
        case 0x1543u:
            vm->cpu.ip = 0x1543u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA7u))));
            pc = 0x1547u; break;
        case 0x1547u:
            vm->cpu.ip = 0x1547u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x154Au; break;
        case 0x154Au:
            vm->cpu.ip = 0x154Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x154Eu; break;
        case 0x154Eu:
            vm->cpu.ip = 0x154Eu;
            pc = 0x1BCCu; break;
        case 0x1551u:
            vm->cpu.ip = 0x1551u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1553u; break;
        case 0x1553u:
            vm->cpu.ip = 0x1553u;
            pc = pr_cc_e(&vm->cpu) ? 0x1558u : 0x1555u; break;
        case 0x1555u:
            vm->cpu.ip = 0x1555u;
            pc = 0x168Bu; break;
        case 0x1558u:
            vm->cpu.ip = 0x1558u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x155Bu; break;
        case 0x155Bu:
            vm->cpu.ip = 0x155Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x155Fu; break;
        case 0x155Fu:
            vm->cpu.ip = 0x155Fu;
            pr_vm_cbw(vm);
            pc = 0x1560u; break;
        case 0x1560u:
            vm->cpu.ip = 0x1560u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1563u; break;
        case 0x1563u:
            vm->cpu.ip = 0x1563u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1565u; break;
        case 0x1565u:
            vm->cpu.ip = 0x1565u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1567u; break;
        case 0x1567u:
            vm->cpu.ip = 0x1567u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F33u)));
            pc = 0x156Bu; break;
        case 0x156Bu:
            vm->cpu.ip = 0x156Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x156Eu; break;
        case 0x156Eu:
            vm->cpu.ip = 0x156Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x1572u; break;
        case 0x1572u:
            vm->cpu.ip = 0x1572u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1581u : 0x1574u; break;
        case 0x1574u:
            vm->cpu.ip = 0x1574u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1577u; break;
        case 0x1577u:
            vm->cpu.ip = 0x1577u;
            pr_vm_cbw(vm);
            pc = 0x1578u; break;
        case 0x1578u:
            vm->cpu.ip = 0x1578u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x157Bu; break;
        case 0x157Bu:
            vm->cpu.ip = 0x157Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x157Du; break;
        case 0x157Du:
            vm->cpu.ip = 0x157Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1581u; break;
        case 0x1581u:
            vm->cpu.ip = 0x1581u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1584u; break;
        case 0x1584u:
            vm->cpu.ip = 0x1584u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1588u; break;
        case 0x1588u:
            vm->cpu.ip = 0x1588u;
            pr_vm_cbw(vm);
            pc = 0x1589u; break;
        case 0x1589u:
            vm->cpu.ip = 0x1589u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x158Cu; break;
        case 0x158Cu:
            vm->cpu.ip = 0x158Cu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x158Eu; break;
        case 0x158Eu:
            vm->cpu.ip = 0x158Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1590u; break;
        case 0x1590u:
            vm->cpu.ip = 0x1590u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F37u)));
            pc = 0x1594u; break;
        case 0x1594u:
            vm->cpu.ip = 0x1594u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1597u; break;
        case 0x1597u:
            vm->cpu.ip = 0x1597u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x159Bu; break;
        case 0x159Bu:
            vm->cpu.ip = 0x159Bu;
            pc = pr_cc_ae(&vm->cpu) ? 0x15AAu : 0x159Du; break;
        case 0x159Du:
            vm->cpu.ip = 0x159Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x15A0u; break;
        case 0x15A0u:
            vm->cpu.ip = 0x15A0u;
            pr_vm_cbw(vm);
            pc = 0x15A1u; break;
        case 0x15A1u:
            vm->cpu.ip = 0x15A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x15A4u; break;
        case 0x15A4u:
            vm->cpu.ip = 0x15A4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15A6u; break;
        case 0x15A6u:
            vm->cpu.ip = 0x15A6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x15AAu; break;
        case 0x15AAu:
            vm->cpu.ip = 0x15AAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x15ADu; break;
        case 0x15ADu:
            vm->cpu.ip = 0x15ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x15B1u; break;
        case 0x15B1u:
            vm->cpu.ip = 0x15B1u;
            pr_vm_cbw(vm);
            pc = 0x15B2u; break;
        case 0x15B2u:
            vm->cpu.ip = 0x15B2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x15B4u; break;
        case 0x15B4u:
            vm->cpu.ip = 0x15B4u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x15B6u; break;
        case 0x15B6u:
            vm->cpu.ip = 0x15B6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x15B8u; break;
        case 0x15B8u:
            vm->cpu.ip = 0x15B8u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA9u))));
            pc = 0x15BCu; break;
        case 0x15BCu:
            vm->cpu.ip = 0x15BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x15BFu; break;
        case 0x15BFu:
            vm->cpu.ip = 0x15BFu;
            pr_vm_cbw(vm);
            pc = 0x15C0u; break;
        case 0x15C0u:
            vm->cpu.ip = 0x15C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x15C3u; break;
        case 0x15C3u:
            vm->cpu.ip = 0x15C3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15C5u; break;
        case 0x15C5u:
            vm->cpu.ip = 0x15C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x15C9u; break;
        case 0x15C9u:
            vm->cpu.ip = 0x15C9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x15CBu; break;
        case 0x15CBu:
            vm->cpu.ip = 0x15CBu;
            pc = pr_cc_ae(&vm->cpu) ? 0x15ECu : 0x15CDu; break;
        case 0x15CDu:
            vm->cpu.ip = 0x15CDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x15D0u; break;
        case 0x15D0u:
            vm->cpu.ip = 0x15D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x15D4u; break;
        case 0x15D4u:
            vm->cpu.ip = 0x15D4u;
            pr_vm_cbw(vm);
            pc = 0x15D5u; break;
        case 0x15D5u:
            vm->cpu.ip = 0x15D5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x15D7u; break;
        case 0x15D7u:
            vm->cpu.ip = 0x15D7u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x15D9u; break;
        case 0x15D9u:
            vm->cpu.ip = 0x15D9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x15DBu; break;
        case 0x15DBu:
            vm->cpu.ip = 0x15DBu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DA9u))));
            pc = 0x15DFu; break;
        case 0x15DFu:
            vm->cpu.ip = 0x15DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x15E2u; break;
        case 0x15E2u:
            vm->cpu.ip = 0x15E2u;
            pr_vm_cbw(vm);
            pc = 0x15E3u; break;
        case 0x15E3u:
            vm->cpu.ip = 0x15E3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x15E6u; break;
        case 0x15E6u:
            vm->cpu.ip = 0x15E6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15E8u; break;
        case 0x15E8u:
            vm->cpu.ip = 0x15E8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x15ECu; break;
        case 0x15ECu:
            vm->cpu.ip = 0x15ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x15EFu; break;
        case 0x15EFu:
            vm->cpu.ip = 0x15EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x15F3u; break;
        case 0x15F3u:
            vm->cpu.ip = 0x15F3u;
            pr_vm_cbw(vm);
            pc = 0x15F4u; break;
        case 0x15F4u:
            vm->cpu.ip = 0x15F4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x15F6u; break;
        case 0x15F6u:
            vm->cpu.ip = 0x15F6u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x15F8u; break;
        case 0x15F8u:
            vm->cpu.ip = 0x15F8u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x15FAu; break;
        case 0x15FAu:
            vm->cpu.ip = 0x15FAu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAAu))));
            pc = 0x15FEu; break;
        case 0x15FEu:
            vm->cpu.ip = 0x15FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1601u; break;
        case 0x1601u:
            vm->cpu.ip = 0x1601u;
            pr_vm_cbw(vm);
            pc = 0x1602u; break;
        case 0x1602u:
            vm->cpu.ip = 0x1602u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1605u; break;
        case 0x1605u:
            vm->cpu.ip = 0x1605u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1607u; break;
        case 0x1607u:
            vm->cpu.ip = 0x1607u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x160Bu; break;
        case 0x160Bu:
            vm->cpu.ip = 0x160Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x160Du; break;
        case 0x160Du:
            vm->cpu.ip = 0x160Du;
            pc = pr_cc_be(&vm->cpu) ? 0x162Eu : 0x160Fu; break;
        case 0x160Fu:
            vm->cpu.ip = 0x160Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1612u; break;
        case 0x1612u:
            vm->cpu.ip = 0x1612u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1616u; break;
        case 0x1616u:
            vm->cpu.ip = 0x1616u;
            pr_vm_cbw(vm);
            pc = 0x1617u; break;
        case 0x1617u:
            vm->cpu.ip = 0x1617u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1619u; break;
        case 0x1619u:
            vm->cpu.ip = 0x1619u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x161Bu; break;
        case 0x161Bu:
            vm->cpu.ip = 0x161Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAAu))));
            pc = 0x1621u; break;
        case 0x1621u:
            vm->cpu.ip = 0x1621u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1624u; break;
        case 0x1624u:
            vm->cpu.ip = 0x1624u;
            pr_vm_cbw(vm);
            pc = 0x1625u; break;
        case 0x1625u:
            vm->cpu.ip = 0x1625u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1628u; break;
        case 0x1628u:
            vm->cpu.ip = 0x1628u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x162Au; break;
        case 0x162Au:
            vm->cpu.ip = 0x162Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x162Eu; break;
        case 0x162Eu:
            vm->cpu.ip = 0x162Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1631u; break;
        case 0x1631u:
            vm->cpu.ip = 0x1631u;
            pr_vm_cbw(vm);
            pc = 0x1632u; break;
        case 0x1632u:
            vm->cpu.ip = 0x1632u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1634u; break;
        case 0x1634u:
            vm->cpu.ip = 0x1634u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1637u; break;
        case 0x1637u:
            vm->cpu.ip = 0x1637u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x163Bu; break;
        case 0x163Bu:
            vm->cpu.ip = 0x163Bu;
            pr_vm_cbw(vm);
            pc = 0x163Cu; break;
        case 0x163Cu:
            vm->cpu.ip = 0x163Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x163Eu; break;
        case 0x163Eu:
            vm->cpu.ip = 0x163Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1640u; break;
        case 0x1640u:
            vm->cpu.ip = 0x1640u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1642u; break;
        case 0x1642u:
            vm->cpu.ip = 0x1642u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1644u; break;
        case 0x1644u:
            vm->cpu.ip = 0x1644u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1646u; break;
        case 0x1646u:
            vm->cpu.ip = 0x1646u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1648u; break;
        case 0x1648u:
            vm->cpu.ip = 0x1648u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x164Cu; break;
        case 0x164Cu:
            vm->cpu.ip = 0x164Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x164Fu; break;
        case 0x164Fu:
            vm->cpu.ip = 0x164Fu;
            pr_vm_cbw(vm);
            pc = 0x1650u; break;
        case 0x1650u:
            vm->cpu.ip = 0x1650u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1653u; break;
        case 0x1653u:
            vm->cpu.ip = 0x1653u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1655u; break;
        case 0x1655u:
            vm->cpu.ip = 0x1655u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1659u; break;
        case 0x1659u:
            vm->cpu.ip = 0x1659u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x165Bu; break;
        case 0x165Bu:
            vm->cpu.ip = 0x165Bu;
            pc = pr_cc_ae(&vm->cpu) ? 0x1688u : 0x165Du; break;
        case 0x165Du:
            vm->cpu.ip = 0x165Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1660u; break;
        case 0x1660u:
            vm->cpu.ip = 0x1660u;
            pr_vm_cbw(vm);
            pc = 0x1661u; break;
        case 0x1661u:
            vm->cpu.ip = 0x1661u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1663u; break;
        case 0x1663u:
            vm->cpu.ip = 0x1663u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1666u; break;
        case 0x1666u:
            vm->cpu.ip = 0x1666u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x166Au; break;
        case 0x166Au:
            vm->cpu.ip = 0x166Au;
            pr_vm_cbw(vm);
            pc = 0x166Bu; break;
        case 0x166Bu:
            vm->cpu.ip = 0x166Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x166Du; break;
        case 0x166Du:
            vm->cpu.ip = 0x166Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x166Fu; break;
        case 0x166Fu:
            vm->cpu.ip = 0x166Fu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1671u; break;
        case 0x1671u:
            vm->cpu.ip = 0x1671u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1673u; break;
        case 0x1673u:
            vm->cpu.ip = 0x1673u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1675u; break;
        case 0x1675u:
            vm->cpu.ip = 0x1675u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1677u; break;
        case 0x1677u:
            vm->cpu.ip = 0x1677u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x167Bu; break;
        case 0x167Bu:
            vm->cpu.ip = 0x167Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x167Eu; break;
        case 0x167Eu:
            vm->cpu.ip = 0x167Eu;
            pr_vm_cbw(vm);
            pc = 0x167Fu; break;
        case 0x167Fu:
            vm->cpu.ip = 0x167Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1682u; break;
        case 0x1682u:
            vm->cpu.ip = 0x1682u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1684u; break;
        case 0x1684u:
            vm->cpu.ip = 0x1684u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1688u; break;
        case 0x1688u:
            vm->cpu.ip = 0x1688u;
            pc = 0x1BCCu; break;
        case 0x168Bu:
            vm->cpu.ip = 0x168Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x168Du; break;
        case 0x168Du:
            vm->cpu.ip = 0x168Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1692u : 0x168Fu; break;
        case 0x168Fu:
            vm->cpu.ip = 0x168Fu;
            pc = 0x1849u; break;
        case 0x1692u:
            vm->cpu.ip = 0x1692u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1699u; break;
        case 0x1699u:
            vm->cpu.ip = 0x1699u;
            pr_vm_cbw(vm);
            pc = 0x169Au; break;
        case 0x169Au:
            vm->cpu.ip = 0x169Au;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x169Du; break;
        case 0x169Du:
            vm->cpu.ip = 0x169Du;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x169Fu; break;
        case 0x169Fu:
            vm->cpu.ip = 0x169Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x16A1u; break;
        case 0x16A1u:
            vm->cpu.ip = 0x16A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F31u)));
            pc = 0x16A5u; break;
        case 0x16A5u:
            vm->cpu.ip = 0x16A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x16A8u; break;
        case 0x16A8u:
            vm->cpu.ip = 0x16A8u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x16ACu; break;
        case 0x16ACu:
            vm->cpu.ip = 0x16ACu;
            pc = pr_cc_b(&vm->cpu) ? 0x16BBu : 0x16AEu; break;
        case 0x16AEu:
            vm->cpu.ip = 0x16AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x16B1u; break;
        case 0x16B1u:
            vm->cpu.ip = 0x16B1u;
            pr_vm_cbw(vm);
            pc = 0x16B2u; break;
        case 0x16B2u:
            vm->cpu.ip = 0x16B2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x16B5u; break;
        case 0x16B5u:
            vm->cpu.ip = 0x16B5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x16B7u; break;
        case 0x16B7u:
            vm->cpu.ip = 0x16B7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x16BBu; break;
        case 0x16BBu:
            vm->cpu.ip = 0x16BBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x16BEu; break;
        case 0x16BEu:
            vm->cpu.ip = 0x16BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x16C2u; break;
        case 0x16C2u:
            vm->cpu.ip = 0x16C2u;
            pr_vm_cbw(vm);
            pc = 0x16C3u; break;
        case 0x16C3u:
            vm->cpu.ip = 0x16C3u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x16C6u; break;
        case 0x16C6u:
            vm->cpu.ip = 0x16C6u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x16C8u; break;
        case 0x16C8u:
            vm->cpu.ip = 0x16C8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x16CAu; break;
        case 0x16CAu:
            vm->cpu.ip = 0x16CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F33u)));
            pc = 0x16CEu; break;
        case 0x16CEu:
            vm->cpu.ip = 0x16CEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x16D1u; break;
        case 0x16D1u:
            vm->cpu.ip = 0x16D1u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x16D5u; break;
        case 0x16D5u:
            vm->cpu.ip = 0x16D5u;
            pc = pr_cc_ae(&vm->cpu) ? 0x16E4u : 0x16D7u; break;
        case 0x16D7u:
            vm->cpu.ip = 0x16D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x16DAu; break;
        case 0x16DAu:
            vm->cpu.ip = 0x16DAu;
            pr_vm_cbw(vm);
            pc = 0x16DBu; break;
        case 0x16DBu:
            vm->cpu.ip = 0x16DBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x16DEu; break;
        case 0x16DEu:
            vm->cpu.ip = 0x16DEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x16E0u; break;
        case 0x16E0u:
            vm->cpu.ip = 0x16E0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x16E4u; break;
        case 0x16E4u:
            vm->cpu.ip = 0x16E4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x16E7u; break;
        case 0x16E7u:
            vm->cpu.ip = 0x16E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x16EBu; break;
        case 0x16EBu:
            vm->cpu.ip = 0x16EBu;
            pr_vm_cbw(vm);
            pc = 0x16ECu; break;
        case 0x16ECu:
            vm->cpu.ip = 0x16ECu;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x16EFu; break;
        case 0x16EFu:
            vm->cpu.ip = 0x16EFu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x16F1u; break;
        case 0x16F1u:
            vm->cpu.ip = 0x16F1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x16F3u; break;
        case 0x16F3u:
            vm->cpu.ip = 0x16F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F35u)));
            pc = 0x16F7u; break;
        case 0x16F7u:
            vm->cpu.ip = 0x16F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x16FAu; break;
        case 0x16FAu:
            vm->cpu.ip = 0x16FAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x16FEu; break;
        case 0x16FEu:
            vm->cpu.ip = 0x16FEu;
            pc = pr_cc_ae(&vm->cpu) ? 0x170Du : 0x1700u; break;
        case 0x1700u:
            vm->cpu.ip = 0x1700u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1703u; break;
        case 0x1703u:
            vm->cpu.ip = 0x1703u;
            pr_vm_cbw(vm);
            pc = 0x1704u; break;
        case 0x1704u:
            vm->cpu.ip = 0x1704u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1707u; break;
        case 0x1707u:
            vm->cpu.ip = 0x1707u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1709u; break;
        case 0x1709u:
            vm->cpu.ip = 0x1709u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x170Du; break;
        case 0x170Du:
            vm->cpu.ip = 0x170Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1710u; break;
        case 0x1710u:
            vm->cpu.ip = 0x1710u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1714u; break;
        case 0x1714u:
            vm->cpu.ip = 0x1714u;
            pr_vm_cbw(vm);
            pc = 0x1715u; break;
        case 0x1715u:
            vm->cpu.ip = 0x1715u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1718u; break;
        case 0x1718u:
            vm->cpu.ip = 0x1718u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x171Au; break;
        case 0x171Au:
            vm->cpu.ip = 0x171Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x171Cu; break;
        case 0x171Cu:
            vm->cpu.ip = 0x171Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F37u)));
            pc = 0x1720u; break;
        case 0x1720u:
            vm->cpu.ip = 0x1720u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1723u; break;
        case 0x1723u:
            vm->cpu.ip = 0x1723u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x1727u; break;
        case 0x1727u:
            vm->cpu.ip = 0x1727u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1736u : 0x1729u; break;
        case 0x1729u:
            vm->cpu.ip = 0x1729u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x172Cu; break;
        case 0x172Cu:
            vm->cpu.ip = 0x172Cu;
            pr_vm_cbw(vm);
            pc = 0x172Du; break;
        case 0x172Du:
            vm->cpu.ip = 0x172Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1730u; break;
        case 0x1730u:
            vm->cpu.ip = 0x1730u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1732u; break;
        case 0x1732u:
            vm->cpu.ip = 0x1732u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1736u; break;
        case 0x1736u:
            vm->cpu.ip = 0x1736u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1739u; break;
        case 0x1739u:
            vm->cpu.ip = 0x1739u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x173Du; break;
        case 0x173Du:
            vm->cpu.ip = 0x173Du;
            pr_vm_cbw(vm);
            pc = 0x173Eu; break;
        case 0x173Eu:
            vm->cpu.ip = 0x173Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1740u; break;
        case 0x1740u:
            vm->cpu.ip = 0x1740u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1742u; break;
        case 0x1742u:
            vm->cpu.ip = 0x1742u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1744u; break;
        case 0x1744u:
            vm->cpu.ip = 0x1744u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DABu))));
            pc = 0x1748u; break;
        case 0x1748u:
            vm->cpu.ip = 0x1748u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x174Bu; break;
        case 0x174Bu:
            vm->cpu.ip = 0x174Bu;
            pr_vm_cbw(vm);
            pc = 0x174Cu; break;
        case 0x174Cu:
            vm->cpu.ip = 0x174Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x174Fu; break;
        case 0x174Fu:
            vm->cpu.ip = 0x174Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1751u; break;
        case 0x1751u:
            vm->cpu.ip = 0x1751u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1755u; break;
        case 0x1755u:
            vm->cpu.ip = 0x1755u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1757u; break;
        case 0x1757u:
            vm->cpu.ip = 0x1757u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1778u : 0x1759u; break;
        case 0x1759u:
            vm->cpu.ip = 0x1759u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x175Cu; break;
        case 0x175Cu:
            vm->cpu.ip = 0x175Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1760u; break;
        case 0x1760u:
            vm->cpu.ip = 0x1760u;
            pr_vm_cbw(vm);
            pc = 0x1761u; break;
        case 0x1761u:
            vm->cpu.ip = 0x1761u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1763u; break;
        case 0x1763u:
            vm->cpu.ip = 0x1763u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1765u; break;
        case 0x1765u:
            vm->cpu.ip = 0x1765u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1767u; break;
        case 0x1767u:
            vm->cpu.ip = 0x1767u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DABu))));
            pc = 0x176Bu; break;
        case 0x176Bu:
            vm->cpu.ip = 0x176Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x176Eu; break;
        case 0x176Eu:
            vm->cpu.ip = 0x176Eu;
            pr_vm_cbw(vm);
            pc = 0x176Fu; break;
        case 0x176Fu:
            vm->cpu.ip = 0x176Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1772u; break;
        case 0x1772u:
            vm->cpu.ip = 0x1772u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1774u; break;
        case 0x1774u:
            vm->cpu.ip = 0x1774u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1778u; break;
        case 0x1778u:
            vm->cpu.ip = 0x1778u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x177Bu; break;
        case 0x177Bu:
            vm->cpu.ip = 0x177Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x177Fu; break;
        case 0x177Fu:
            vm->cpu.ip = 0x177Fu;
            pr_vm_cbw(vm);
            pc = 0x1780u; break;
        case 0x1780u:
            vm->cpu.ip = 0x1780u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1782u; break;
        case 0x1782u:
            vm->cpu.ip = 0x1782u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1784u; break;
        case 0x1784u:
            vm->cpu.ip = 0x1784u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1786u; break;
        case 0x1786u:
            vm->cpu.ip = 0x1786u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DACu))));
            pc = 0x178Au; break;
        case 0x178Au:
            vm->cpu.ip = 0x178Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x178Du; break;
        case 0x178Du:
            vm->cpu.ip = 0x178Du;
            pr_vm_cbw(vm);
            pc = 0x178Eu; break;
        case 0x178Eu:
            vm->cpu.ip = 0x178Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1791u; break;
        case 0x1791u:
            vm->cpu.ip = 0x1791u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1793u; break;
        case 0x1793u:
            vm->cpu.ip = 0x1793u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1797u; break;
        case 0x1797u:
            vm->cpu.ip = 0x1797u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1799u; break;
        case 0x1799u:
            vm->cpu.ip = 0x1799u;
            pc = pr_cc_be(&vm->cpu) ? 0x17BAu : 0x179Bu; break;
        case 0x179Bu:
            vm->cpu.ip = 0x179Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x179Eu; break;
        case 0x179Eu:
            vm->cpu.ip = 0x179Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x17A2u; break;
        case 0x17A2u:
            vm->cpu.ip = 0x17A2u;
            pr_vm_cbw(vm);
            pc = 0x17A3u; break;
        case 0x17A3u:
            vm->cpu.ip = 0x17A3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x17A5u; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x17A7u; break;
        case 0x17A7u:
            vm->cpu.ip = 0x17A7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x17A9u; break;
        case 0x17A9u:
            vm->cpu.ip = 0x17A9u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DACu))));
            pc = 0x17ADu; break;
        case 0x17ADu:
            vm->cpu.ip = 0x17ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x17B0u; break;
        case 0x17B0u:
            vm->cpu.ip = 0x17B0u;
            pr_vm_cbw(vm);
            pc = 0x17B1u; break;
        case 0x17B1u:
            vm->cpu.ip = 0x17B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x17B4u; break;
        case 0x17B4u:
            vm->cpu.ip = 0x17B4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x17B6u; break;
        case 0x17B6u:
            vm->cpu.ip = 0x17B6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x17BAu; break;
        case 0x17BAu:
            vm->cpu.ip = 0x17BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x17BDu; break;
        case 0x17BDu:
            vm->cpu.ip = 0x17BDu;
            pr_vm_cbw(vm);
            pc = 0x17BEu; break;
        case 0x17BEu:
            vm->cpu.ip = 0x17BEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x17C7u; break;
        case 0x17C7u:
            vm->cpu.ip = 0x17C7u;
            pr_vm_cbw(vm);
            pc = 0x17C8u; break;
        case 0x17C8u:
            vm->cpu.ip = 0x17C8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x17CAu; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x17CCu; break;
        case 0x17CCu:
            vm->cpu.ip = 0x17CCu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x17CEu; break;
        case 0x17CEu:
            vm->cpu.ip = 0x17CEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x17D0u; break;
        case 0x17D0u:
            vm->cpu.ip = 0x17D0u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x17D2u; break;
        case 0x17D2u:
            vm->cpu.ip = 0x17D2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x17D4u; break;
        case 0x17D4u:
            vm->cpu.ip = 0x17D4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x17D8u; break;
        case 0x17D8u:
            vm->cpu.ip = 0x17D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x17DBu; break;
        case 0x17DBu:
            vm->cpu.ip = 0x17DBu;
            pr_vm_cbw(vm);
            pc = 0x17DCu; break;
        case 0x17DCu:
            vm->cpu.ip = 0x17DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x17DFu; break;
        case 0x17DFu:
            vm->cpu.ip = 0x17DFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x17E1u; break;
        case 0x17E1u:
            vm->cpu.ip = 0x17E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x17E5u; break;
        case 0x17E5u:
            vm->cpu.ip = 0x17E5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x17E7u; break;
        case 0x17E7u:
            vm->cpu.ip = 0x17E7u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1814u : 0x17E9u; break;
        case 0x17E9u:
            vm->cpu.ip = 0x17E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x17ECu; break;
        case 0x17ECu:
            vm->cpu.ip = 0x17ECu;
            pr_vm_cbw(vm);
            pc = 0x17EDu; break;
        case 0x17EDu:
            vm->cpu.ip = 0x17EDu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x17EFu; break;
        case 0x17EFu:
            vm->cpu.ip = 0x17EFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x17F2u; break;
        case 0x17F2u:
            vm->cpu.ip = 0x17F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x17F6u; break;
        case 0x17F6u:
            vm->cpu.ip = 0x17F6u;
            pr_vm_cbw(vm);
            pc = 0x17F7u; break;
        case 0x17F7u:
            vm->cpu.ip = 0x17F7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x17F9u; break;
        case 0x17F9u:
            vm->cpu.ip = 0x17F9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x17FBu; break;
        case 0x17FBu:
            vm->cpu.ip = 0x17FBu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x17FDu; break;
        case 0x17FDu:
            vm->cpu.ip = 0x17FDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x17FFu; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1801u; break;
        case 0x1801u:
            vm->cpu.ip = 0x1801u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1803u; break;
        case 0x1803u:
            vm->cpu.ip = 0x1803u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x1807u; break;
        case 0x1807u:
            vm->cpu.ip = 0x1807u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x180Au; break;
        case 0x180Au:
            vm->cpu.ip = 0x180Au;
            pr_vm_cbw(vm);
            pc = 0x180Bu; break;
        case 0x180Bu:
            vm->cpu.ip = 0x180Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x180Eu; break;
        case 0x180Eu:
            vm->cpu.ip = 0x180Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1810u; break;
        case 0x1810u:
            vm->cpu.ip = 0x1810u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1814u; break;
        case 0x1814u:
            vm->cpu.ip = 0x1814u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1817u; break;
        case 0x1817u:
            vm->cpu.ip = 0x1817u;
            pr_vm_cbw(vm);
            pc = 0x1818u; break;
        case 0x1818u:
            vm->cpu.ip = 0x1818u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x181Bu; break;
        case 0x181Bu:
            vm->cpu.ip = 0x181Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x181Du; break;
        case 0x181Du:
            vm->cpu.ip = 0x181Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x1822u; break;
        case 0x1822u:
            vm->cpu.ip = 0x1822u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1846u : 0x1824u; break;
        case 0x1824u:
            vm->cpu.ip = 0x1824u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1827u; break;
        case 0x1827u:
            vm->cpu.ip = 0x1827u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x182Bu; break;
        case 0x182Bu:
            vm->cpu.ip = 0x182Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x182Cu; break;
        case 0x182Cu:
            vm->cpu.ip = 0x182Cu;
            vm->cpu.di = (uint16_t)(0x0525u);
            pc = 0x182Fu; break;
        case 0x182Fu:
            vm->cpu.ip = 0x182Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1830u; break;
        case 0x1830u:
            vm->cpu.ip = 0x1830u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1831u; break;
        case 0x1831u:
            vm->cpu.ip = 0x1831u;
            st = pr_vm_call_far(vm, 0x1836u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1836u:
            vm->cpu.ip = 0x1836u;
            pc = pr_cc_e(&vm->cpu) ? 0x1846u : 0x1838u; break;
        case 0x1838u:
            vm->cpu.ip = 0x1838u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x183Bu; break;
        case 0x183Bu:
            vm->cpu.ip = 0x183Bu;
            pr_vm_cbw(vm);
            pc = 0x183Cu; break;
        case 0x183Cu:
            vm->cpu.ip = 0x183Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x183Fu; break;
        case 0x183Fu:
            vm->cpu.ip = 0x183Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1841u; break;
        case 0x1841u:
            vm->cpu.ip = 0x1841u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(0x0Du));
            pc = 0x1846u; break;
        case 0x1846u:
            vm->cpu.ip = 0x1846u;
            pc = 0x1BCCu; break;
        case 0x1849u:
            vm->cpu.ip = 0x1849u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x184Bu; break;
        case 0x184Bu:
            vm->cpu.ip = 0x184Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x1850u : 0x184Du; break;
        case 0x184Du:
            vm->cpu.ip = 0x184Du;
            pc = 0x1984u; break;
        case 0x1850u:
            vm->cpu.ip = 0x1850u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1853u; break;
        case 0x1853u:
            vm->cpu.ip = 0x1853u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1857u; break;
        case 0x1857u:
            vm->cpu.ip = 0x1857u;
            pr_vm_cbw(vm);
            pc = 0x1858u; break;
        case 0x1858u:
            vm->cpu.ip = 0x1858u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x185Bu; break;
        case 0x185Bu:
            vm->cpu.ip = 0x185Bu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x185Du; break;
        case 0x185Du:
            vm->cpu.ip = 0x185Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x185Fu; break;
        case 0x185Fu:
            vm->cpu.ip = 0x185Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F35u)));
            pc = 0x1863u; break;
        case 0x1863u:
            vm->cpu.ip = 0x1863u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1866u; break;
        case 0x1866u:
            vm->cpu.ip = 0x1866u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x186Au; break;
        case 0x186Au:
            vm->cpu.ip = 0x186Au;
            pc = pr_cc_ae(&vm->cpu) ? 0x187Au : 0x186Cu; break;
        case 0x186Cu:
            vm->cpu.ip = 0x186Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x186Fu; break;
        case 0x186Fu:
            vm->cpu.ip = 0x186Fu;
            pr_vm_cbw(vm);
            pc = 0x1870u; break;
        case 0x1870u:
            vm->cpu.ip = 0x1870u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1873u; break;
        case 0x1873u:
            vm->cpu.ip = 0x1873u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1875u; break;
        case 0x1875u:
            vm->cpu.ip = 0x1875u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x187Au; break;
        case 0x187Au:
            vm->cpu.ip = 0x187Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x187Du; break;
        case 0x187Du:
            vm->cpu.ip = 0x187Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1881u; break;
        case 0x1881u:
            vm->cpu.ip = 0x1881u;
            pr_vm_cbw(vm);
            pc = 0x1882u; break;
        case 0x1882u:
            vm->cpu.ip = 0x1882u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1885u; break;
        case 0x1885u:
            vm->cpu.ip = 0x1885u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1887u; break;
        case 0x1887u:
            vm->cpu.ip = 0x1887u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1889u; break;
        case 0x1889u:
            vm->cpu.ip = 0x1889u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F37u)));
            pc = 0x188Du; break;
        case 0x188Du:
            vm->cpu.ip = 0x188Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1890u; break;
        case 0x1890u:
            vm->cpu.ip = 0x1890u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x1894u; break;
        case 0x1894u:
            vm->cpu.ip = 0x1894u;
            pc = pr_cc_ae(&vm->cpu) ? 0x18A3u : 0x1896u; break;
        case 0x1896u:
            vm->cpu.ip = 0x1896u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1899u; break;
        case 0x1899u:
            vm->cpu.ip = 0x1899u;
            pr_vm_cbw(vm);
            pc = 0x189Au; break;
        case 0x189Au:
            vm->cpu.ip = 0x189Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x189Du; break;
        case 0x189Du:
            vm->cpu.ip = 0x189Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x189Fu; break;
        case 0x189Fu:
            vm->cpu.ip = 0x189Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x18A3u; break;
        case 0x18A3u:
            vm->cpu.ip = 0x18A3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x18A6u; break;
        case 0x18A6u:
            vm->cpu.ip = 0x18A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x18AAu; break;
        case 0x18AAu:
            vm->cpu.ip = 0x18AAu;
            pr_vm_cbw(vm);
            pc = 0x18ABu; break;
        case 0x18ABu:
            vm->cpu.ip = 0x18ABu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x18ADu; break;
        case 0x18ADu:
            vm->cpu.ip = 0x18ADu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x18AFu; break;
        case 0x18AFu:
            vm->cpu.ip = 0x18AFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x18B1u; break;
        case 0x18B1u:
            vm->cpu.ip = 0x18B1u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DADu))));
            pc = 0x18B5u; break;
        case 0x18B5u:
            vm->cpu.ip = 0x18B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x18B8u; break;
        case 0x18B8u:
            vm->cpu.ip = 0x18B8u;
            pr_vm_cbw(vm);
            pc = 0x18B9u; break;
        case 0x18B9u:
            vm->cpu.ip = 0x18B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x18BCu; break;
        case 0x18BCu:
            vm->cpu.ip = 0x18BCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x18BEu; break;
        case 0x18BEu:
            vm->cpu.ip = 0x18BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x18C2u; break;
        case 0x18C2u:
            vm->cpu.ip = 0x18C2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x18C4u; break;
        case 0x18C4u:
            vm->cpu.ip = 0x18C4u;
            pc = pr_cc_ae(&vm->cpu) ? 0x18E5u : 0x18C6u; break;
        case 0x18C6u:
            vm->cpu.ip = 0x18C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x18C9u; break;
        case 0x18C9u:
            vm->cpu.ip = 0x18C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x18CDu; break;
        case 0x18CDu:
            vm->cpu.ip = 0x18CDu;
            pr_vm_cbw(vm);
            pc = 0x18CEu; break;
        case 0x18CEu:
            vm->cpu.ip = 0x18CEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x18D0u; break;
        case 0x18D0u:
            vm->cpu.ip = 0x18D0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x18D2u; break;
        case 0x18D2u:
            vm->cpu.ip = 0x18D2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x18D4u; break;
        case 0x18D4u:
            vm->cpu.ip = 0x18D4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DADu))));
            pc = 0x18D8u; break;
        case 0x18D8u:
            vm->cpu.ip = 0x18D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x18DBu; break;
        case 0x18DBu:
            vm->cpu.ip = 0x18DBu;
            pr_vm_cbw(vm);
            pc = 0x18DCu; break;
        case 0x18DCu:
            vm->cpu.ip = 0x18DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x18DFu; break;
        case 0x18DFu:
            vm->cpu.ip = 0x18DFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x18E1u; break;
        case 0x18E1u:
            vm->cpu.ip = 0x18E1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x18E5u; break;
        case 0x18E5u:
            vm->cpu.ip = 0x18E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x18E8u; break;
        case 0x18E8u:
            vm->cpu.ip = 0x18E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x18ECu; break;
        case 0x18ECu:
            vm->cpu.ip = 0x18ECu;
            pr_vm_cbw(vm);
            pc = 0x18EDu; break;
        case 0x18EDu:
            vm->cpu.ip = 0x18EDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x18EFu; break;
        case 0x18EFu:
            vm->cpu.ip = 0x18EFu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x18F1u; break;
        case 0x18F1u:
            vm->cpu.ip = 0x18F1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x18F3u; break;
        case 0x18F3u:
            vm->cpu.ip = 0x18F3u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAEu))));
            pc = 0x18F7u; break;
        case 0x18F7u:
            vm->cpu.ip = 0x18F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x18FAu; break;
        case 0x18FAu:
            vm->cpu.ip = 0x18FAu;
            pr_vm_cbw(vm);
            pc = 0x18FBu; break;
        case 0x18FBu:
            vm->cpu.ip = 0x18FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x18FEu; break;
        case 0x18FEu:
            vm->cpu.ip = 0x18FEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1900u; break;
        case 0x1900u:
            vm->cpu.ip = 0x1900u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1904u; break;
        case 0x1904u:
            vm->cpu.ip = 0x1904u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1906u; break;
        case 0x1906u:
            vm->cpu.ip = 0x1906u;
            pc = pr_cc_be(&vm->cpu) ? 0x1927u : 0x1908u; break;
        case 0x1908u:
            vm->cpu.ip = 0x1908u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x190Bu; break;
        case 0x190Bu:
            vm->cpu.ip = 0x190Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x190Fu; break;
        case 0x190Fu:
            vm->cpu.ip = 0x190Fu;
            pr_vm_cbw(vm);
            pc = 0x1910u; break;
        case 0x1910u:
            vm->cpu.ip = 0x1910u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1912u; break;
        case 0x1912u:
            vm->cpu.ip = 0x1912u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1914u; break;
        case 0x1914u:
            vm->cpu.ip = 0x1914u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1916u; break;
        case 0x1916u:
            vm->cpu.ip = 0x1916u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAEu))));
            pc = 0x191Au; break;
        case 0x191Au:
            vm->cpu.ip = 0x191Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x191Du; break;
        case 0x191Du:
            vm->cpu.ip = 0x191Du;
            pr_vm_cbw(vm);
            pc = 0x191Eu; break;
        case 0x191Eu:
            vm->cpu.ip = 0x191Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1921u; break;
        case 0x1921u:
            vm->cpu.ip = 0x1921u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1923u; break;
        case 0x1923u:
            vm->cpu.ip = 0x1923u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1927u; break;
        case 0x1927u:
            vm->cpu.ip = 0x1927u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x192Au; break;
        case 0x192Au:
            vm->cpu.ip = 0x192Au;
            pr_vm_cbw(vm);
            pc = 0x192Bu; break;
        case 0x192Bu:
            vm->cpu.ip = 0x192Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x192Du; break;
        case 0x192Du:
            vm->cpu.ip = 0x192Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1930u; break;
        case 0x1930u:
            vm->cpu.ip = 0x1930u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x1934u; break;
        case 0x1934u:
            vm->cpu.ip = 0x1934u;
            pr_vm_cbw(vm);
            pc = 0x1935u; break;
        case 0x1935u:
            vm->cpu.ip = 0x1935u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1937u; break;
        case 0x1937u:
            vm->cpu.ip = 0x1937u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1939u; break;
        case 0x1939u:
            vm->cpu.ip = 0x1939u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x193Bu; break;
        case 0x193Bu:
            vm->cpu.ip = 0x193Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x193Du; break;
        case 0x193Du:
            vm->cpu.ip = 0x193Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x193Fu; break;
        case 0x193Fu:
            vm->cpu.ip = 0x193Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1941u; break;
        case 0x1941u:
            vm->cpu.ip = 0x1941u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x1945u; break;
        case 0x1945u:
            vm->cpu.ip = 0x1945u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1948u; break;
        case 0x1948u:
            vm->cpu.ip = 0x1948u;
            pr_vm_cbw(vm);
            pc = 0x1949u; break;
        case 0x1949u:
            vm->cpu.ip = 0x1949u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x194Cu; break;
        case 0x194Cu:
            vm->cpu.ip = 0x194Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x194Eu; break;
        case 0x194Eu:
            vm->cpu.ip = 0x194Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1952u; break;
        case 0x1952u:
            vm->cpu.ip = 0x1952u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1954u; break;
        case 0x1954u:
            vm->cpu.ip = 0x1954u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1981u : 0x1956u; break;
        case 0x1956u:
            vm->cpu.ip = 0x1956u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1959u; break;
        case 0x1959u:
            vm->cpu.ip = 0x1959u;
            pr_vm_cbw(vm);
            pc = 0x195Au; break;
        case 0x195Au:
            vm->cpu.ip = 0x195Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x195Cu; break;
        case 0x195Cu:
            vm->cpu.ip = 0x195Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x195Fu; break;
        case 0x195Fu:
            vm->cpu.ip = 0x195Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x1963u; break;
        case 0x1963u:
            vm->cpu.ip = 0x1963u;
            pr_vm_cbw(vm);
            pc = 0x1964u; break;
        case 0x1964u:
            vm->cpu.ip = 0x1964u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1966u; break;
        case 0x1966u:
            vm->cpu.ip = 0x1966u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1968u; break;
        case 0x1968u:
            vm->cpu.ip = 0x1968u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x196Au; break;
        case 0x196Au:
            vm->cpu.ip = 0x196Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x196Cu; break;
        case 0x196Cu:
            vm->cpu.ip = 0x196Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x196Eu; break;
        case 0x196Eu:
            vm->cpu.ip = 0x196Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1970u; break;
        case 0x1970u:
            vm->cpu.ip = 0x1970u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x1974u; break;
        case 0x1974u:
            vm->cpu.ip = 0x1974u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1977u; break;
        case 0x1977u:
            vm->cpu.ip = 0x1977u;
            pr_vm_cbw(vm);
            pc = 0x1978u; break;
        case 0x1978u:
            vm->cpu.ip = 0x1978u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x197Bu; break;
        case 0x197Bu:
            vm->cpu.ip = 0x197Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x197Du; break;
        case 0x197Du:
            vm->cpu.ip = 0x197Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1981u; break;
        case 0x1981u:
            vm->cpu.ip = 0x1981u;
            pc = 0x1BCCu; break;
        case 0x1984u:
            vm->cpu.ip = 0x1984u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1986u; break;
        case 0x1986u:
            vm->cpu.ip = 0x1986u;
            pc = pr_cc_e(&vm->cpu) ? 0x198Bu : 0x1988u; break;
        case 0x1988u:
            vm->cpu.ip = 0x1988u;
            pc = 0x1AE7u; break;
        case 0x198Bu:
            vm->cpu.ip = 0x198Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x198Eu; break;
        case 0x198Eu:
            vm->cpu.ip = 0x198Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1992u; break;
        case 0x1992u:
            vm->cpu.ip = 0x1992u;
            pr_vm_cbw(vm);
            pc = 0x1993u; break;
        case 0x1993u:
            vm->cpu.ip = 0x1993u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1996u; break;
        case 0x1996u:
            vm->cpu.ip = 0x1996u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1998u; break;
        case 0x1998u:
            vm->cpu.ip = 0x1998u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x199Au; break;
        case 0x199Au:
            vm->cpu.ip = 0x199Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F33u)));
            pc = 0x199Eu; break;
        case 0x199Eu:
            vm->cpu.ip = 0x199Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x19A1u; break;
        case 0x19A1u:
            vm->cpu.ip = 0x19A1u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x19A5u; break;
        case 0x19A5u:
            vm->cpu.ip = 0x19A5u;
            pc = pr_cc_ae(&vm->cpu) ? 0x19B4u : 0x19A7u; break;
        case 0x19A7u:
            vm->cpu.ip = 0x19A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x19AAu; break;
        case 0x19AAu:
            vm->cpu.ip = 0x19AAu;
            pr_vm_cbw(vm);
            pc = 0x19ABu; break;
        case 0x19ABu:
            vm->cpu.ip = 0x19ABu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x19AEu; break;
        case 0x19AEu:
            vm->cpu.ip = 0x19AEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x19B0u; break;
        case 0x19B0u:
            vm->cpu.ip = 0x19B0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x19B4u; break;
        case 0x19B4u:
            vm->cpu.ip = 0x19B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x19B7u; break;
        case 0x19B7u:
            vm->cpu.ip = 0x19B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x19BBu; break;
        case 0x19BBu:
            vm->cpu.ip = 0x19BBu;
            pr_vm_cbw(vm);
            pc = 0x19BCu; break;
        case 0x19BCu:
            vm->cpu.ip = 0x19BCu;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x19BFu; break;
        case 0x19BFu:
            vm->cpu.ip = 0x19BFu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x19C1u; break;
        case 0x19C1u:
            vm->cpu.ip = 0x19C1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x19C3u; break;
        case 0x19C3u:
            vm->cpu.ip = 0x19C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F35u)));
            pc = 0x19C7u; break;
        case 0x19C7u:
            vm->cpu.ip = 0x19C7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x19CAu; break;
        case 0x19CAu:
            vm->cpu.ip = 0x19CAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x19CEu; break;
        case 0x19CEu:
            vm->cpu.ip = 0x19CEu;
            pc = pr_cc_ae(&vm->cpu) ? 0x19DDu : 0x19D0u; break;
        case 0x19D0u:
            vm->cpu.ip = 0x19D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x19D3u; break;
        case 0x19D3u:
            vm->cpu.ip = 0x19D3u;
            pr_vm_cbw(vm);
            pc = 0x19D4u; break;
        case 0x19D4u:
            vm->cpu.ip = 0x19D4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x19D7u; break;
        case 0x19D7u:
            vm->cpu.ip = 0x19D7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x19D9u; break;
        case 0x19D9u:
            vm->cpu.ip = 0x19D9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x19DDu; break;
        case 0x19DDu:
            vm->cpu.ip = 0x19DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x19E0u; break;
        case 0x19E0u:
            vm->cpu.ip = 0x19E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x19E4u; break;
        case 0x19E4u:
            vm->cpu.ip = 0x19E4u;
            pr_vm_cbw(vm);
            pc = 0x19E5u; break;
        case 0x19E5u:
            vm->cpu.ip = 0x19E5u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x19E8u; break;
        case 0x19E8u:
            vm->cpu.ip = 0x19E8u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x19EAu; break;
        case 0x19EAu:
            vm->cpu.ip = 0x19EAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x19ECu; break;
        case 0x19ECu:
            vm->cpu.ip = 0x19ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F37u)));
            pc = 0x19F0u; break;
        case 0x19F0u:
            vm->cpu.ip = 0x19F0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x19F3u; break;
        case 0x19F3u:
            vm->cpu.ip = 0x19F3u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x19F7u; break;
        case 0x19F7u:
            vm->cpu.ip = 0x19F7u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1A06u : 0x19F9u; break;
        case 0x19F9u:
            vm->cpu.ip = 0x19F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x19FCu; break;
        case 0x19FCu:
            vm->cpu.ip = 0x19FCu;
            pr_vm_cbw(vm);
            pc = 0x19FDu; break;
        case 0x19FDu:
            vm->cpu.ip = 0x19FDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A00u; break;
        case 0x1A00u:
            vm->cpu.ip = 0x1A00u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1A02u; break;
        case 0x1A02u:
            vm->cpu.ip = 0x1A02u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1A06u; break;
        case 0x1A06u:
            vm->cpu.ip = 0x1A06u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A09u; break;
        case 0x1A09u:
            vm->cpu.ip = 0x1A09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1A0Du; break;
        case 0x1A0Du:
            vm->cpu.ip = 0x1A0Du;
            pr_vm_cbw(vm);
            pc = 0x1A0Eu; break;
        case 0x1A0Eu:
            vm->cpu.ip = 0x1A0Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A10u; break;
        case 0x1A10u:
            vm->cpu.ip = 0x1A10u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1A12u; break;
        case 0x1A12u:
            vm->cpu.ip = 0x1A12u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1A14u; break;
        case 0x1A14u:
            vm->cpu.ip = 0x1A14u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAFu))));
            pc = 0x1A18u; break;
        case 0x1A18u:
            vm->cpu.ip = 0x1A18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1A1Bu; break;
        case 0x1A1Bu:
            vm->cpu.ip = 0x1A1Bu;
            pr_vm_cbw(vm);
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A1Fu; break;
        case 0x1A1Fu:
            vm->cpu.ip = 0x1A1Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1A21u; break;
        case 0x1A21u:
            vm->cpu.ip = 0x1A21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1A25u; break;
        case 0x1A25u:
            vm->cpu.ip = 0x1A25u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1A27u; break;
        case 0x1A27u:
            vm->cpu.ip = 0x1A27u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1A48u : 0x1A29u; break;
        case 0x1A29u:
            vm->cpu.ip = 0x1A29u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A2Cu; break;
        case 0x1A2Cu:
            vm->cpu.ip = 0x1A2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1A30u; break;
        case 0x1A30u:
            vm->cpu.ip = 0x1A30u;
            pr_vm_cbw(vm);
            pc = 0x1A31u; break;
        case 0x1A31u:
            vm->cpu.ip = 0x1A31u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A33u; break;
        case 0x1A33u:
            vm->cpu.ip = 0x1A33u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1A35u; break;
        case 0x1A35u:
            vm->cpu.ip = 0x1A35u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1A37u; break;
        case 0x1A37u:
            vm->cpu.ip = 0x1A37u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DAFu))));
            pc = 0x1A3Bu; break;
        case 0x1A3Bu:
            vm->cpu.ip = 0x1A3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1A3Eu; break;
        case 0x1A3Eu:
            vm->cpu.ip = 0x1A3Eu;
            pr_vm_cbw(vm);
            pc = 0x1A3Fu; break;
        case 0x1A3Fu:
            vm->cpu.ip = 0x1A3Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A42u; break;
        case 0x1A42u:
            vm->cpu.ip = 0x1A42u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1A44u; break;
        case 0x1A44u:
            vm->cpu.ip = 0x1A44u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1A48u; break;
        case 0x1A48u:
            vm->cpu.ip = 0x1A48u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A4Bu; break;
        case 0x1A4Bu:
            vm->cpu.ip = 0x1A4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1A4Fu; break;
        case 0x1A4Fu:
            vm->cpu.ip = 0x1A4Fu;
            pr_vm_cbw(vm);
            pc = 0x1A50u; break;
        case 0x1A50u:
            vm->cpu.ip = 0x1A50u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A52u; break;
        case 0x1A52u:
            vm->cpu.ip = 0x1A52u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1A54u; break;
        case 0x1A54u:
            vm->cpu.ip = 0x1A54u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1A56u; break;
        case 0x1A56u:
            vm->cpu.ip = 0x1A56u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB0u))));
            pc = 0x1A5Au; break;
        case 0x1A5Au:
            vm->cpu.ip = 0x1A5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1A5Du; break;
        case 0x1A5Du:
            vm->cpu.ip = 0x1A5Du;
            pr_vm_cbw(vm);
            pc = 0x1A5Eu; break;
        case 0x1A5Eu:
            vm->cpu.ip = 0x1A5Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A61u; break;
        case 0x1A61u:
            vm->cpu.ip = 0x1A61u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1A63u; break;
        case 0x1A63u:
            vm->cpu.ip = 0x1A63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1A67u; break;
        case 0x1A67u:
            vm->cpu.ip = 0x1A67u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1A69u; break;
        case 0x1A69u:
            vm->cpu.ip = 0x1A69u;
            pc = pr_cc_be(&vm->cpu) ? 0x1A8Au : 0x1A6Bu; break;
        case 0x1A6Bu:
            vm->cpu.ip = 0x1A6Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A6Eu; break;
        case 0x1A6Eu:
            vm->cpu.ip = 0x1A6Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1A72u; break;
        case 0x1A72u:
            vm->cpu.ip = 0x1A72u;
            pr_vm_cbw(vm);
            pc = 0x1A73u; break;
        case 0x1A73u:
            vm->cpu.ip = 0x1A73u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A75u; break;
        case 0x1A75u:
            vm->cpu.ip = 0x1A75u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1A77u; break;
        case 0x1A77u:
            vm->cpu.ip = 0x1A77u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1A79u; break;
        case 0x1A79u:
            vm->cpu.ip = 0x1A79u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB0u))));
            pc = 0x1A7Du; break;
        case 0x1A7Du:
            vm->cpu.ip = 0x1A7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1A80u; break;
        case 0x1A80u:
            vm->cpu.ip = 0x1A80u;
            pr_vm_cbw(vm);
            pc = 0x1A81u; break;
        case 0x1A81u:
            vm->cpu.ip = 0x1A81u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A84u; break;
        case 0x1A84u:
            vm->cpu.ip = 0x1A84u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1A86u; break;
        case 0x1A86u:
            vm->cpu.ip = 0x1A86u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1A8Au; break;
        case 0x1A8Au:
            vm->cpu.ip = 0x1A8Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1A8Du; break;
        case 0x1A8Du:
            vm->cpu.ip = 0x1A8Du;
            pr_vm_cbw(vm);
            pc = 0x1A8Eu; break;
        case 0x1A8Eu:
            vm->cpu.ip = 0x1A8Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1A90u; break;
        case 0x1A90u:
            vm->cpu.ip = 0x1A90u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1A93u; break;
        case 0x1A93u:
            vm->cpu.ip = 0x1A93u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x1A97u; break;
        case 0x1A97u:
            vm->cpu.ip = 0x1A97u;
            pr_vm_cbw(vm);
            pc = 0x1A98u; break;
        case 0x1A98u:
            vm->cpu.ip = 0x1A98u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1A9Au; break;
        case 0x1A9Au:
            vm->cpu.ip = 0x1A9Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1A9Cu; break;
        case 0x1A9Cu:
            vm->cpu.ip = 0x1A9Cu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1A9Eu; break;
        case 0x1A9Eu:
            vm->cpu.ip = 0x1A9Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1AA0u; break;
        case 0x1AA0u:
            vm->cpu.ip = 0x1AA0u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1AA2u; break;
        case 0x1AA2u:
            vm->cpu.ip = 0x1AA2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1AA4u; break;
        case 0x1AA4u:
            vm->cpu.ip = 0x1AA4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x1AA8u; break;
        case 0x1AA8u:
            vm->cpu.ip = 0x1AA8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1AABu; break;
        case 0x1AABu:
            vm->cpu.ip = 0x1AABu;
            pr_vm_cbw(vm);
            pc = 0x1AACu; break;
        case 0x1AACu:
            vm->cpu.ip = 0x1AACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1AAFu; break;
        case 0x1AAFu:
            vm->cpu.ip = 0x1AAFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1AB1u; break;
        case 0x1AB1u:
            vm->cpu.ip = 0x1AB1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1AB5u; break;
        case 0x1AB5u:
            vm->cpu.ip = 0x1AB5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1AB7u; break;
        case 0x1AB7u:
            vm->cpu.ip = 0x1AB7u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1AE4u : 0x1AB9u; break;
        case 0x1AB9u:
            vm->cpu.ip = 0x1AB9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1ABCu; break;
        case 0x1ABCu:
            vm->cpu.ip = 0x1ABCu;
            pr_vm_cbw(vm);
            pc = 0x1ABDu; break;
        case 0x1ABDu:
            vm->cpu.ip = 0x1ABDu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1ABFu; break;
        case 0x1ABFu:
            vm->cpu.ip = 0x1ABFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1AC2u; break;
        case 0x1AC2u:
            vm->cpu.ip = 0x1AC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x1AC6u; break;
        case 0x1AC6u:
            vm->cpu.ip = 0x1AC6u;
            pr_vm_cbw(vm);
            pc = 0x1AC7u; break;
        case 0x1AC7u:
            vm->cpu.ip = 0x1AC7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1AC9u; break;
        case 0x1AC9u:
            vm->cpu.ip = 0x1AC9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1ACBu; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1ACDu; break;
        case 0x1ACDu:
            vm->cpu.ip = 0x1ACDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1ACFu; break;
        case 0x1ACFu:
            vm->cpu.ip = 0x1ACFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1AD1u; break;
        case 0x1AD1u:
            vm->cpu.ip = 0x1AD1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1AD3u; break;
        case 0x1AD3u:
            vm->cpu.ip = 0x1AD3u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x1AD7u; break;
        case 0x1AD7u:
            vm->cpu.ip = 0x1AD7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1ADAu; break;
        case 0x1ADAu:
            vm->cpu.ip = 0x1ADAu;
            pr_vm_cbw(vm);
            pc = 0x1ADBu; break;
        case 0x1ADBu:
            vm->cpu.ip = 0x1ADBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1ADEu; break;
        case 0x1ADEu:
            vm->cpu.ip = 0x1ADEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1AE0u; break;
        case 0x1AE0u:
            vm->cpu.ip = 0x1AE0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1AE4u; break;
        case 0x1AE4u:
            vm->cpu.ip = 0x1AE4u;
            pc = 0x1BCCu; break;
        case 0x1AE7u:
            vm->cpu.ip = 0x1AE7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1AE9u; break;
        case 0x1AE9u:
            vm->cpu.ip = 0x1AE9u;
            pc = pr_cc_e(&vm->cpu) ? 0x1AEEu : 0x1AEBu; break;
        case 0x1AEBu:
            vm->cpu.ip = 0x1AEBu;
            pc = 0x1BCCu; break;
        case 0x1AEEu:
            vm->cpu.ip = 0x1AEEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1AF1u; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1AF5u; break;
        case 0x1AF5u:
            vm->cpu.ip = 0x1AF5u;
            pr_vm_cbw(vm);
            pc = 0x1AF6u; break;
        case 0x1AF6u:
            vm->cpu.ip = 0x1AF6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1AF8u; break;
        case 0x1AF8u:
            vm->cpu.ip = 0x1AF8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1AFAu; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1AFCu; break;
        case 0x1AFCu:
            vm->cpu.ip = 0x1AFCu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB1u))));
            pc = 0x1B00u; break;
        case 0x1B00u:
            vm->cpu.ip = 0x1B00u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1B03u; break;
        case 0x1B03u:
            vm->cpu.ip = 0x1B03u;
            pr_vm_cbw(vm);
            pc = 0x1B04u; break;
        case 0x1B04u:
            vm->cpu.ip = 0x1B04u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B07u; break;
        case 0x1B07u:
            vm->cpu.ip = 0x1B07u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B09u; break;
        case 0x1B09u:
            vm->cpu.ip = 0x1B09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1B0Du; break;
        case 0x1B0Du:
            vm->cpu.ip = 0x1B0Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1B0Fu; break;
        case 0x1B0Fu:
            vm->cpu.ip = 0x1B0Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x1B30u : 0x1B11u; break;
        case 0x1B11u:
            vm->cpu.ip = 0x1B11u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B14u; break;
        case 0x1B14u:
            vm->cpu.ip = 0x1B14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1B18u; break;
        case 0x1B18u:
            vm->cpu.ip = 0x1B18u;
            pr_vm_cbw(vm);
            pc = 0x1B19u; break;
        case 0x1B19u:
            vm->cpu.ip = 0x1B19u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B1Bu; break;
        case 0x1B1Bu:
            vm->cpu.ip = 0x1B1Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1B1Du; break;
        case 0x1B1Du:
            vm->cpu.ip = 0x1B1Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1B1Fu; break;
        case 0x1B1Fu:
            vm->cpu.ip = 0x1B1Fu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB1u))));
            pc = 0x1B23u; break;
        case 0x1B23u:
            vm->cpu.ip = 0x1B23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1B26u; break;
        case 0x1B26u:
            vm->cpu.ip = 0x1B26u;
            pr_vm_cbw(vm);
            pc = 0x1B27u; break;
        case 0x1B27u:
            vm->cpu.ip = 0x1B27u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B2Au; break;
        case 0x1B2Au:
            vm->cpu.ip = 0x1B2Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B2Cu; break;
        case 0x1B2Cu:
            vm->cpu.ip = 0x1B2Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1B30u; break;
        case 0x1B30u:
            vm->cpu.ip = 0x1B30u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B33u; break;
        case 0x1B33u:
            vm->cpu.ip = 0x1B33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1B37u; break;
        case 0x1B37u:
            vm->cpu.ip = 0x1B37u;
            pr_vm_cbw(vm);
            pc = 0x1B38u; break;
        case 0x1B38u:
            vm->cpu.ip = 0x1B38u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B3Au; break;
        case 0x1B3Au:
            vm->cpu.ip = 0x1B3Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1B3Cu; break;
        case 0x1B3Cu:
            vm->cpu.ip = 0x1B3Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1B3Eu; break;
        case 0x1B3Eu:
            vm->cpu.ip = 0x1B3Eu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB2u))));
            pc = 0x1B42u; break;
        case 0x1B42u:
            vm->cpu.ip = 0x1B42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            pr_vm_cbw(vm);
            pc = 0x1B46u; break;
        case 0x1B46u:
            vm->cpu.ip = 0x1B46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B49u; break;
        case 0x1B49u:
            vm->cpu.ip = 0x1B49u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B4Bu; break;
        case 0x1B4Bu:
            vm->cpu.ip = 0x1B4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1B4Fu; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1B51u; break;
        case 0x1B51u:
            vm->cpu.ip = 0x1B51u;
            pc = pr_cc_be(&vm->cpu) ? 0x1B72u : 0x1B53u; break;
        case 0x1B53u:
            vm->cpu.ip = 0x1B53u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B56u; break;
        case 0x1B56u:
            vm->cpu.ip = 0x1B56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1B5Au; break;
        case 0x1B5Au:
            vm->cpu.ip = 0x1B5Au;
            pr_vm_cbw(vm);
            pc = 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B5Du; break;
        case 0x1B5Du:
            vm->cpu.ip = 0x1B5Du;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1B5Fu; break;
        case 0x1B5Fu:
            vm->cpu.ip = 0x1B5Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1B61u; break;
        case 0x1B61u:
            vm->cpu.ip = 0x1B61u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3DB2u))));
            pc = 0x1B65u; break;
        case 0x1B65u:
            vm->cpu.ip = 0x1B65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            pr_vm_cbw(vm);
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B6Cu; break;
        case 0x1B6Cu:
            vm->cpu.ip = 0x1B6Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B6Eu; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1B72u; break;
        case 0x1B72u:
            vm->cpu.ip = 0x1B72u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1B75u; break;
        case 0x1B75u:
            vm->cpu.ip = 0x1B75u;
            pr_vm_cbw(vm);
            pc = 0x1B76u; break;
        case 0x1B76u:
            vm->cpu.ip = 0x1B76u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B7Bu; break;
        case 0x1B7Bu:
            vm->cpu.ip = 0x1B7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x1B7Fu; break;
        case 0x1B7Fu:
            vm->cpu.ip = 0x1B7Fu;
            pr_vm_cbw(vm);
            pc = 0x1B80u; break;
        case 0x1B80u:
            vm->cpu.ip = 0x1B80u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B82u; break;
        case 0x1B82u:
            vm->cpu.ip = 0x1B82u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1B84u; break;
        case 0x1B84u:
            vm->cpu.ip = 0x1B84u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1B86u; break;
        case 0x1B86u:
            vm->cpu.ip = 0x1B86u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1B88u; break;
        case 0x1B88u:
            vm->cpu.ip = 0x1B88u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1B8Au; break;
        case 0x1B8Au:
            vm->cpu.ip = 0x1B8Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x1B90u; break;
        case 0x1B90u:
            vm->cpu.ip = 0x1B90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1B93u; break;
        case 0x1B93u:
            vm->cpu.ip = 0x1B93u;
            pr_vm_cbw(vm);
            pc = 0x1B94u; break;
        case 0x1B94u:
            vm->cpu.ip = 0x1B94u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1B97u; break;
        case 0x1B97u:
            vm->cpu.ip = 0x1B97u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1B99u; break;
        case 0x1B99u:
            vm->cpu.ip = 0x1B99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1B9Du; break;
        case 0x1B9Du:
            vm->cpu.ip = 0x1B9Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x1B9Fu; break;
        case 0x1B9Fu:
            vm->cpu.ip = 0x1B9Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x1BCCu : 0x1BA1u; break;
        case 0x1BA1u:
            vm->cpu.ip = 0x1BA1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1BA4u; break;
        case 0x1BA4u:
            vm->cpu.ip = 0x1BA4u;
            pr_vm_cbw(vm);
            pc = 0x1BA5u; break;
        case 0x1BA5u:
            vm->cpu.ip = 0x1BA5u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1BA7u; break;
        case 0x1BA7u:
            vm->cpu.ip = 0x1BA7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1BAAu; break;
        case 0x1BAAu:
            vm->cpu.ip = 0x1BAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x1BAEu; break;
        case 0x1BAEu:
            vm->cpu.ip = 0x1BAEu;
            pr_vm_cbw(vm);
            pc = 0x1BAFu; break;
        case 0x1BAFu:
            vm->cpu.ip = 0x1BAFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1BB1u; break;
        case 0x1BB1u:
            vm->cpu.ip = 0x1BB1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1BB3u; break;
        case 0x1BB3u:
            vm->cpu.ip = 0x1BB3u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1BB5u; break;
        case 0x1BB5u:
            vm->cpu.ip = 0x1BB5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1BB7u; break;
        case 0x1BB7u:
            vm->cpu.ip = 0x1BB7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1BB9u; break;
        case 0x1BB9u:
            vm->cpu.ip = 0x1BB9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1BBBu; break;
        case 0x1BBBu:
            vm->cpu.ip = 0x1BBBu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3F81u))));
            pc = 0x1BBFu; break;
        case 0x1BBFu:
            vm->cpu.ip = 0x1BBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1BC2u; break;
        case 0x1BC2u:
            vm->cpu.ip = 0x1BC2u;
            pr_vm_cbw(vm);
            pc = 0x1BC3u; break;
        case 0x1BC3u:
            vm->cpu.ip = 0x1BC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1BC6u; break;
        case 0x1BC6u:
            vm->cpu.ip = 0x1BC6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1BC8u; break;
        case 0x1BC8u:
            vm->cpu.ip = 0x1BC8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1BCCu; break;
        case 0x1BCCu:
            vm->cpu.ip = 0x1BCCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u))));
            pc = 0x1BCFu; break;
        case 0x1BCFu:
            vm->cpu.ip = 0x1BCFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BD0u; break;
        case 0x1BD0u:
            vm->cpu.ip = 0x1BD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1BD2u; break;
        case 0x1BD2u:
            vm->cpu.ip = 0x1BD2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BD3u; break;
        case 0x1BD3u:
            vm->cpu.ip = 0x1BD3u;
            st = pr_vm_call_far(vm, 0x1BD8u, 0x0085u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1BDCu; break;
        case 0x1BDCu:
            vm->cpu.ip = 0x1BDCu;
            pc = pr_cc_e(&vm->cpu) ? 0x1BE1u : 0x1BDEu; break;
        case 0x1BDEu:
            vm->cpu.ip = 0x1BDEu;
            pc = 0x120Eu; break;
        case 0x1BE1u:
            vm->cpu.ip = 0x1BE1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1BE4u; break;
        case 0x1BE4u:
            vm->cpu.ip = 0x1BE4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.di));
            pc = 0x1BE7u; break;
        case 0x1BE7u:
            vm->cpu.ip = 0x1BE7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDBu), (uint16_t)(vm->cpu.es));
            pc = 0x1BEAu; break;
        case 0x1BEAu:
            vm->cpu.ip = 0x1BEAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1BEDu; break;
        case 0x1BEDu:
            vm->cpu.ip = 0x1BEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x1BF1u; break;
        case 0x1BF1u:
            vm->cpu.ip = 0x1BF1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1BF4u; break;
        case 0x1BF4u:
            vm->cpu.ip = 0x1BF4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BF9u; break;
        case 0x1BF9u:
            vm->cpu.ip = 0x1BF9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1BFCu; break;
        case 0x1BFCu:
            vm->cpu.ip = 0x1BFCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A1u), (uint8_t)(0x02u));
            pc = 0x1C02u; break;
        case 0x1C02u:
            vm->cpu.ip = 0x1C02u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1C05u; break;
        case 0x1C05u:
            vm->cpu.ip = 0x1C05u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A3u), (uint8_t)(0x01u));
            pc = 0x1C0Bu; break;
        case 0x1C0Bu:
            vm->cpu.ip = 0x1C0Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1C0Eu; break;
        case 0x1C0Eu:
            vm->cpu.ip = 0x1C0Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A5u), (uint8_t)(0x02u));
            pc = 0x1C14u; break;
        case 0x1C14u:
            vm->cpu.ip = 0x1C14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1C17u; break;
        case 0x1C17u:
            vm->cpu.ip = 0x1C17u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AAu), (uint8_t)(0x01u));
            pc = 0x1C1Du; break;
        case 0x1C1Du:
            vm->cpu.ip = 0x1C1Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1C20u; break;
        case 0x1C20u:
            vm->cpu.ip = 0x1C20u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0072u), (uint8_t)(0x0Cu));
            pc = 0x1C25u; break;
        case 0x1C25u:
            vm->cpu.ip = 0x1C25u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint8_t)(0x00u));
            pc = 0x1C29u; break;
        case 0x1C29u:
            vm->cpu.ip = 0x1C29u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint8_t)(0x00u));
            pc = 0x1C2Du; break;
        case 0x1C2Du:
            vm->cpu.ip = 0x1C2Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(0x00u));
            pc = 0x1C31u; break;
        case 0x1C31u:
            vm->cpu.ip = 0x1C31u;
            pc = 0x1C36u; break;
        case 0x1C33u:
            vm->cpu.ip = 0x1C33u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1C36u; break;
        case 0x1C36u:
            vm->cpu.ip = 0x1C36u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            pr_vm_cbw(vm);
            pc = 0x1C3Au; break;
        case 0x1C3Au:
            vm->cpu.ip = 0x1C3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1C3Du; break;
        case 0x1C3Du:
            vm->cpu.ip = 0x1C3Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1C3Fu; break;
        case 0x1C3Fu:
            vm->cpu.ip = 0x1C3Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1C45u; break;
        case 0x1C45u:
            vm->cpu.ip = 0x1C45u;
            pc = pr_cc_g(&vm->cpu) ? 0x1C4Au : 0x1C47u; break;
        case 0x1C47u:
            vm->cpu.ip = 0x1C47u;
            pc = 0x1D0Cu; break;
        case 0x1C4Au:
            vm->cpu.ip = 0x1C4Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x1C4Du; break;
        case 0x1C4Du:
            vm->cpu.ip = 0x1C4Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1C4Fu; break;
        case 0x1C4Fu:
            vm->cpu.ip = 0x1C4Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C5Cu : 0x1C51u; break;
        case 0x1C51u:
            vm->cpu.ip = 0x1C51u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1C54u; break;
        case 0x1C54u:
            vm->cpu.ip = 0x1C54u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B2u), (uint8_t)(0x01u));
            pc = 0x1C5Au; break;
        case 0x1C5Au:
            vm->cpu.ip = 0x1C5Au;
            pc = 0x1C69u; break;
        case 0x1C5Cu:
            vm->cpu.ip = 0x1C5Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1C5Eu; break;
        case 0x1C5Eu:
            vm->cpu.ip = 0x1C5Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C69u : 0x1C60u; break;
        case 0x1C60u:
            vm->cpu.ip = 0x1C60u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1C63u; break;
        case 0x1C63u:
            vm->cpu.ip = 0x1C63u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B5u), (uint8_t)(0x01u));
            pc = 0x1C69u; break;
        case 0x1C69u:
            vm->cpu.ip = 0x1C69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x1C6Cu; break;
        case 0x1C6Cu:
            vm->cpu.ip = 0x1C6Cu;
            pr_vm_cbw(vm);
            pc = 0x1C6Du; break;
        case 0x1C6Du:
            vm->cpu.ip = 0x1C6Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C6Fu; break;
        case 0x1C6Fu:
            vm->cpu.ip = 0x1C6Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C71u; break;
        case 0x1C71u:
            vm->cpu.ip = 0x1C71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4263u))));
            pc = 0x1C75u; break;
        case 0x1C75u:
            vm->cpu.ip = 0x1C75u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C76u; break;
        case 0x1C76u:
            vm->cpu.ip = 0x1C76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x1C79u; break;
        case 0x1C79u:
            vm->cpu.ip = 0x1C79u;
            pr_vm_cbw(vm);
            pc = 0x1C7Au; break;
        case 0x1C7Au:
            vm->cpu.ip = 0x1C7Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C7Cu; break;
        case 0x1C7Cu:
            vm->cpu.ip = 0x1C7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C7Eu; break;
        case 0x1C7Eu:
            vm->cpu.ip = 0x1C7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4264u))));
            pc = 0x1C82u; break;
        case 0x1C82u:
            vm->cpu.ip = 0x1C82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C83u; break;
        case 0x1C83u:
            vm->cpu.ip = 0x1C83u;
            st = pr_vm_call_far(vm, 0x1C88u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C88u:
            vm->cpu.ip = 0x1C88u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x1C8Bu; break;
        case 0x1C8Bu:
            vm->cpu.ip = 0x1C8Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1C8Eu; break;
        case 0x1C8Eu:
            vm->cpu.ip = 0x1C8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x1C91u; break;
        case 0x1C91u:
            vm->cpu.ip = 0x1C91u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1C93u; break;
        case 0x1C93u:
            vm->cpu.ip = 0x1C93u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CE8u : 0x1C95u; break;
        case 0x1C95u:
            vm->cpu.ip = 0x1C95u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1C98u; break;
        case 0x1C98u:
            vm->cpu.ip = 0x1C98u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C9Bu; break;
        case 0x1C9Bu:
            vm->cpu.ip = 0x1C9Bu;
            st = pr_vm_call_far(vm, 0x1CA0u, 0x00ACu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CA0u:
            vm->cpu.ip = 0x1CA0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x01u));
            pc = 0x1CA4u; break;
        case 0x1CA4u:
            vm->cpu.ip = 0x1CA4u;
            pc = 0x1CA9u; break;
        case 0x1CA6u:
            vm->cpu.ip = 0x1CA6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1CA9u; break;
        case 0x1CA9u:
            vm->cpu.ip = 0x1CA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x1CACu; break;
        case 0x1CACu:
            vm->cpu.ip = 0x1CACu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1CAEu; break;
        case 0x1CAEu:
            vm->cpu.ip = 0x1CAEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1CB0u; break;
        case 0x1CB0u:
            vm->cpu.ip = 0x1CB0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1CB2u; break;
        case 0x1CB2u:
            vm->cpu.ip = 0x1CB2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1CB4u; break;
        case 0x1CB4u:
            vm->cpu.ip = 0x1CB4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x31FAu));
            pc = 0x1CB8u; break;
        case 0x1CB8u:
            vm->cpu.ip = 0x1CB8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint16_t)(vm->cpu.di));
            pc = 0x1CBBu; break;
        case 0x1CBBu:
            vm->cpu.ip = 0x1CBBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u), (uint16_t)(vm->cpu.ds));
            pc = 0x1CBEu; break;
        case 0x1CBEu:
            vm->cpu.ip = 0x1CBEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u)));
            pc = 0x1CC1u; break;
        case 0x1CC1u:
            vm->cpu.ip = 0x1CC1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1CC5u; break;
        case 0x1CC5u:
            vm->cpu.ip = 0x1CC5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CE0u : 0x1CC7u; break;
        case 0x1CC7u:
            vm->cpu.ip = 0x1CC7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u)));
            pc = 0x1CCAu; break;
        case 0x1CCAu:
            vm->cpu.ip = 0x1CCAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1CCFu; break;
        case 0x1CCFu:
            vm->cpu.ip = 0x1CCFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CE0u : 0x1CD1u; break;
        case 0x1CD1u:
            vm->cpu.ip = 0x1CD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu))));
            pc = 0x1CD4u; break;
        case 0x1CD4u:
            vm->cpu.ip = 0x1CD4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1CD6u; break;
        case 0x1CD6u:
            vm->cpu.ip = 0x1CD6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1CD9u; break;
        case 0x1CD9u:
            vm->cpu.ip = 0x1CD9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1CDBu; break;
        case 0x1CDBu:
            vm->cpu.ip = 0x1CDBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(0x01u));
            pc = 0x1CE0u; break;
        case 0x1CE0u:
            vm->cpu.ip = 0x1CE0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x38u); }
            pc = 0x1CE4u; break;
        case 0x1CE4u:
            vm->cpu.ip = 0x1CE4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CA6u : 0x1CE6u; break;
        case 0x1CE6u:
            vm->cpu.ip = 0x1CE6u;
            pc = 0x1D0Cu; break;
        case 0x1CE8u:
            vm->cpu.ip = 0x1CE8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1CEAu; break;
        case 0x1CEAu:
            vm->cpu.ip = 0x1CEAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D0Cu : 0x1CECu; break;
        case 0x1CECu:
            vm->cpu.ip = 0x1CECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1CEFu; break;
        case 0x1CEFu:
            vm->cpu.ip = 0x1CEFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du), (uint8_t)(0x01u));
            pc = 0x1CF4u; break;
        case 0x1CF4u:
            vm->cpu.ip = 0x1CF4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1CF7u; break;
        case 0x1CF7u:
            vm->cpu.ip = 0x1CF7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0044u), (uint8_t)(0x01u));
            pc = 0x1CFCu; break;
        case 0x1CFCu:
            vm->cpu.ip = 0x1CFCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1CFFu; break;
        case 0x1CFFu:
            vm->cpu.ip = 0x1CFFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0045u), (uint8_t)(0x01u));
            pc = 0x1D04u; break;
        case 0x1D04u:
            vm->cpu.ip = 0x1D04u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1D07u; break;
        case 0x1D07u:
            vm->cpu.ip = 0x1D07u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0047u), (uint8_t)(0x01u));
            pc = 0x1D0Cu; break;
        case 0x1D0Cu:
            vm->cpu.ip = 0x1D0Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x1D10u; break;
        case 0x1D10u:
            vm->cpu.ip = 0x1D10u;
            pc = pr_cc_e(&vm->cpu) ? 0x1D15u : 0x1D12u; break;
        case 0x1D12u:
            vm->cpu.ip = 0x1D12u;
            pc = 0x1C33u; break;
        case 0x1D15u:
            vm->cpu.ip = 0x1D15u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x1D18u; break;
        case 0x1D18u:
            vm->cpu.ip = 0x1D18u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D1Au; break;
        case 0x1D1Au:
            vm->cpu.ip = 0x1D1Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D1Cu; break;
        case 0x1D1Cu:
            vm->cpu.ip = 0x1D1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu))));
            pc = 0x1D1Fu; break;
        case 0x1D1Fu:
            vm->cpu.ip = 0x1D1Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D21u; break;
        case 0x1D21u:
            vm->cpu.ip = 0x1D21u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1D24u; break;
        case 0x1D24u:
            vm->cpu.ip = 0x1D24u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1D26u; break;
        case 0x1D26u:
            vm->cpu.ip = 0x1D26u;
            pr_vm_cwd(vm);
            pc = 0x1D27u; break;
        case 0x1D27u:
            vm->cpu.ip = 0x1D27u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1D29u; break;
        case 0x1D29u:
            vm->cpu.ip = 0x1D29u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1D2Cu; break;
        case 0x1D2Cu:
            vm->cpu.ip = 0x1D2Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x008Eu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D31u; break;
        case 0x1D31u:
            vm->cpu.ip = 0x1D31u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D34u; break;
        case 0x1D34u:
            vm->cpu.ip = 0x1D34u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D37u; break;
        case 0x1D37u:
            vm->cpu.ip = 0x1D37u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x1D39u; break;
        case 0x1D39u:
            vm->cpu.ip = 0x1D39u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D3Au; break;
        case 0x1D3Au:
            vm->cpu.ip = 0x1D3Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D3Bu; break;
        case 0x1D3Bu:
            vm->cpu.ip = 0x1D3Bu;
            st = pr_vm_call_near(vm, 0x1D3Eu, 0x4235u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D3Eu:
            vm->cpu.ip = 0x1D3Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1D41u; break;
        case 0x1D41u:
            vm->cpu.ip = 0x1D41u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1D46u; break;
        case 0x1D46u:
            vm->cpu.ip = 0x1D46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1D49u; break;
        case 0x1D49u:
            vm->cpu.ip = 0x1D49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B1u))));
            pc = 0x1D4Eu; break;
        case 0x1D4Eu:
            vm->cpu.ip = 0x1D4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1D51u; break;
        case 0x1D51u:
            vm->cpu.ip = 0x1D51u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1D55u; break;
        case 0x1D55u:
            vm->cpu.ip = 0x1D55u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D58u; break;
        case 0x1D58u:
            vm->cpu.ip = 0x1D58u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D5Bu; break;
        case 0x1D5Bu:
            vm->cpu.ip = 0x1D5Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D5Cu; break;
        case 0x1D5Cu:
            vm->cpu.ip = 0x1D5Cu;
            st = pr_vm_call_near(vm, 0x1D5Fu, 0x3F31u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D5Fu:
            vm->cpu.ip = 0x1D5Fu;
            pr_vm_cbw(vm);
            pc = 0x1D60u; break;
        case 0x1D60u:
            vm->cpu.ip = 0x1D60u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1D63u; break;
        case 0x1D63u:
            vm->cpu.ip = 0x1D63u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE2u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1D67u; break;
        case 0x1D67u:
            vm->cpu.ip = 0x1D67u;
            pc = pr_cc_ge(&vm->cpu) ? 0x1DB2u : 0x1D69u; break;
        case 0x1D69u:
            vm->cpu.ip = 0x1D69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x1D6Cu; break;
        case 0x1D6Cu:
            vm->cpu.ip = 0x1D6Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D6Eu; break;
        case 0x1D6Eu:
            vm->cpu.ip = 0x1D6Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D70u; break;
        case 0x1D70u:
            vm->cpu.ip = 0x1D70u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x1D73u; break;
        case 0x1D73u:
            vm->cpu.ip = 0x1D73u;
            pr_vm_cwd(vm);
            pc = 0x1D74u; break;
        case 0x1D74u:
            vm->cpu.ip = 0x1D74u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1D76u; break;
        case 0x1D76u:
            vm->cpu.ip = 0x1D76u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1D78u; break;
        case 0x1D78u:
            vm->cpu.ip = 0x1D78u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1D7Au; break;
        case 0x1D7Au:
            vm->cpu.ip = 0x1D7Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D7Cu; break;
        case 0x1D7Cu:
            vm->cpu.ip = 0x1D7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1D7Fu; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x1D83u; break;
        case 0x1D83u:
            vm->cpu.ip = 0x1D83u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D85u; break;
        case 0x1D85u:
            vm->cpu.ip = 0x1D85u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x1D87u; break;
        case 0x1D87u:
            vm->cpu.ip = 0x1D87u;
            pc = pr_cc_le(&vm->cpu) ? 0x1DA8u : 0x1D89u; break;
        case 0x1D89u:
            vm->cpu.ip = 0x1D89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x1D8Cu; break;
        case 0x1D8Cu:
            vm->cpu.ip = 0x1D8Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D8Eu; break;
        case 0x1D8Eu:
            vm->cpu.ip = 0x1D8Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D90u; break;
        case 0x1D90u:
            vm->cpu.ip = 0x1D90u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1D93u; break;
        case 0x1D93u:
            vm->cpu.ip = 0x1D93u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x1D97u; break;
        case 0x1D97u:
            vm->cpu.ip = 0x1D97u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D99u; break;
        case 0x1D99u:
            vm->cpu.ip = 0x1D99u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u))));
            pc = 0x1D9Cu; break;
        case 0x1D9Cu:
            vm->cpu.ip = 0x1D9Cu;
            pr_vm_cwd(vm);
            pc = 0x1D9Du; break;
        case 0x1D9Du:
            vm->cpu.ip = 0x1D9Du;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1D9Fu; break;
        case 0x1D9Fu:
            vm->cpu.ip = 0x1D9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DA2u; break;
        case 0x1DA2u:
            vm->cpu.ip = 0x1DA2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DA6u; break;
        case 0x1DA6u:
            vm->cpu.ip = 0x1DA6u;
            pc = 0x1DB0u; break;
        case 0x1DA8u:
            vm->cpu.ip = 0x1DA8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DABu; break;
        case 0x1DABu:
            vm->cpu.ip = 0x1DABu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(0x01u));
            pc = 0x1DB0u; break;
        case 0x1DB0u:
            vm->cpu.ip = 0x1DB0u;
            pc = 0x1DCFu; break;
        case 0x1DB2u:
            vm->cpu.ip = 0x1DB2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x1DB5u; break;
        case 0x1DB5u:
            vm->cpu.ip = 0x1DB5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DB7u; break;
        case 0x1DB7u:
            vm->cpu.ip = 0x1DB7u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1DB9u; break;
        case 0x1DB9u:
            vm->cpu.ip = 0x1DB9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DBCu; break;
        case 0x1DBCu:
            vm->cpu.ip = 0x1DBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x1DC0u; break;
        case 0x1DC0u:
            vm->cpu.ip = 0x1DC0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DC2u; break;
        case 0x1DC2u:
            vm->cpu.ip = 0x1DC2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u))));
            pc = 0x1DC5u; break;
        case 0x1DC5u:
            vm->cpu.ip = 0x1DC5u;
            pr_vm_cwd(vm);
            pc = 0x1DC6u; break;
        case 0x1DC6u:
            vm->cpu.ip = 0x1DC6u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1DC8u; break;
        case 0x1DC8u:
            vm->cpu.ip = 0x1DC8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DCBu; break;
        case 0x1DCBu:
            vm->cpu.ip = 0x1DCBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DCFu; break;
        case 0x1DCFu:
            vm->cpu.ip = 0x1DCFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DD2u; break;
        case 0x1DD2u:
            vm->cpu.ip = 0x1DD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x1DD6u; break;
        case 0x1DD6u:
            vm->cpu.ip = 0x1DD6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DD9u; break;
        case 0x1DD9u:
            vm->cpu.ip = 0x1DD9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DDEu; break;
        case 0x1DDEu:
            vm->cpu.ip = 0x1DDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u))));
            pc = 0x1DE1u; break;
        case 0x1DE1u:
            vm->cpu.ip = 0x1DE1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DE3u; break;
        case 0x1DE3u:
            vm->cpu.ip = 0x1DE3u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1DE5u; break;
        case 0x1DE5u:
            vm->cpu.ip = 0x1DE5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DE8u; break;
        case 0x1DE8u:
            vm->cpu.ip = 0x1DE8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B1u))));
            pc = 0x1DEDu; break;
        case 0x1DEDu:
            vm->cpu.ip = 0x1DEDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DEFu; break;
        case 0x1DEFu:
            vm->cpu.ip = 0x1DEFu;
            pr_vm_cwd(vm);
            pc = 0x1DF0u; break;
        case 0x1DF0u:
            vm->cpu.ip = 0x1DF0u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1DF2u; break;
        case 0x1DF2u:
            vm->cpu.ip = 0x1DF2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u)));
            pc = 0x1DF5u; break;
        case 0x1DF5u:
            vm->cpu.ip = 0x1DF5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DFAu; break;
        case 0x1DFAu:
            vm->cpu.ip = 0x1DFAu;
            st = pr_vm_call_far(vm, 0x1DFFu, 0x0085u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DFFu:
            vm->cpu.ip = 0x1DFFu;
            st = pr_vm_call_far(vm, 0x1E04u, 0x0085u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E04u:
            vm->cpu.ip = 0x1E04u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC7u));
            pc = 0x1E07u; break;
        case 0x1E07u:
            vm->cpu.ip = 0x1E07u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E08u; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E09u; break;
        case 0x1E09u:
            vm->cpu.ip = 0x1E09u;
            vm->cpu.di = (uint16_t)(0x0545u);
            pc = 0x1E0Cu; break;
        case 0x1E0Cu:
            vm->cpu.ip = 0x1E0Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E0Du; break;
        case 0x1E0Du:
            vm->cpu.ip = 0x1E0Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E0Eu; break;
        case 0x1E0Eu:
            vm->cpu.ip = 0x1E0Eu;
            st = pr_vm_call_far(vm, 0x1E13u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E13u:
            vm->cpu.ip = 0x1E13u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1E15u; break;
        case 0x1E15u:
            vm->cpu.ip = 0x1E15u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E16u; break;
        case 0x1E16u:
            vm->cpu.ip = 0x1E16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1E18u; break;
        case 0x1E18u:
            vm->cpu.ip = 0x1E18u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E19u; break;
        case 0x1E19u:
            vm->cpu.ip = 0x1E19u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1E1Bu; break;
        case 0x1E1Bu:
            vm->cpu.ip = 0x1E1Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E1Cu; break;
        case 0x1E1Cu:
            vm->cpu.ip = 0x1E1Cu;
            st = pr_vm_call_far(vm, 0x1E21u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E21u:
            vm->cpu.ip = 0x1E21u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1E24u; break;
        case 0x1E24u:
            vm->cpu.ip = 0x1E24u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x1E28u; break;
        case 0x1E28u:
            vm->cpu.ip = 0x1E28u;
            pc = pr_cc_e(&vm->cpu) ? 0x1E2Du : 0x1E2Au; break;
        case 0x1E2Au:
            vm->cpu.ip = 0x1E2Au;
            pc = 0x1200u; break;
        case 0x1E2Du:
            vm->cpu.ip = 0x1E2Du;
            st = pr_vm_call_far(vm, 0x1E32u, 0x0085u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E32u:
            vm->cpu.ip = 0x1E32u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1E35u; break;
        case 0x1E35u:
            vm->cpu.ip = 0x1E35u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1E38u; break;
        case 0x1E38u:
            vm->cpu.ip = 0x1E38u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E3Bu; break;
        case 0x1E3Bu:
            vm->cpu.ip = 0x1E3Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E3Fu; break;
        case 0x1E3Fu:
            vm->cpu.ip = 0x1E3Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECCu));
            pc = 0x1E43u; break;
        case 0x1E43u:
            vm->cpu.ip = 0x1E43u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E44u; break;
        case 0x1E44u:
            vm->cpu.ip = 0x1E44u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E45u; break;
        case 0x1E45u:
            vm->cpu.ip = 0x1E45u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x1E48u; break;
        case 0x1E48u:
            vm->cpu.ip = 0x1E48u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E49u; break;
        case 0x1E49u:
            vm->cpu.ip = 0x1E49u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E4Au; break;
        case 0x1E4Au:
            vm->cpu.ip = 0x1E4Au;
            vm->cpu.di = (uint16_t)(0x055Bu);
            pc = 0x1E4Du; break;
        case 0x1E4Du:
            vm->cpu.ip = 0x1E4Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E4Eu; break;
        case 0x1E4Eu:
            vm->cpu.ip = 0x1E4Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E4Fu; break;
        case 0x1E4Fu:
            vm->cpu.ip = 0x1E4Fu;
            st = pr_vm_call_far(vm, 0x1E54u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E54u:
            vm->cpu.ip = 0x1E54u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1E56u; break;
        case 0x1E56u:
            vm->cpu.ip = 0x1E56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E57u; break;
        case 0x1E57u:
            vm->cpu.ip = 0x1E57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1E59u; break;
        case 0x1E59u:
            vm->cpu.ip = 0x1E59u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E5Au; break;
        case 0x1E5Au:
            vm->cpu.ip = 0x1E5Au;
            st = pr_vm_call_far(vm, 0x1E5Fu, 0x0709u, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E5Fu:
            vm->cpu.ip = 0x1E5Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E62u; break;
        case 0x1E62u:
            vm->cpu.ip = 0x1E62u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1E63u; break;
        case 0x1E63u:
            vm->cpu.ip = 0x1E63u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E64u; break;
        case 0x1E64u:
            vm->cpu.ip = 0x1E64u;
            vm->cpu.ax = (uint16_t)(0x000Fu);
            pc = 0x1E67u; break;
        case 0x1E67u:
            vm->cpu.ip = 0x1E67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E68u; break;
        case 0x1E68u:
            vm->cpu.ip = 0x1E68u;
            st = pr_vm_call_far(vm, 0x1E6Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E6Du:
            vm->cpu.ip = 0x1E6Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E70u; break;
        case 0x1E70u:
            vm->cpu.ip = 0x1E70u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1E74u; break;
        case 0x1E74u:
            vm->cpu.ip = 0x1E74u;
            pc = pr_cc_e(&vm->cpu) ? 0x1E3Fu : 0x1E76u; break;
        case 0x1E76u:
            vm->cpu.ip = 0x1E76u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E79u; break;
        case 0x1E79u:
            vm->cpu.ip = 0x1E79u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1E7Du; break;
        case 0x1E7Du:
            vm->cpu.ip = 0x1E7Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E80u; break;
        case 0x1E80u:
            vm->cpu.ip = 0x1E80u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1E83u; break;
        case 0x1E83u:
            vm->cpu.ip = 0x1E83u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E86u; break;
        case 0x1E86u:
            vm->cpu.ip = 0x1E86u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1E89u; break;
        case 0x1E89u:
            vm->cpu.ip = 0x1E89u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E8Cu; break;
        case 0x1E8Cu:
            vm->cpu.ip = 0x1E8Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E90u; break;
        case 0x1E90u:
            vm->cpu.ip = 0x1E90u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E91u; break;
        case 0x1E91u:
            vm->cpu.ip = 0x1E91u;
            st = pr_vm_call_near(vm, 0x1E94u, 0x33E7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E94u:
            vm->cpu.ip = 0x1E94u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E95u; break;
        case 0x1E95u:
            vm->cpu.ip = 0x1E95u;
            st = pr_vm_call_near(vm, 0x1E98u, 0x382Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E98u:
            vm->cpu.ip = 0x1E98u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1E9Bu; break;
        case 0x1E9Bu:
            vm->cpu.ip = 0x1E9Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E9Eu; break;
        case 0x1E9Eu:
            vm->cpu.ip = 0x1E9Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x1EA1u; break;
        case 0x1EA1u:
            vm->cpu.ip = 0x1EA1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1EA2u; break;
        case 0x1EA2u:
            vm->cpu.ip = 0x1EA2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EA3u; break;
        case 0x1EA3u:
            vm->cpu.ip = 0x1EA3u;
            vm->cpu.di = (uint16_t)(0x04FEu);
            pc = 0x1EA6u; break;
        case 0x1EA6u:
            vm->cpu.ip = 0x1EA6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EA7u; break;
        case 0x1EA7u:
            vm->cpu.ip = 0x1EA7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EA8u; break;
        case 0x1EA8u:
            vm->cpu.ip = 0x1EA8u;
            st = pr_vm_call_far(vm, 0x1EADu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EADu:
            vm->cpu.ip = 0x1EADu;
            st = pr_vm_call_far(vm, 0x1EB2u, 0x007Cu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EB2u:
            vm->cpu.ip = 0x1EB2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1EB5u; break;
        case 0x1EB5u:
            vm->cpu.ip = 0x1EB5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1EB8u; break;
        case 0x1EB8u:
            vm->cpu.ip = 0x1EB8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1EBBu; break;
        case 0x1EBBu:
            vm->cpu.ip = 0x1EBBu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1EBFu; break;
        case 0x1EBFu:
            vm->cpu.ip = 0x1EBFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1EC2u; break;
        case 0x1EC2u:
            vm->cpu.ip = 0x1EC2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1EC5u; break;
        case 0x1EC5u:
            vm->cpu.ip = 0x1EC5u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x1EC8u; break;
        case 0x1EC8u:
            vm->cpu.ip = 0x1EC8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EC9u; break;
        case 0x1EC9u:
            vm->cpu.ip = 0x1EC9u;
            st = pr_vm_call_far(vm, 0x1ECEu, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ECEu:
            vm->cpu.ip = 0x1ECEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1ED0u; break;
        case 0x1ED0u:
            vm->cpu.ip = 0x1ED0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1ED1u; break;
        case 0x1ED1u:
            vm->cpu.ip = 0x1ED1u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_056c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006c_056c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
