#include "poolrad/batch16b_vm.h"

/* OVL_006A_1A97: canonical_seg=0x006A entry=0x1A97 reachable_end=0x1BF0 (345 code B, 450 bound B) */
pr_vm_status pr_vm_body_ovl_006a_1a97(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A97u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A97u:
            vm->cpu.ip = 0x1A97u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A98u; break;
        case 0x1A98u:
            vm->cpu.ip = 0x1A98u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A9Au; break;
        case 0x1A9Au:
            vm->cpu.ip = 0x1A9Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x022Cu));
            pc = 0x1A9Eu; break;
        case 0x1A9Eu:
            vm->cpu.ip = 0x1A9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1AA0u; break;
        case 0x1AA0u:
            vm->cpu.ip = 0x1AA0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AA1u; break;
        case 0x1AA1u:
            vm->cpu.ip = 0x1AA1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x1AA3u; break;
        case 0x1AA3u:
            vm->cpu.ip = 0x1AA3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AA4u; break;
        case 0x1AA4u:
            vm->cpu.ip = 0x1AA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1AA6u; break;
        case 0x1AA6u:
            vm->cpu.ip = 0x1AA6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AA7u; break;
        case 0x1AA7u:
            vm->cpu.ip = 0x1AA7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD5u));
            pc = 0x1AABu; break;
        case 0x1AABu:
            vm->cpu.ip = 0x1AABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AACu; break;
        case 0x1AACu:
            vm->cpu.ip = 0x1AACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AADu; break;
        case 0x1AADu:
            vm->cpu.ip = 0x1AADu;
            vm->cpu.di = (uint16_t)(0x1A30u);
            pc = 0x1AB0u; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AB1u; break;
        case 0x1AB1u:
            vm->cpu.ip = 0x1AB1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AB2u; break;
        case 0x1AB2u:
            vm->cpu.ip = 0x1AB2u;
            st = pr_vm_call_far(vm, 0x1AB7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AB7u:
            vm->cpu.ip = 0x1AB7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x1ABBu; break;
        case 0x1ABBu:
            vm->cpu.ip = 0x1ABBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1ABCu; break;
        case 0x1ABCu:
            vm->cpu.ip = 0x1ABCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1ABDu; break;
        case 0x1ABDu:
            vm->cpu.ip = 0x1ABDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49E2u))));
            pc = 0x1AC0u; break;
        case 0x1AC0u:
            vm->cpu.ip = 0x1AC0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AC1u; break;
        case 0x1AC1u:
            vm->cpu.ip = 0x1AC1u;
            st = pr_vm_call_far(vm, 0x1AC6u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AC6u:
            vm->cpu.ip = 0x1AC6u;
            st = pr_vm_call_far(vm, 0x1ACBu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            vm->cpu.di = (uint16_t)(0x1A3Eu);
            pc = 0x1ACEu; break;
        case 0x1ACEu:
            vm->cpu.ip = 0x1ACEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1ACFu; break;
        case 0x1ACFu:
            vm->cpu.ip = 0x1ACFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AD0u; break;
        case 0x1AD0u:
            vm->cpu.ip = 0x1AD0u;
            st = pr_vm_call_far(vm, 0x1AD5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AD5u:
            vm->cpu.ip = 0x1AD5u;
            st = pr_vm_call_far(vm, 0x1ADAu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ADAu:
            vm->cpu.ip = 0x1ADAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x00u));
            pc = 0x1ADEu; break;
        case 0x1ADEu:
            vm->cpu.ip = 0x1ADEu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1AE3u; break;
        case 0x1AE3u:
            vm->cpu.ip = 0x1AE3u;
            pc = pr_cc_be(&vm->cpu) ? 0x1B0Du : 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x1AE9u; break;
        case 0x1AE9u:
            vm->cpu.ip = 0x1AE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AEAu; break;
        case 0x1AEAu:
            vm->cpu.ip = 0x1AEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AEBu; break;
        case 0x1AEBu:
            vm->cpu.ip = 0x1AEBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1AEEu; break;
        case 0x1AEEu:
            vm->cpu.ip = 0x1AEEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AEFu; break;
        case 0x1AEFu:
            vm->cpu.ip = 0x1AEFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AF0u; break;
        case 0x1AF0u:
            vm->cpu.ip = 0x1AF0u;
            st = pr_vm_call_far(vm, 0x1AF5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AF5u:
            vm->cpu.ip = 0x1AF5u;
            vm->cpu.di = (uint16_t)(0x1A55u);
            pc = 0x1AF8u; break;
        case 0x1AF8u:
            vm->cpu.ip = 0x1AF8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AF9u; break;
        case 0x1AF9u:
            vm->cpu.ip = 0x1AF9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AFAu; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            st = pr_vm_call_far(vm, 0x1AFFu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AFFu:
            vm->cpu.ip = 0x1AFFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1B02u; break;
        case 0x1B02u:
            vm->cpu.ip = 0x1B02u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B03u; break;
        case 0x1B03u:
            vm->cpu.ip = 0x1B03u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B04u; break;
        case 0x1B04u:
            vm->cpu.ip = 0x1B04u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1B07u; break;
        case 0x1B07u:
            vm->cpu.ip = 0x1B07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B08u; break;
        case 0x1B08u:
            vm->cpu.ip = 0x1B08u;
            st = pr_vm_call_far(vm, 0x1B0Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B0Du:
            vm->cpu.ip = 0x1B0Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x1B12u; break;
        case 0x1B12u:
            vm->cpu.ip = 0x1B12u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1B3Cu : 0x1B14u; break;
        case 0x1B14u:
            vm->cpu.ip = 0x1B14u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x1B18u; break;
        case 0x1B18u:
            vm->cpu.ip = 0x1B18u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B19u; break;
        case 0x1B19u:
            vm->cpu.ip = 0x1B19u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B1Au; break;
        case 0x1B1Au:
            vm->cpu.ip = 0x1B1Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1B1Du; break;
        case 0x1B1Du:
            vm->cpu.ip = 0x1B1Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B1Eu; break;
        case 0x1B1Eu:
            vm->cpu.ip = 0x1B1Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B1Fu; break;
        case 0x1B1Fu:
            vm->cpu.ip = 0x1B1Fu;
            st = pr_vm_call_far(vm, 0x1B24u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B24u:
            vm->cpu.ip = 0x1B24u;
            vm->cpu.di = (uint16_t)(0x1A5Du);
            pc = 0x1B27u; break;
        case 0x1B27u:
            vm->cpu.ip = 0x1B27u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B28u; break;
        case 0x1B28u:
            vm->cpu.ip = 0x1B28u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B29u; break;
        case 0x1B29u:
            vm->cpu.ip = 0x1B29u;
            st = pr_vm_call_far(vm, 0x1B2Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B2Eu:
            vm->cpu.ip = 0x1B2Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1B31u; break;
        case 0x1B31u:
            vm->cpu.ip = 0x1B31u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B32u; break;
        case 0x1B32u:
            vm->cpu.ip = 0x1B32u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B33u; break;
        case 0x1B33u:
            vm->cpu.ip = 0x1B33u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1B36u; break;
        case 0x1B36u:
            vm->cpu.ip = 0x1B36u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B37u; break;
        case 0x1B37u:
            vm->cpu.ip = 0x1B37u;
            st = pr_vm_call_far(vm, 0x1B3Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B3Cu:
            vm->cpu.ip = 0x1B3Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED5u));
            pc = 0x1B40u; break;
        case 0x1B40u:
            vm->cpu.ip = 0x1B40u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B41u; break;
        case 0x1B41u:
            vm->cpu.ip = 0x1B41u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B42u; break;
        case 0x1B42u:
            vm->cpu.ip = 0x1B42u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B46u; break;
        case 0x1B46u:
            vm->cpu.ip = 0x1B46u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B47u; break;
        case 0x1B47u:
            vm->cpu.ip = 0x1B47u;
            st = pr_vm_call_far(vm, 0x1B4Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B4Cu:
            vm->cpu.ip = 0x1B4Cu;
            vm->cpu.di = (uint16_t)(0x1A65u);
            pc = 0x1B4Fu; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B50u; break;
        case 0x1B50u:
            vm->cpu.ip = 0x1B50u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B51u; break;
        case 0x1B51u:
            vm->cpu.ip = 0x1B51u;
            st = pr_vm_call_far(vm, 0x1B56u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B56u:
            vm->cpu.ip = 0x1B56u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1B59u; break;
        case 0x1B59u:
            vm->cpu.ip = 0x1B59u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B5Au; break;
        case 0x1B5Au:
            vm->cpu.ip = 0x1B5Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1B5Eu; break;
        case 0x1B5Eu:
            vm->cpu.ip = 0x1B5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B5Fu; break;
        case 0x1B5Fu:
            vm->cpu.ip = 0x1B5Fu;
            st = pr_vm_call_far(vm, 0x1B64u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B64u:
            vm->cpu.ip = 0x1B64u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC9u));
            pc = 0x1B67u; break;
        case 0x1B67u:
            vm->cpu.ip = 0x1B67u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            vm->cpu.di = (uint16_t)(0x1A6Bu);
            pc = 0x1B6Cu; break;
        case 0x1B6Cu:
            vm->cpu.ip = 0x1B6Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B6Du; break;
        case 0x1B6Du:
            vm->cpu.ip = 0x1B6Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B6Eu; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            st = pr_vm_call_far(vm, 0x1B73u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B73u:
            vm->cpu.ip = 0x1B73u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1B76u; break;
        case 0x1B76u:
            vm->cpu.ip = 0x1B76u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B77u; break;
        case 0x1B77u:
            vm->cpu.ip = 0x1B77u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1B7Au; break;
        case 0x1B7Au:
            vm->cpu.ip = 0x1B7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B7Bu; break;
        case 0x1B7Bu:
            vm->cpu.ip = 0x1B7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1B7Du; break;
        case 0x1B7Du:
            vm->cpu.ip = 0x1B7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B7Eu; break;
        case 0x1B7Eu:
            vm->cpu.ip = 0x1B7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1B80u; break;
        case 0x1B80u:
            vm->cpu.ip = 0x1B80u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B81u; break;
        case 0x1B81u:
            vm->cpu.ip = 0x1B81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B83u; break;
        case 0x1B83u:
            vm->cpu.ip = 0x1B83u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B84u; break;
        case 0x1B84u:
            vm->cpu.ip = 0x1B84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B86u; break;
        case 0x1B86u:
            vm->cpu.ip = 0x1B86u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B87u; break;
        case 0x1B87u:
            vm->cpu.ip = 0x1B87u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x1B8Au; break;
        case 0x1B8Au:
            vm->cpu.ip = 0x1B8Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B8Bu; break;
        case 0x1B8Bu:
            vm->cpu.ip = 0x1B8Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            st = pr_vm_call_far(vm, 0x1B91u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B91u:
            vm->cpu.ip = 0x1B91u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B94u; break;
        case 0x1B94u:
            vm->cpu.ip = 0x1B94u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1B98u; break;
        case 0x1B98u:
            vm->cpu.ip = 0x1B98u;
            pc = pr_cc_e(&vm->cpu) ? 0x1BBFu : 0x1B9Au; break;
        case 0x1B9Au:
            vm->cpu.ip = 0x1B9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1B9Du; break;
        case 0x1B9Du:
            vm->cpu.ip = 0x1B9Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x1B9Fu; break;
        case 0x1B9Fu:
            vm->cpu.ip = 0x1B9Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BAEu : 0x1BA1u; break;
        case 0x1BA1u:
            vm->cpu.ip = 0x1BA1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1BA6u; break;
        case 0x1BA6u:
            vm->cpu.ip = 0x1BA6u;
            pc = pr_cc_be(&vm->cpu) ? 0x1BACu : 0x1BA8u; break;
        case 0x1BA8u:
            vm->cpu.ip = 0x1BA8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1BACu; break;
        case 0x1BACu:
            vm->cpu.ip = 0x1BACu;
            pc = 0x1BBDu; break;
        case 0x1BAEu:
            vm->cpu.ip = 0x1BAEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x1BB0u; break;
        case 0x1BB0u:
            vm->cpu.ip = 0x1BB0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BBDu : 0x1BB2u; break;
        case 0x1BB2u:
            vm->cpu.ip = 0x1BB2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x1BB7u; break;
        case 0x1BB7u:
            vm->cpu.ip = 0x1BB7u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1BBDu : 0x1BB9u; break;
        case 0x1BB9u:
            vm->cpu.ip = 0x1BB9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1BBDu; break;
        case 0x1BBDu:
            vm->cpu.ip = 0x1BBDu;
            pc = 0x1BD4u; break;
        case 0x1BBFu:
            vm->cpu.ip = 0x1BBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1BC2u; break;
        case 0x1BC2u:
            vm->cpu.ip = 0x1BC2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x46u);
            pc = 0x1BC4u; break;
        case 0x1BC4u:
            vm->cpu.ip = 0x1BC4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BCCu : 0x1BC6u; break;
        case 0x1BC6u:
            vm->cpu.ip = 0x1BC6u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1BCAu; break;
        case 0x1BCAu:
            vm->cpu.ip = 0x1BCAu;
            pc = 0x1BD4u; break;
        case 0x1BCCu:
            vm->cpu.ip = 0x1BCCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x1BCEu; break;
        case 0x1BCEu:
            vm->cpu.ip = 0x1BCEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BD4u : 0x1BD0u; break;
        case 0x1BD0u:
            vm->cpu.ip = 0x1BD0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1BD4u; break;
        case 0x1BD4u:
            vm->cpu.ip = 0x1BD4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1BD7u; break;
        case 0x1BD7u:
            vm->cpu.ip = 0x1BD7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BD8u; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            vm->cpu.di = (uint16_t)(0x1A77u);
            pc = 0x1BDBu; break;
        case 0x1BDBu:
            vm->cpu.ip = 0x1BDBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1BDCu; break;
        case 0x1BDCu:
            vm->cpu.ip = 0x1BDCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BDDu; break;
        case 0x1BDDu:
            vm->cpu.ip = 0x1BDDu;
            st = pr_vm_call_far(vm, 0x1BE2u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BE2u:
            vm->cpu.ip = 0x1BE2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BE7u : 0x1BE4u; break;
        case 0x1BE4u:
            vm->cpu.ip = 0x1BE4u;
            pc = 0x1A9Eu; break;
        case 0x1BE7u:
            vm->cpu.ip = 0x1BE7u;
            st = pr_vm_call_far(vm, 0x1BECu, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BECu:
            vm->cpu.ip = 0x1BECu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1BEEu; break;
        case 0x1BEEu:
            vm->cpu.ip = 0x1BEEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1BEFu; break;
        case 0x1BEFu:
            vm->cpu.ip = 0x1BEFu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_1a97(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006a_1a97(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
