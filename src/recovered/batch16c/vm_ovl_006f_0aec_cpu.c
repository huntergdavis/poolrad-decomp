#include "poolrad/batch16c_vm.h"

/* OVL_006F_0AEC: canonical_seg=0x006F entry=0x0AEC reachable_end=0x0E98 (940 code B, 984 bound B) */
pr_vm_status pr_vm_body_ovl_006f_0aec(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0AECu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0AECu:
            vm->cpu.ip = 0x0AECu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0AEDu; break;
        case 0x0AEDu:
            vm->cpu.ip = 0x0AEDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0AEFu; break;
        case 0x0AEFu:
            vm->cpu.ip = 0x0AEFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x03BAu));
            pc = 0x0AF3u; break;
        case 0x0AF3u:
            vm->cpu.ip = 0x0AF3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0AF6u; break;
        case 0x0AF6u:
            vm->cpu.ip = 0x0AF6u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0AF7u; break;
        case 0x0AF7u:
            vm->cpu.ip = 0x0AF7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0AFCu; break;
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AFDu; break;
        case 0x0AFDu:
            vm->cpu.ip = 0x0AFDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B02u; break;
        case 0x0B02u:
            vm->cpu.ip = 0x0B02u;
            st = pr_vm_call_far(vm, 0x0B07u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B07u:
            vm->cpu.ip = 0x0B07u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B0Bu; break;
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0B81u : 0x0B0Du; break;
        case 0x0B0Du:
            vm->cpu.ip = 0x0B0Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC47u));
            pc = 0x0B11u; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B12u; break;
        case 0x0B12u:
            vm->cpu.ip = 0x0B12u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B13u; break;
        case 0x0B13u:
            vm->cpu.ip = 0x0B13u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x0B16u; break;
        case 0x0B16u:
            vm->cpu.ip = 0x0B16u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B18u; break;
        case 0x0B18u:
            vm->cpu.ip = 0x0B18u;
            st = pr_vm_call_far(vm, 0x0B1Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B1Du:
            vm->cpu.ip = 0x0B1Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD47u));
            pc = 0x0B21u; break;
        case 0x0B21u:
            vm->cpu.ip = 0x0B21u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B22u; break;
        case 0x0B22u:
            vm->cpu.ip = 0x0B22u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B23u; break;
        case 0x0B23u:
            vm->cpu.ip = 0x0B23u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B28u; break;
        case 0x0B28u:
            vm->cpu.ip = 0x0B28u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B29u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            st = pr_vm_call_far(vm, 0x0B2Eu, 0x0802u, 0x0425u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B2Eu:
            vm->cpu.ip = 0x0B2Eu;
            st = pr_vm_call_far(vm, 0x0B33u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B33u:
            vm->cpu.ip = 0x0B33u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0B37u; break;
        case 0x0B37u:
            vm->cpu.ip = 0x0B37u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0B3Cu; break;
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B3Du; break;
        case 0x0B3Du:
            vm->cpu.ip = 0x0B3Du;
            st = pr_vm_call_far(vm, 0x0B42u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B42u:
            vm->cpu.ip = 0x0B42u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC47u));
            pc = 0x0B46u; break;
        case 0x0B46u:
            vm->cpu.ip = 0x0B46u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B48u; break;
        case 0x0B48u:
            vm->cpu.ip = 0x0B48u;
            vm->cpu.di = (uint16_t)(0x0AC4u);
            pc = 0x0B4Bu; break;
        case 0x0B4Bu:
            vm->cpu.ip = 0x0B4Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B4Cu; break;
        case 0x0B4Cu:
            vm->cpu.ip = 0x0B4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B4Du; break;
        case 0x0B4Du:
            vm->cpu.ip = 0x0B4Du;
            st = pr_vm_call_far(vm, 0x0B52u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B52u:
            vm->cpu.ip = 0x0B52u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD47u));
            pc = 0x0B56u; break;
        case 0x0B56u:
            vm->cpu.ip = 0x0B56u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B57u; break;
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x537Bu))));
            pc = 0x0B5Bu; break;
        case 0x0B5Bu:
            vm->cpu.ip = 0x0B5Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B5Cu; break;
        case 0x0B5Cu:
            vm->cpu.ip = 0x0B5Cu;
            st = pr_vm_call_far(vm, 0x0B61u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B61u:
            vm->cpu.ip = 0x0B61u;
            st = pr_vm_call_far(vm, 0x0B66u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B66u:
            vm->cpu.ip = 0x0B66u;
            vm->cpu.di = (uint16_t)(0x0AD6u);
            pc = 0x0B69u; break;
        case 0x0B69u:
            vm->cpu.ip = 0x0B69u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B6Au; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B6Bu; break;
        case 0x0B6Bu:
            vm->cpu.ip = 0x0B6Bu;
            st = pr_vm_call_far(vm, 0x0B70u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B70u:
            vm->cpu.ip = 0x0B70u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE48u));
            pc = 0x0B74u; break;
        case 0x0B74u:
            vm->cpu.ip = 0x0B74u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B75u; break;
        case 0x0B75u:
            vm->cpu.ip = 0x0B75u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B76u; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0B79u; break;
        case 0x0B79u:
            vm->cpu.ip = 0x0B79u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B7Au; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            st = pr_vm_call_far(vm, 0x0B7Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B7Fu:
            vm->cpu.ip = 0x0B7Fu;
            pc = 0x0BCBu; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC47u));
            pc = 0x0B85u; break;
        case 0x0B85u:
            vm->cpu.ip = 0x0B85u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B86u; break;
        case 0x0B86u:
            vm->cpu.ip = 0x0B86u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B87u; break;
        case 0x0B87u:
            vm->cpu.ip = 0x0B87u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            vm->cpu.dx = (uint16_t)(0x001Eu);
            pc = 0x0B8Fu; break;
        case 0x0B8Fu:
            vm->cpu.ip = 0x0B8Fu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0B91u; break;
        case 0x0B91u:
            vm->cpu.ip = 0x0B91u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B93u; break;
        case 0x0B93u:
            vm->cpu.ip = 0x0B93u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x2614u));
            pc = 0x0B97u; break;
        case 0x0B97u:
            vm->cpu.ip = 0x0B97u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0B98u; break;
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B99u; break;
        case 0x0B99u:
            vm->cpu.ip = 0x0B99u;
            st = pr_vm_call_far(vm, 0x0B9Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD47u));
            pc = 0x0BA2u; break;
        case 0x0BA2u:
            vm->cpu.ip = 0x0BA2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x547Du))));
            pc = 0x0BA7u; break;
        case 0x0BA7u:
            vm->cpu.ip = 0x0BA7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BA8u; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            st = pr_vm_call_far(vm, 0x0BADu, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BADu:
            vm->cpu.ip = 0x0BADu;
            st = pr_vm_call_far(vm, 0x0BB2u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            vm->cpu.di = (uint16_t)(0x0AD6u);
            pc = 0x0BB5u; break;
        case 0x0BB5u:
            vm->cpu.ip = 0x0BB5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BB7u; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            st = pr_vm_call_far(vm, 0x0BBCu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BBCu:
            vm->cpu.ip = 0x0BBCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE48u));
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BC1u; break;
        case 0x0BC1u:
            vm->cpu.ip = 0x0BC1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BC2u; break;
        case 0x0BC2u:
            vm->cpu.ip = 0x0BC2u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0BC5u; break;
        case 0x0BC5u:
            vm->cpu.ip = 0x0BC5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC6u; break;
        case 0x0BC6u:
            vm->cpu.ip = 0x0BC6u;
            st = pr_vm_call_far(vm, 0x0BCBu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BCBu:
            vm->cpu.ip = 0x0BCBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BCFu; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            pc = pr_cc_e(&vm->cpu) ? 0x0BE7u : 0x0BD1u; break;
        case 0x0BD1u:
            vm->cpu.ip = 0x0BD1u;
            vm->cpu.di = (uint16_t)(0x0AD8u);
            pc = 0x0BD4u; break;
        case 0x0BD4u:
            vm->cpu.ip = 0x0BD4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BD5u; break;
        case 0x0BD5u:
            vm->cpu.ip = 0x0BD5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE79u));
            pc = 0x0BDAu; break;
        case 0x0BDAu:
            vm->cpu.ip = 0x0BDAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BDCu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x0BDFu; break;
        case 0x0BDFu:
            vm->cpu.ip = 0x0BDFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BE0u; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            st = pr_vm_call_far(vm, 0x0BE5u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            pc = 0x0BFBu; break;
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            vm->cpu.di = (uint16_t)(0x0ADDu);
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BEBu; break;
        case 0x0BEBu:
            vm->cpu.ip = 0x0BEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BECu; break;
        case 0x0BECu:
            vm->cpu.ip = 0x0BECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE79u));
            pc = 0x0BF0u; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BF1u; break;
        case 0x0BF1u:
            vm->cpu.ip = 0x0BF1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BF2u; break;
        case 0x0BF2u:
            vm->cpu.ip = 0x0BF2u;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x0BF5u; break;
        case 0x0BF5u:
            vm->cpu.ip = 0x0BF5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            st = pr_vm_call_far(vm, 0x0BFBu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BFBu:
            vm->cpu.ip = 0x0BFBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD47u));
            pc = 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C00u; break;
        case 0x0C00u:
            vm->cpu.ip = 0x0C00u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C01u; break;
        case 0x0C01u:
            vm->cpu.ip = 0x0C01u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0C05u; break;
        case 0x0C05u:
            vm->cpu.ip = 0x0C05u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C07u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            st = pr_vm_call_far(vm, 0x0C0Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C0Cu:
            vm->cpu.ip = 0x0C0Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE79u));
            pc = 0x0C10u; break;
        case 0x0C10u:
            vm->cpu.ip = 0x0C10u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C11u; break;
        case 0x0C11u:
            vm->cpu.ip = 0x0C11u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C12u; break;
        case 0x0C12u:
            vm->cpu.ip = 0x0C12u;
            st = pr_vm_call_far(vm, 0x0C17u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C17u:
            vm->cpu.ip = 0x0C17u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE48u));
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C1Cu; break;
        case 0x0C1Cu:
            vm->cpu.ip = 0x0C1Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C1Fu; break;
        case 0x0C1Fu:
            vm->cpu.ip = 0x0C1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C20u; break;
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C25u; break;
        case 0x0C25u:
            vm->cpu.ip = 0x0C25u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            st = pr_vm_call_far(vm, 0x0C2Bu, 0x0802u, 0x025Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C2Bu:
            vm->cpu.ip = 0x0C2Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE47u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C2Fu; break;
        case 0x0C2Fu:
            vm->cpu.ip = 0x0C2Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0C33u; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C34u; break;
        case 0x0C34u:
            vm->cpu.ip = 0x0C34u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C35u; break;
        case 0x0C35u:
            vm->cpu.ip = 0x0C35u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0C39u; break;
        case 0x0C39u:
            vm->cpu.ip = 0x0C39u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C3Au; break;
        case 0x0C3Au:
            vm->cpu.ip = 0x0C3Au;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x0C3Du; break;
        case 0x0C3Du:
            vm->cpu.ip = 0x0C3Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE7Eu));
            pc = 0x0C42u; break;
        case 0x0C42u:
            vm->cpu.ip = 0x0C42u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C43u; break;
        case 0x0C43u:
            vm->cpu.ip = 0x0C43u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C44u; break;
        case 0x0C44u:
            vm->cpu.ip = 0x0C44u;
            st = pr_vm_call_far(vm, 0x0C49u, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C49u:
            vm->cpu.ip = 0x0C49u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0C4Du; break;
        case 0x0C4Du:
            vm->cpu.ip = 0x0C4Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C4Eu; break;
        case 0x0C4Eu:
            vm->cpu.ip = 0x0C4Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C4Fu; break;
        case 0x0C4Fu:
            vm->cpu.ip = 0x0C4Fu;
            st = pr_vm_call_far(vm, 0x0C54u, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C54u:
            vm->cpu.ip = 0x0C54u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C57u; break;
        case 0x0C57u:
            vm->cpu.ip = 0x0C57u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0C59u; break;
        case 0x0C59u:
            vm->cpu.ip = 0x0C59u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C5Eu; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C63u; break;
        case 0x0C63u:
            vm->cpu.ip = 0x0C63u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C66u; break;
        case 0x0C66u:
            vm->cpu.ip = 0x0C66u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0C68u; break;
        case 0x0C68u:
            vm->cpu.ip = 0x0C68u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C6Du; break;
        case 0x0C6Du:
            vm->cpu.ip = 0x0C6Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0C72u; break;
        case 0x0C72u:
            vm->cpu.ip = 0x0C72u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C75u; break;
        case 0x0C75u:
            vm->cpu.ip = 0x0C75u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0C77u; break;
        case 0x0C77u:
            vm->cpu.ip = 0x0C77u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x0C7Bu; break;
        case 0x0C7Bu:
            vm->cpu.ip = 0x0C7Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C80u; break;
        case 0x0C80u:
            vm->cpu.ip = 0x0C80u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0C85u; break;
        case 0x0C85u:
            vm->cpu.ip = 0x0C85u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0C8Fu; break;
        case 0x0C8Fu:
            vm->cpu.ip = 0x0C8Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD47u));
            pc = 0x0C93u; break;
        case 0x0C93u:
            vm->cpu.ip = 0x0C93u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C94u; break;
        case 0x0C94u:
            vm->cpu.ip = 0x0C94u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C95u; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0C99u; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C9Au; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C9Bu; break;
        case 0x0C9Bu:
            vm->cpu.ip = 0x0C9Bu;
            st = pr_vm_call_far(vm, 0x0CA0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            vm->cpu.di = (uint16_t)(0x0AE2u);
            pc = 0x0CA3u; break;
        case 0x0CA3u:
            vm->cpu.ip = 0x0CA3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CA5u; break;
        case 0x0CA5u:
            vm->cpu.ip = 0x0CA5u;
            st = pr_vm_call_far(vm, 0x0CAAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CAAu:
            vm->cpu.ip = 0x0CAAu;
            st = pr_vm_call_far(vm, 0x0CAFu, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0CB1u; break;
        case 0x0CB1u:
            vm->cpu.ip = 0x0CB1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CB6u : 0x0CB3u; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            pc = 0x0D8Fu; break;
        case 0x0CB6u:
            vm->cpu.ip = 0x0CB6u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x0CB9u; break;
        case 0x0CB9u:
            vm->cpu.ip = 0x0CB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CBAu; break;
        case 0x0CBAu:
            vm->cpu.ip = 0x0CBAu;
            st = pr_vm_call_far(vm, 0x0CBFu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CC2u; break;
        case 0x0CC2u:
            vm->cpu.ip = 0x0CC2u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CC7u; break;
        case 0x0CC7u:
            vm->cpu.ip = 0x0CC7u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0CCCu; break;
        case 0x0CCCu:
            vm->cpu.ip = 0x0CCCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0CD4u; break;
        case 0x0CD4u:
            vm->cpu.ip = 0x0CD4u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0CD9u; break;
        case 0x0CD9u:
            vm->cpu.ip = 0x0CD9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE75u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE77u), (uint16_t)(vm->cpu.dx));
            pc = 0x0CE1u; break;
        case 0x0CE1u:
            vm->cpu.ip = 0x0CE1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC47u));
            pc = 0x0CE5u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CE7u; break;
        case 0x0CE7u:
            vm->cpu.ip = 0x0CE7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CEDu; break;
        case 0x0CEDu:
            vm->cpu.ip = 0x0CEDu;
            st = pr_vm_call_far(vm, 0x0CF2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CF2u:
            vm->cpu.ip = 0x0CF2u;
            vm->cpu.di = (uint16_t)(0x0AE2u);
            pc = 0x0CF5u; break;
        case 0x0CF5u:
            vm->cpu.ip = 0x0CF5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CF6u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CF7u; break;
        case 0x0CF7u:
            vm->cpu.ip = 0x0CF7u;
            st = pr_vm_call_far(vm, 0x0CFCu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CFCu:
            vm->cpu.ip = 0x0CFCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE48u));
            pc = 0x0D00u; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D04u; break;
        case 0x0D04u:
            vm->cpu.ip = 0x0D04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D05u; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0D09u; break;
        case 0x0D09u:
            vm->cpu.ip = 0x0D09u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D0Bu; break;
        case 0x0D0Bu:
            vm->cpu.ip = 0x0D0Bu;
            st = pr_vm_call_far(vm, 0x0D10u, 0x0802u, 0x025Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D10u:
            vm->cpu.ip = 0x0D10u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE47u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D14u; break;
        case 0x0D14u:
            vm->cpu.ip = 0x0D14u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0D18u; break;
        case 0x0D18u:
            vm->cpu.ip = 0x0D18u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D19u; break;
        case 0x0D19u:
            vm->cpu.ip = 0x0D19u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D1Au; break;
        case 0x0D1Au:
            vm->cpu.ip = 0x0D1Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE75u)));
            pc = 0x0D1Eu; break;
        case 0x0D1Eu:
            vm->cpu.ip = 0x0D1Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0D1Fu; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D20u; break;
        case 0x0D20u:
            vm->cpu.ip = 0x0D20u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x0D23u; break;
        case 0x0D23u:
            vm->cpu.ip = 0x0D23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D24u; break;
        case 0x0D24u:
            vm->cpu.ip = 0x0D24u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE7Eu));
            pc = 0x0D28u; break;
        case 0x0D28u:
            vm->cpu.ip = 0x0D28u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D2Au; break;
        case 0x0D2Au:
            vm->cpu.ip = 0x0D2Au;
            st = pr_vm_call_far(vm, 0x0D2Fu, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE75u)));
            pc = 0x0D33u; break;
        case 0x0D33u:
            vm->cpu.ip = 0x0D33u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0D35u; break;
        case 0x0D35u:
            vm->cpu.ip = 0x0D35u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0D39u; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x0D3Du; break;
        case 0x0D3Du:
            vm->cpu.ip = 0x0D3Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0D41u; break;
        case 0x0D41u:
            vm->cpu.ip = 0x0D41u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D42u; break;
        case 0x0D42u:
            vm->cpu.ip = 0x0D42u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D43u; break;
        case 0x0D43u:
            vm->cpu.ip = 0x0D43u;
            st = pr_vm_call_far(vm, 0x0D48u, 0x0AF8u, 0x15C5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D4Au; break;
        case 0x0D4Au:
            vm->cpu.ip = 0x0D4Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D75u : 0x0D4Cu; break;
        case 0x0D4Cu:
            vm->cpu.ip = 0x0D4Cu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x0D4Fu; break;
        case 0x0D4Fu:
            vm->cpu.ip = 0x0D4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D50u; break;
        case 0x0D50u:
            vm->cpu.ip = 0x0D50u;
            st = pr_vm_call_far(vm, 0x0D55u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D55u:
            vm->cpu.ip = 0x0D55u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE75u)));
            pc = 0x0D59u; break;
        case 0x0D59u:
            vm->cpu.ip = 0x0D59u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x0D61u; break;
        case 0x0D61u:
            vm->cpu.ip = 0x0D61u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE75u)));
            pc = 0x0D65u; break;
        case 0x0D65u:
            vm->cpu.ip = 0x0D65u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0D69u; break;
        case 0x0D69u:
            vm->cpu.ip = 0x0D69u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0D6Du; break;
        case 0x0D6Du:
            vm->cpu.ip = 0x0D6Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE75u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D71u; break;
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE77u), (uint16_t)(vm->cpu.dx));
            pc = 0x0D75u; break;
        case 0x0D75u:
            vm->cpu.ip = 0x0D75u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0D79u; break;
        case 0x0D79u:
            vm->cpu.ip = 0x0D79u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D7Au; break;
        case 0x0D7Au:
            vm->cpu.ip = 0x0D7Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            st = pr_vm_call_far(vm, 0x0D80u, 0x0AF8u, 0x15C5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D80u:
            vm->cpu.ip = 0x0D80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D82u; break;
        case 0x0D82u:
            vm->cpu.ip = 0x0D82u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D14u : 0x0D84u; break;
        case 0x0D84u:
            vm->cpu.ip = 0x0D84u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0D88u; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D89u; break;
        case 0x0D89u:
            vm->cpu.ip = 0x0D89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D8Au; break;
        case 0x0D8Au:
            vm->cpu.ip = 0x0D8Au;
            st = pr_vm_call_far(vm, 0x0D8Fu, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D8Fu:
            vm->cpu.ip = 0x0D8Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD47u));
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D94u; break;
        case 0x0D94u:
            vm->cpu.ip = 0x0D94u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D95u; break;
        case 0x0D95u:
            vm->cpu.ip = 0x0D95u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0D99u; break;
        case 0x0D99u:
            vm->cpu.ip = 0x0D99u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D9Bu; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            st = pr_vm_call_far(vm, 0x0DA0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            vm->cpu.di = (uint16_t)(0x0AE7u);
            pc = 0x0DA3u; break;
        case 0x0DA3u:
            vm->cpu.ip = 0x0DA3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DA4u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            st = pr_vm_call_far(vm, 0x0DAAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DAAu:
            vm->cpu.ip = 0x0DAAu;
            st = pr_vm_call_far(vm, 0x0DAFu, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DAFu:
            vm->cpu.ip = 0x0DAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DB6u : 0x0DB3u; break;
        case 0x0DB3u:
            vm->cpu.ip = 0x0DB3u;
            pc = 0x0E8Du; break;
        case 0x0DB6u:
            vm->cpu.ip = 0x0DB6u;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DBAu; break;
        case 0x0DBAu:
            vm->cpu.ip = 0x0DBAu;
            st = pr_vm_call_far(vm, 0x0DBFu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DC2u; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u), (uint16_t)(vm->cpu.dx));
            pc = 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0DD2u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x0DD7u; break;
        case 0x0DD7u:
            vm->cpu.ip = 0x0DD7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE71u), (uint16_t)(vm->cpu.ax));
            pc = 0x0DDBu; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE73u), (uint16_t)(vm->cpu.dx));
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC47u));
            pc = 0x0DE3u; break;
        case 0x0DE3u:
            vm->cpu.ip = 0x0DE3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DE4u; break;
        case 0x0DE4u:
            vm->cpu.ip = 0x0DE4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DE5u; break;
        case 0x0DE5u:
            vm->cpu.ip = 0x0DE5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0DE9u; break;
        case 0x0DE9u:
            vm->cpu.ip = 0x0DE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DEAu; break;
        case 0x0DEAu:
            vm->cpu.ip = 0x0DEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            st = pr_vm_call_far(vm, 0x0DF0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF0u:
            vm->cpu.ip = 0x0DF0u;
            vm->cpu.di = (uint16_t)(0x0AE7u);
            pc = 0x0DF3u; break;
        case 0x0DF3u:
            vm->cpu.ip = 0x0DF3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DF4u; break;
        case 0x0DF4u:
            vm->cpu.ip = 0x0DF4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DF5u; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            st = pr_vm_call_far(vm, 0x0DFAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DFAu:
            vm->cpu.ip = 0x0DFAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE48u));
            pc = 0x0DFEu; break;
        case 0x0DFEu:
            vm->cpu.ip = 0x0DFEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DFFu; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0E02u; break;
        case 0x0E02u:
            vm->cpu.ip = 0x0E02u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0E07u; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E08u; break;
        case 0x0E08u:
            vm->cpu.ip = 0x0E08u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E09u; break;
        case 0x0E09u:
            vm->cpu.ip = 0x0E09u;
            st = pr_vm_call_far(vm, 0x0E0Eu, 0x0802u, 0x025Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E0Eu:
            vm->cpu.ip = 0x0E0Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE47u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0E16u; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E17u; break;
        case 0x0E17u:
            vm->cpu.ip = 0x0E17u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE71u)));
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0E1Du; break;
        case 0x0E1Du:
            vm->cpu.ip = 0x0E1Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E1Eu; break;
        case 0x0E1Eu:
            vm->cpu.ip = 0x0E1Eu;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x0E21u; break;
        case 0x0E21u:
            vm->cpu.ip = 0x0E21u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE7Eu));
            pc = 0x0E26u; break;
        case 0x0E26u:
            vm->cpu.ip = 0x0E26u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E27u; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E28u; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            st = pr_vm_call_far(vm, 0x0E2Du, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E2Du:
            vm->cpu.ip = 0x0E2Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE71u)));
            pc = 0x0E31u; break;
        case 0x0E31u:
            vm->cpu.ip = 0x0E31u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0E33u; break;
        case 0x0E33u:
            vm->cpu.ip = 0x0E33u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E37u; break;
        case 0x0E37u:
            vm->cpu.ip = 0x0E37u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E3Bu; break;
        case 0x0E3Bu:
            vm->cpu.ip = 0x0E3Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0E3Fu; break;
        case 0x0E3Fu:
            vm->cpu.ip = 0x0E3Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E40u; break;
        case 0x0E40u:
            vm->cpu.ip = 0x0E40u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            st = pr_vm_call_far(vm, 0x0E46u, 0x0AF8u, 0x15C5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E46u:
            vm->cpu.ip = 0x0E46u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0E48u; break;
        case 0x0E48u:
            vm->cpu.ip = 0x0E48u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E73u : 0x0E4Au; break;
        case 0x0E4Au:
            vm->cpu.ip = 0x0E4Au;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x0E4Du; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Eu; break;
        case 0x0E4Eu:
            vm->cpu.ip = 0x0E4Eu;
            st = pr_vm_call_far(vm, 0x0E53u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E53u:
            vm->cpu.ip = 0x0E53u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE71u)));
            pc = 0x0E57u; break;
        case 0x0E57u:
            vm->cpu.ip = 0x0E57u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E5Bu; break;
        case 0x0E5Bu:
            vm->cpu.ip = 0x0E5Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E5Fu; break;
        case 0x0E5Fu:
            vm->cpu.ip = 0x0E5Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE71u)));
            pc = 0x0E63u; break;
        case 0x0E63u:
            vm->cpu.ip = 0x0E63u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x0E67u; break;
        case 0x0E67u:
            vm->cpu.ip = 0x0E67u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x0E6Bu; break;
        case 0x0E6Bu:
            vm->cpu.ip = 0x0E6Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE71u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E6Fu; break;
        case 0x0E6Fu:
            vm->cpu.ip = 0x0E6Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE73u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0E77u; break;
        case 0x0E77u:
            vm->cpu.ip = 0x0E77u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E78u; break;
        case 0x0E78u:
            vm->cpu.ip = 0x0E78u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E79u; break;
        case 0x0E79u:
            vm->cpu.ip = 0x0E79u;
            st = pr_vm_call_far(vm, 0x0E7Eu, 0x0AF8u, 0x15C5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E7Eu:
            vm->cpu.ip = 0x0E7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E12u : 0x0E82u; break;
        case 0x0E82u:
            vm->cpu.ip = 0x0E82u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE80u));
            pc = 0x0E86u; break;
        case 0x0E86u:
            vm->cpu.ip = 0x0E86u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E87u; break;
        case 0x0E87u:
            vm->cpu.ip = 0x0E87u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            st = pr_vm_call_far(vm, 0x0E8Du, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E8Du:
            vm->cpu.ip = 0x0E8Du;
            st = pr_vm_call_far(vm, 0x0E92u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E92u:
            vm->cpu.ip = 0x0E92u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0E94u; break;
        case 0x0E94u:
            vm->cpu.ip = 0x0E94u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0E95u; break;
        case 0x0E95u:
            vm->cpu.ip = 0x0E95u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_0aec(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006f_0aec(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
