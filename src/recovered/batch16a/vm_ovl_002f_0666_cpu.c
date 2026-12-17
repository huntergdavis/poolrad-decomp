#include "poolrad/batch16a_vm.h"

/* OVL_002F_0666: canonical_seg=0x002F entry=0x0666 reachable_end=0x0858 (498 code B, 538 bound B) */
pr_vm_status pr_vm_body_ovl_002f_0666(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0666u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0666u:
            vm->cpu.ip = 0x0666u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Cu));
            pc = 0x066Du; break;
        case 0x066Du:
            vm->cpu.ip = 0x066Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0676u; break;
        case 0x0676u:
            vm->cpu.ip = 0x0676u;
            st = pr_vm_call_far(vm, 0x067Bu, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x067Bu:
            vm->cpu.ip = 0x067Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u), (uint8_t)(0x00u));
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0687u; break;
        case 0x0687u:
            vm->cpu.ip = 0x0687u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x06B6u : 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x0692u; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0693u; break;
        case 0x0693u:
            vm->cpu.ip = 0x0693u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0699u; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            st = pr_vm_call_far(vm, 0x069Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            vm->cpu.di = (uint16_t)(0x05F9u);
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            pr_vm_push16(vm, vm->cpu.cs);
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
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            pr_vm_push16(vm, vm->cpu.ss);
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
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x06BAu; break;
        case 0x06BAu:
            vm->cpu.ip = 0x06BAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06BBu; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            st = pr_vm_call_far(vm, 0x06C6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            vm->cpu.di = (uint16_t)(0x05FFu);
            pc = 0x06C9u; break;
        case 0x06C9u:
            vm->cpu.ip = 0x06C9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06CBu; break;
        case 0x06CBu:
            vm->cpu.ip = 0x06CBu;
            st = pr_vm_call_far(vm, 0x06D0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06D4u; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D5u; break;
        case 0x06D5u:
            vm->cpu.ip = 0x06D5u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            st = pr_vm_call_far(vm, 0x06DEu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06DEu:
            vm->cpu.ip = 0x06DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x06E1u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06E7u; break;
        case 0x06E7u:
            vm->cpu.ip = 0x06E7u;
            pc = pr_cc_be(&vm->cpu) ? 0x0711u : 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x06EDu; break;
        case 0x06EDu:
            vm->cpu.ip = 0x06EDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06EEu; break;
        case 0x06EEu:
            vm->cpu.ip = 0x06EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06F3u; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06F4u; break;
        case 0x06F4u:
            vm->cpu.ip = 0x06F4u;
            st = pr_vm_call_far(vm, 0x06F9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06F9u:
            vm->cpu.ip = 0x06F9u;
            vm->cpu.di = (uint16_t)(0x0609u);
            pc = 0x06FCu; break;
        case 0x06FCu:
            vm->cpu.ip = 0x06FCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            st = pr_vm_call_far(vm, 0x0703u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0706u; break;
        case 0x0706u:
            vm->cpu.ip = 0x0706u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0708u; break;
        case 0x0708u:
            vm->cpu.ip = 0x0708u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x070Cu; break;
        case 0x070Cu:
            vm->cpu.ip = 0x070Cu;
            st = pr_vm_call_far(vm, 0x0711u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x00u));
            pc = 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(0x00u));
            pc = 0x0719u; break;
        case 0x0719u:
            vm->cpu.ip = 0x0719u;
            pc = 0x071Eu; break;
        case 0x071Bu:
            vm->cpu.ip = 0x071Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0721u; break;
        case 0x0721u:
            vm->cpu.ip = 0x0721u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0728u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pc = pr_cc_be(&vm->cpu) ? 0x0733u : 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x01u));
            pc = 0x0733u; break;
        case 0x0733u:
            vm->cpu.ip = 0x0733u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            pc = pr_cc_ne(&vm->cpu) ? 0x071Bu : 0x0739u; break;
        case 0x0739u:
            vm->cpu.ip = 0x0739u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x073Du; break;
        case 0x073Du:
            vm->cpu.ip = 0x073Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0782u : 0x073Fu; break;
        case 0x073Fu:
            vm->cpu.ip = 0x073Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x074Cu; break;
        case 0x074Cu:
            vm->cpu.ip = 0x074Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0782u : 0x074Eu; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0782u : 0x075Au; break;
        case 0x075Au:
            vm->cpu.ip = 0x075Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x075Fu; break;
        case 0x075Fu:
            vm->cpu.ip = 0x075Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0760u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0763u; break;
        case 0x0763u:
            vm->cpu.ip = 0x0763u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            st = pr_vm_call_far(vm, 0x076Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            vm->cpu.di = (uint16_t)(0x060Eu);
            pc = 0x076Du; break;
        case 0x076Du:
            vm->cpu.ip = 0x076Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x076Eu; break;
        case 0x076Eu:
            vm->cpu.ip = 0x076Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            st = pr_vm_call_far(vm, 0x0774u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0777u; break;
        case 0x0777u:
            vm->cpu.ip = 0x0777u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0778u; break;
        case 0x0778u:
            vm->cpu.ip = 0x0778u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x077Du; break;
        case 0x077Du:
            vm->cpu.ip = 0x077Du;
            st = pr_vm_call_far(vm, 0x0782u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0785u; break;
        case 0x0785u:
            vm->cpu.ip = 0x0785u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x078Bu; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            pc = pr_cc_le(&vm->cpu) ? 0x07C4u : 0x078Du; break;
        case 0x078Du:
            vm->cpu.ip = 0x078Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0011u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x079Au; break;
        case 0x079Au:
            vm->cpu.ip = 0x079Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x07C4u : 0x079Cu; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07A1u; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07A2u; break;
        case 0x07A2u:
            vm->cpu.ip = 0x07A2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x07A5u; break;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07A6u; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            st = pr_vm_call_far(vm, 0x07ACu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            vm->cpu.di = (uint16_t)(0x0614u);
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            st = pr_vm_call_far(vm, 0x07B6u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x07B9u; break;
        case 0x07B9u:
            vm->cpu.ip = 0x07B9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07BAu; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07BBu; break;
        case 0x07BBu:
            vm->cpu.ip = 0x07BBu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x07BEu; break;
        case 0x07BEu:
            vm->cpu.ip = 0x07BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07BFu; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            st = pr_vm_call_far(vm, 0x07C4u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x07C8u; break;
        case 0x07C8u:
            vm->cpu.ip = 0x07C8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07C9u; break;
        case 0x07C9u:
            vm->cpu.ip = 0x07C9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07CAu; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x07CDu; break;
        case 0x07CDu:
            vm->cpu.ip = 0x07CDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07CFu; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            st = pr_vm_call_far(vm, 0x07D4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07D4u:
            vm->cpu.ip = 0x07D4u;
            vm->cpu.di = (uint16_t)(0x061Au);
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07D8u; break;
        case 0x07D8u:
            vm->cpu.ip = 0x07D8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07D9u; break;
        case 0x07D9u:
            vm->cpu.ip = 0x07D9u;
            st = pr_vm_call_far(vm, 0x07DEu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x07E1u; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x07E6u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E7u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            st = pr_vm_call_far(vm, 0x07ECu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x07EFu; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07F0u; break;
        case 0x07F0u:
            vm->cpu.ip = 0x07F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07F1u; break;
        case 0x07F1u:
            vm->cpu.ip = 0x07F1u;
            vm->cpu.di = (uint16_t)(0x0625u);
            pc = 0x07F4u; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            st = pr_vm_call_far(vm, 0x07FBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07FBu:
            vm->cpu.ip = 0x07FBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x07FEu; break;
        case 0x07FEu:
            vm->cpu.ip = 0x07FEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0800u; break;
        case 0x0800u:
            vm->cpu.ip = 0x0800u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0805u; break;
        case 0x0805u:
            vm->cpu.ip = 0x0805u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x080Bu; break;
        case 0x080Bu:
            vm->cpu.ip = 0x080Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0812u; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0814u; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            st = pr_vm_call_far(vm, 0x0819u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            pc = pr_cc_e(&vm->cpu) ? 0x083Fu : 0x0825u; break;
        case 0x0825u:
            vm->cpu.ip = 0x0825u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x082Bu; break;
        case 0x082Bu:
            vm->cpu.ip = 0x082Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x082Cu; break;
        case 0x082Cu:
            vm->cpu.ip = 0x082Cu;
            vm->cpu.di = (uint16_t)(0x0626u);
            pc = 0x082Fu; break;
        case 0x082Fu:
            vm->cpu.ip = 0x082Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0831u; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            st = pr_vm_call_far(vm, 0x0836u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pc = pr_cc_ne(&vm->cpu) ? 0x083Fu : 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x083Bu; break;
        case 0x083Bu:
            vm->cpu.ip = 0x083Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0842u; break;
        case 0x0842u:
            vm->cpu.ip = 0x0842u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            vm->cpu.di = (uint16_t)(0x0646u);
            pc = 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x084Au; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x084Bu; break;
        case 0x084Bu:
            vm->cpu.ip = 0x084Bu;
            st = pr_vm_call_far(vm, 0x0850u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pc = pr_cc_e(&vm->cpu) ? 0x07ECu : 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0854u; break;
        case 0x0854u:
            vm->cpu.ip = 0x0854u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0855u; break;
        case 0x0855u:
            vm->cpu.ip = 0x0855u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_0666(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_002f_0666(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
