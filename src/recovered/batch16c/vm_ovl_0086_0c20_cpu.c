#include "poolrad/batch16c_vm.h"

/* OVL_0086_0C20: canonical_seg=0x0086 entry=0x0C20 reachable_end=0x0F4F (815 code B, 815 bound B) */
pr_vm_status pr_vm_body_ovl_0086_0c20(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C20u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0C21u; break;
        case 0x0C21u:
            vm->cpu.ip = 0x0C21u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0C23u; break;
        case 0x0C23u:
            vm->cpu.ip = 0x0C23u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0026u));
            pc = 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0C29u; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0C2Du; break;
        case 0x0C2Du:
            vm->cpu.ip = 0x0C2Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C30u; break;
        case 0x0C30u:
            vm->cpu.ip = 0x0C30u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x0C33u; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0C37u; break;
        case 0x0C37u:
            vm->cpu.ip = 0x0C37u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0C3Cu; break;
        case 0x0C3Cu:
            vm->cpu.ip = 0x0C3Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C41u : 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            pc = 0x0D30u; break;
        case 0x0C41u:
            vm->cpu.ip = 0x0C41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0C44u; break;
        case 0x0C44u:
            vm->cpu.ip = 0x0C44u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C46u; break;
        case 0x0C46u:
            vm->cpu.ip = 0x0C46u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C48u; break;
        case 0x0C48u:
            vm->cpu.ip = 0x0C48u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0C4Au; break;
        case 0x0C4Au:
            vm->cpu.ip = 0x0C4Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0C4Cu; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x3201u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C51u; break;
        case 0x0C51u:
            vm->cpu.ip = 0x0C51u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C56u : 0x0C53u; break;
        case 0x0C53u:
            vm->cpu.ip = 0x0C53u;
            pc = 0x0D30u; break;
        case 0x0C56u:
            vm->cpu.ip = 0x0C56u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DBFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C5Bu; break;
        case 0x0C5Bu:
            vm->cpu.ip = 0x0C5Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CC6u : 0x0C5Du; break;
        case 0x0C5Du:
            vm->cpu.ip = 0x0C5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C5Fu; break;
        case 0x0C5Fu:
            vm->cpu.ip = 0x0C5Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C60u; break;
        case 0x0C60u:
            vm->cpu.ip = 0x0C60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x0C62u; break;
        case 0x0C62u:
            vm->cpu.ip = 0x0C62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C63u; break;
        case 0x0C63u:
            vm->cpu.ip = 0x0C63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0C65u; break;
        case 0x0C65u:
            vm->cpu.ip = 0x0C65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C66u; break;
        case 0x0C66u:
            vm->cpu.ip = 0x0C66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0C69u; break;
        case 0x0C69u:
            vm->cpu.ip = 0x0C69u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C6Bu; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x0C6Eu; break;
        case 0x0C6Eu:
            vm->cpu.ip = 0x0C6Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0C70u; break;
        case 0x0C70u:
            vm->cpu.ip = 0x0C70u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C72u; break;
        case 0x0C72u:
            vm->cpu.ip = 0x0C72u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x28E9u));
            pc = 0x0C76u; break;
        case 0x0C76u:
            vm->cpu.ip = 0x0C76u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0C77u; break;
        case 0x0C77u:
            vm->cpu.ip = 0x0C77u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C78u; break;
        case 0x0C78u:
            vm->cpu.ip = 0x0C78u;
            st = pr_vm_call_far(vm, 0x0C7Du, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C7Du:
            vm->cpu.ip = 0x0C7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C7Fu; break;
        case 0x0C7Fu:
            vm->cpu.ip = 0x0C7Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C80u; break;
        case 0x0C80u:
            vm->cpu.ip = 0x0C80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0C82u; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0C85u; break;
        case 0x0C85u:
            vm->cpu.ip = 0x0C85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C86u; break;
        case 0x0C86u:
            vm->cpu.ip = 0x0C86u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x0C89u; break;
        case 0x0C89u:
            vm->cpu.ip = 0x0C89u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C8Bu; break;
        case 0x0C8Bu:
            vm->cpu.ip = 0x0C8Bu;
            vm->cpu.di = (uint16_t)(0x0BAEu);
            pc = 0x0C8Eu; break;
        case 0x0C8Eu:
            vm->cpu.ip = 0x0C8Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C8Fu; break;
        case 0x0C8Fu:
            vm->cpu.ip = 0x0C8Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C90u; break;
        case 0x0C90u:
            vm->cpu.ip = 0x0C90u;
            st = pr_vm_call_far(vm, 0x0C95u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            st = pr_vm_call_far(vm, 0x0C9Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x0C9Du; break;
        case 0x0C9Du:
            vm->cpu.ip = 0x0C9Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C9Fu; break;
        case 0x0C9Fu:
            vm->cpu.ip = 0x0C9Fu;
            vm->cpu.di = (uint16_t)(0x0BC8u);
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CA3u; break;
        case 0x0CA3u:
            vm->cpu.ip = 0x0CA3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            st = pr_vm_call_far(vm, 0x0CA9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CA9u:
            vm->cpu.ip = 0x0CA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0CABu; break;
        case 0x0CABu:
            vm->cpu.ip = 0x0CABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CACu; break;
        case 0x0CACu:
            vm->cpu.ip = 0x0CACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0CAEu; break;
        case 0x0CAEu:
            vm->cpu.ip = 0x0CAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0CB1u; break;
        case 0x0CB1u:
            vm->cpu.ip = 0x0CB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CB2u; break;
        case 0x0CB2u:
            vm->cpu.ip = 0x0CB2u;
            st = pr_vm_call_far(vm, 0x0CB7u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CB7u:
            vm->cpu.ip = 0x0CB7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x0CB9u; break;
        case 0x0CB9u:
            vm->cpu.ip = 0x0CB9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CC4u : 0x0CBBu; break;
        case 0x0CBBu:
            vm->cpu.ip = 0x0CBBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0CBEu; break;
        case 0x0CBEu:
            vm->cpu.ip = 0x0CBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            st = pr_vm_call_far(vm, 0x0CC4u, 0x00BAu, 0x148Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CC4u:
            vm->cpu.ip = 0x0CC4u;
            pc = 0x0D28u; break;
        case 0x0CC6u:
            vm->cpu.ip = 0x0CC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CC8u; break;
        case 0x0CC8u:
            vm->cpu.ip = 0x0CC8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CC9u; break;
        case 0x0CC9u:
            vm->cpu.ip = 0x0CC9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x0CCBu; break;
        case 0x0CCBu:
            vm->cpu.ip = 0x0CCBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CCCu; break;
        case 0x0CCCu:
            vm->cpu.ip = 0x0CCCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0CCEu; break;
        case 0x0CCEu:
            vm->cpu.ip = 0x0CCEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x0CD2u; break;
        case 0x0CD2u:
            vm->cpu.ip = 0x0CD2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CD3u; break;
        case 0x0CD3u:
            vm->cpu.ip = 0x0CD3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CD4u; break;
        case 0x0CD4u:
            vm->cpu.ip = 0x0CD4u;
            vm->cpu.di = (uint16_t)(0x0BD2u);
            pc = 0x0CD7u; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CD8u; break;
        case 0x0CD8u:
            vm->cpu.ip = 0x0CD8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CD9u; break;
        case 0x0CD9u:
            vm->cpu.ip = 0x0CD9u;
            st = pr_vm_call_far(vm, 0x0CDEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CDEu:
            vm->cpu.ip = 0x0CDEu;
            st = pr_vm_call_far(vm, 0x0CE3u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CE3u:
            vm->cpu.ip = 0x0CE3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CE5u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0CE8u; break;
        case 0x0CE8u:
            vm->cpu.ip = 0x0CE8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CE9u; break;
        case 0x0CE9u:
            vm->cpu.ip = 0x0CE9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDEu));
            pc = 0x0CEFu; break;
        case 0x0CEFu:
            vm->cpu.ip = 0x0CEFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CF0u; break;
        case 0x0CF0u:
            vm->cpu.ip = 0x0CF0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            vm->cpu.di = (uint16_t)(0x0BDCu);
            pc = 0x0CF4u; break;
        case 0x0CF4u:
            vm->cpu.ip = 0x0CF4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CF5u; break;
        case 0x0CF5u:
            vm->cpu.ip = 0x0CF5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CF6u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            st = pr_vm_call_far(vm, 0x0CFBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            st = pr_vm_call_far(vm, 0x0D00u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x0D03u; break;
        case 0x0D03u:
            vm->cpu.ip = 0x0D03u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D04u; break;
        case 0x0D04u:
            vm->cpu.ip = 0x0D04u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D05u; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            vm->cpu.di = (uint16_t)(0x0BF5u);
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D09u; break;
        case 0x0D09u:
            vm->cpu.ip = 0x0D09u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            st = pr_vm_call_far(vm, 0x0D0Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D0Fu:
            vm->cpu.ip = 0x0D0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D12u; break;
        case 0x0D12u:
            vm->cpu.ip = 0x0D12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0D14u; break;
        case 0x0D14u:
            vm->cpu.ip = 0x0D14u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D15u; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0D17u; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D18u; break;
        case 0x0D18u:
            vm->cpu.ip = 0x0D18u;
            st = pr_vm_call_far(vm, 0x0D1Du, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x0D1Fu; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D28u : 0x0D21u; break;
        case 0x0D21u:
            vm->cpu.ip = 0x0D21u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D24u; break;
        case 0x0D24u:
            vm->cpu.ip = 0x0D24u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0D28u; break;
        case 0x0D28u:
            vm->cpu.ip = 0x0D28u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au), (uint8_t)(0x00u));
            pc = 0x0D2Cu; break;
        case 0x0D2Cu:
            vm->cpu.ip = 0x0D2Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0D30u; break;
        case 0x0D30u:
            vm->cpu.ip = 0x0D30u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D34u; break;
        case 0x0D34u:
            vm->cpu.ip = 0x0D34u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D5Au : 0x0D36u; break;
        case 0x0D36u:
            vm->cpu.ip = 0x0D36u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DBFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D3Bu; break;
        case 0x0D3Bu:
            vm->cpu.ip = 0x0D3Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D5Au : 0x0D3Du; break;
        case 0x0D3Du:
            vm->cpu.ip = 0x0D3Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0D43u; break;
        case 0x0D43u:
            vm->cpu.ip = 0x0D43u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x0D46u; break;
        case 0x0D46u:
            vm->cpu.ip = 0x0D46u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D47u; break;
        case 0x0D47u:
            vm->cpu.ip = 0x0D47u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            vm->cpu.di = (uint16_t)(0x0BFEu);
            pc = 0x0D4Bu; break;
        case 0x0D4Bu:
            vm->cpu.ip = 0x0D4Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D4Cu; break;
        case 0x0D4Cu:
            vm->cpu.ip = 0x0D4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D4Du; break;
        case 0x0D4Du:
            vm->cpu.ip = 0x0D4Du;
            st = pr_vm_call_far(vm, 0x0D52u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D52u:
            vm->cpu.ip = 0x0D52u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0D55u; break;
        case 0x0D55u:
            vm->cpu.ip = 0x0D55u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D56u; break;
        case 0x0D56u:
            vm->cpu.ip = 0x0D56u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            st = pr_vm_call_near(vm, 0x0D5Au, 0x331Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D5Eu; break;
        case 0x0D5Eu:
            vm->cpu.ip = 0x0D5Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D63u : 0x0D60u; break;
        case 0x0D60u:
            vm->cpu.ip = 0x0D60u;
            pc = 0x0F2Cu; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0D66u; break;
        case 0x0D66u:
            vm->cpu.ip = 0x0D66u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D67u; break;
        case 0x0D67u:
            vm->cpu.ip = 0x0D67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0D6Au; break;
        case 0x0D6Au:
            vm->cpu.ip = 0x0D6Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D6Eu; break;
        case 0x0D6Eu:
            vm->cpu.ip = 0x0D6Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0D6Fu; break;
        case 0x0D6Fu:
            vm->cpu.ip = 0x0D6Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D70u; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            { uint16_t _ms = vm->cpu.ds, _mo = (uint16_t)(0x6B84u);
              uint16_t _toff = pr_vm_rd16(vm, _ms, _mo);
              uint16_t _tcs = pr_vm_rd16(vm, _ms, (uint16_t)(_mo + 2u));
              st = pr_vm_call_far_ptr(vm, 0x0D74u, _tcs, _toff);
              if (st != PR_VM_OK) return st; }
            pc = vm->cpu.ip; break;
        case 0x0D74u:
            vm->cpu.ip = 0x0D74u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D77u; break;
        case 0x0D77u:
            vm->cpu.ip = 0x0D77u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D80u : 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pc = 0x0ECDu; break;
        case 0x0D80u:
            vm->cpu.ip = 0x0D80u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0D84u; break;
        case 0x0D84u:
            vm->cpu.ip = 0x0D84u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0D89u; break;
        case 0x0D89u:
            vm->cpu.ip = 0x0D89u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D8Eu : 0x0D8Bu; break;
        case 0x0D8Bu:
            vm->cpu.ip = 0x0D8Bu;
            pc = 0x0E91u; break;
        case 0x0D8Eu:
            vm->cpu.ip = 0x0D8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x0D90u; break;
        case 0x0D90u:
            vm->cpu.ip = 0x0D90u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            st = pr_vm_call_far(vm, 0x0D96u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0D99u; break;
        case 0x0D99u:
            vm->cpu.ip = 0x0D99u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0D9Cu; break;
        case 0x0D9Cu:
            vm->cpu.ip = 0x0D9Cu;
            st = pr_vm_call_far(vm, 0x0DA1u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA1u:
            vm->cpu.ip = 0x0DA1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DA4u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0DA7u; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0DAAu; break;
        case 0x0DAAu:
            vm->cpu.ip = 0x0DAAu;
            st = pr_vm_call_far(vm, 0x0DAFu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DAFu:
            vm->cpu.ip = 0x0DAFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DB2u; break;
        case 0x0DB2u:
            vm->cpu.ip = 0x0DB2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x0DB6u; break;
        case 0x0DB6u:
            vm->cpu.ip = 0x0DB6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DBAu; break;
        case 0x0DBAu:
            vm->cpu.ip = 0x0DBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0DBDu; break;
        case 0x0DBDu:
            vm->cpu.ip = 0x0DBDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DBEu; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x0DC1u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DC2u; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x0DC5u; break;
        case 0x0DC5u:
            vm->cpu.ip = 0x0DC5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0DC9u; break;
        case 0x0DC9u:
            vm->cpu.ip = 0x0DC9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DCAu; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            st = pr_vm_call_far(vm, 0x0DCFu, 0x03DBu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DCFu:
            vm->cpu.ip = 0x0DCFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DD1u; break;
        case 0x0DD1u:
            vm->cpu.ip = 0x0DD1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DD8u : 0x0DD3u; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0DD6u; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            pc = 0x0DB6u; break;
        case 0x0DD8u:
            vm->cpu.ip = 0x0DD8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0DDBu; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0DDEu; break;
        case 0x0DDEu:
            vm->cpu.ip = 0x0DDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0DE1u; break;
        case 0x0DE1u:
            vm->cpu.ip = 0x0DE1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DE4u; break;
        case 0x0DE4u:
            vm->cpu.ip = 0x0DE4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DE5u; break;
        case 0x0DE5u:
            vm->cpu.ip = 0x0DE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0DE7u; break;
        case 0x0DE7u:
            vm->cpu.ip = 0x0DE7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DE8u; break;
        case 0x0DE8u:
            vm->cpu.ip = 0x0DE8u;
            st = pr_vm_call_far(vm, 0x0DEDu, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0DEFu; break;
        case 0x0DEFu:
            vm->cpu.ip = 0x0DEFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DF0u; break;
        case 0x0DF0u:
            vm->cpu.ip = 0x0DF0u;
            st = pr_vm_call_far(vm, 0x0DF5u, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Fu);
            pc = 0x0DFAu; break;
        case 0x0DFAu:
            vm->cpu.ip = 0x0DFAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E07u : 0x0DFCu; break;
        case 0x0DFCu:
            vm->cpu.ip = 0x0DFCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x262Au)));
            pc = 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            st = pr_vm_call_far(vm, 0x0E05u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E05u:
            vm->cpu.ip = 0x0E05u;
            pc = 0x0E1Fu; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x33u);
            pc = 0x0E09u; break;
        case 0x0E09u:
            vm->cpu.ip = 0x0E09u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E16u : 0x0E0Bu; break;
        case 0x0E0Bu:
            vm->cpu.ip = 0x0E0Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2624u)));
            pc = 0x0E0Fu; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            st = pr_vm_call_far(vm, 0x0E14u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            pc = 0x0E1Fu; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2618u)));
            pc = 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            st = pr_vm_call_far(vm, 0x0E1Fu, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E23u; break;
        case 0x0E23u:
            vm->cpu.ip = 0x0E23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0E26u; break;
        case 0x0E26u:
            vm->cpu.ip = 0x0E26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E27u; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x0E2Au; break;
        case 0x0E2Au:
            vm->cpu.ip = 0x0E2Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x0E2Eu; break;
        case 0x0E2Eu:
            vm->cpu.ip = 0x0E2Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E2Fu; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0E31u; break;
        case 0x0E31u:
            vm->cpu.ip = 0x0E31u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E32u; break;
        case 0x0E32u:
            vm->cpu.ip = 0x0E32u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x0E34u; break;
        case 0x0E34u:
            vm->cpu.ip = 0x0E34u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E35u; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            st = pr_vm_call_far(vm, 0x0E3Au, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E3Au:
            vm->cpu.ip = 0x0E3Au;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x0E3Du; break;
        case 0x0E3Du:
            vm->cpu.ip = 0x0E3Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E3Eu; break;
        case 0x0E3Eu:
            vm->cpu.ip = 0x0E3Eu;
            st = pr_vm_call_far(vm, 0x0E43u, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E43u:
            vm->cpu.ip = 0x0E43u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0E46u; break;
        case 0x0E46u:
            vm->cpu.ip = 0x0E46u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0E49u; break;
        case 0x0E49u:
            vm->cpu.ip = 0x0E49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0E4Bu; break;
        case 0x0E4Bu:
            vm->cpu.ip = 0x0E4Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Cu; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            st = pr_vm_call_far(vm, 0x0E51u, 0x03E0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E51u:
            vm->cpu.ip = 0x0E51u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0E53u; break;
        case 0x0E53u:
            vm->cpu.ip = 0x0E53u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E91u : 0x0E55u; break;
        case 0x0E55u:
            vm->cpu.ip = 0x0E55u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0E58u; break;
        case 0x0E58u:
            vm->cpu.ip = 0x0E58u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0E5Bu; break;
        case 0x0E5Bu:
            vm->cpu.ip = 0x0E5Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0E5Eu; break;
        case 0x0E5Eu:
            vm->cpu.ip = 0x0E5Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0E63u; break;
        case 0x0E63u:
            vm->cpu.ip = 0x0E63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x0E67u; break;
        case 0x0E67u:
            vm->cpu.ip = 0x0E67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E68u; break;
        case 0x0E68u:
            vm->cpu.ip = 0x0E68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E6Au; break;
        case 0x0E6Au:
            vm->cpu.ip = 0x0E6Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E6Bu; break;
        case 0x0E6Bu:
            vm->cpu.ip = 0x0E6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E6Du; break;
        case 0x0E6Du:
            vm->cpu.ip = 0x0E6Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E6Eu; break;
        case 0x0E6Eu:
            vm->cpu.ip = 0x0E6Eu;
            st = pr_vm_call_far(vm, 0x0E73u, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0E76u; break;
        case 0x0E76u:
            vm->cpu.ip = 0x0E76u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0E79u; break;
        case 0x0E79u:
            vm->cpu.ip = 0x0E79u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0E7Cu; break;
        case 0x0E7Cu:
            vm->cpu.ip = 0x0E7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0E81u; break;
        case 0x0E81u:
            vm->cpu.ip = 0x0E81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x0E85u; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E86u; break;
        case 0x0E86u:
            vm->cpu.ip = 0x0E86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E89u; break;
        case 0x0E89u:
            vm->cpu.ip = 0x0E89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0E8Bu; break;
        case 0x0E8Bu:
            vm->cpu.ip = 0x0E8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E8Cu; break;
        case 0x0E8Cu:
            vm->cpu.ip = 0x0E8Cu;
            st = pr_vm_call_far(vm, 0x0E91u, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E91u:
            vm->cpu.ip = 0x0E91u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0E94u; break;
        case 0x0E94u:
            vm->cpu.ip = 0x0E94u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            st = pr_vm_call_far(vm, 0x0E9Cu, 0x00B0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DBFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EA1u; break;
        case 0x0EA1u:
            vm->cpu.ip = 0x0EA1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EACu : 0x0EA3u; break;
        case 0x0EA3u:
            vm->cpu.ip = 0x0EA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0EA6u; break;
        case 0x0EA6u:
            vm->cpu.ip = 0x0EA6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EA7u; break;
        case 0x0EA7u:
            vm->cpu.ip = 0x0EA7u;
            st = pr_vm_call_far(vm, 0x0EACu, 0x00BAu, 0x148Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EACu:
            vm->cpu.ip = 0x0EACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0EAFu; break;
        case 0x0EAFu:
            vm->cpu.ip = 0x0EAFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EB2u; break;
        case 0x0EB2u:
            vm->cpu.ip = 0x0EB2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x0EB5u; break;
        case 0x0EB5u:
            vm->cpu.ip = 0x0EB5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0EB7u; break;
        case 0x0EB7u:
            vm->cpu.ip = 0x0EB7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0EB9u; break;
        case 0x0EB9u:
            vm->cpu.ip = 0x0EB9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0EBBu; break;
        case 0x0EBBu:
            vm->cpu.ip = 0x0EBBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0EBDu; break;
        case 0x0EBDu:
            vm->cpu.ip = 0x0EBDu;
            { uint16_t _ms = vm->cpu.ds, _mo = (uint16_t)(vm->cpu.di + 0x6B84u);
              uint16_t _toff = pr_vm_rd16(vm, _ms, _mo);
              uint16_t _tcs = pr_vm_rd16(vm, _ms, (uint16_t)(_mo + 2u));
              st = pr_vm_call_far_ptr(vm, 0x0EC1u, _tcs, _toff);
              if (st != PR_VM_OK) return st; }
            pc = vm->cpu.ip; break;
        case 0x0EC1u:
            vm->cpu.ip = 0x0EC1u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Bu), (uint8_t)(0x00u));
            pc = 0x0EC6u; break;
        case 0x0EC6u:
            vm->cpu.ip = 0x0EC6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x00u));
            pc = 0x0ECBu; break;
        case 0x0ECBu:
            vm->cpu.ip = 0x0ECBu;
            pc = 0x0F29u; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0ED2u; break;
        case 0x0ED2u:
            vm->cpu.ip = 0x0ED2u;
            pc = pr_cc_e(&vm->cpu) ? 0x0EDAu : 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0ED8u; break;
        case 0x0ED8u:
            vm->cpu.ip = 0x0ED8u;
            pc = 0x0F29u; break;
        case 0x0EDAu:
            vm->cpu.ip = 0x0EDAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EDEu; break;
        case 0x0EDEu:
            vm->cpu.ip = 0x0EDEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F01u : 0x0EE0u; break;
        case 0x0EE0u:
            vm->cpu.ip = 0x0EE0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x0EE3u; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EE4u; break;
        case 0x0EE4u:
            vm->cpu.ip = 0x0EE4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EE5u; break;
        case 0x0EE5u:
            vm->cpu.ip = 0x0EE5u;
            vm->cpu.di = (uint16_t)(0x0C04u);
            pc = 0x0EE8u; break;
        case 0x0EE8u:
            vm->cpu.ip = 0x0EE8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EE9u; break;
        case 0x0EE9u:
            vm->cpu.ip = 0x0EE9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EEAu; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            st = pr_vm_call_far(vm, 0x0EEFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EEFu:
            vm->cpu.ip = 0x0EEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0EF1u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EF2u; break;
        case 0x0EF2u:
            vm->cpu.ip = 0x0EF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0EF4u; break;
        case 0x0EF4u:
            vm->cpu.ip = 0x0EF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EF5u; break;
        case 0x0EF5u:
            vm->cpu.ip = 0x0EF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0EF7u; break;
        case 0x0EF7u:
            vm->cpu.ip = 0x0EF7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EF8u; break;
        case 0x0EF8u:
            vm->cpu.ip = 0x0EF8u;
            st = pr_vm_call_far(vm, 0x0EFDu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EFDu:
            vm->cpu.ip = 0x0EFDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x0EFFu; break;
        case 0x0EFFu:
            vm->cpu.ip = 0x0EFFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F29u : 0x0F01u; break;
        case 0x0F01u:
            vm->cpu.ip = 0x0F01u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x0F04u; break;
        case 0x0F04u:
            vm->cpu.ip = 0x0F04u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F05u; break;
        case 0x0F05u:
            vm->cpu.ip = 0x0F05u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F06u; break;
        case 0x0F06u:
            vm->cpu.ip = 0x0F06u;
            vm->cpu.di = (uint16_t)(0x0C12u);
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F0Au; break;
        case 0x0F0Au:
            vm->cpu.ip = 0x0F0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            st = pr_vm_call_far(vm, 0x0F10u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F10u:
            vm->cpu.ip = 0x0F10u;
            st = pr_vm_call_far(vm, 0x0F15u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F15u:
            vm->cpu.ip = 0x0F15u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DBFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F1Au; break;
        case 0x0F1Au:
            vm->cpu.ip = 0x0F1Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F25u : 0x0F1Cu; break;
        case 0x0F1Cu:
            vm->cpu.ip = 0x0F1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0F1Fu; break;
        case 0x0F1Fu:
            vm->cpu.ip = 0x0F1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F20u; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            st = pr_vm_call_far(vm, 0x0F25u, 0x00BAu, 0x148Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0F29u; break;
        case 0x0F29u:
            vm->cpu.ip = 0x0F29u;
            pc = 0x0D5Au; break;
        case 0x0F2Cu:
            vm->cpu.ip = 0x0F2Cu;
            st = pr_vm_call_far(vm, 0x0F31u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F31u:
            vm->cpu.ip = 0x0F31u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0F36u; break;
        case 0x0F36u:
            vm->cpu.ip = 0x0F36u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F49u : 0x0F38u; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F3Au; break;
        case 0x0F3Au:
            vm->cpu.ip = 0x0F3Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F3Bu; break;
        case 0x0F3Bu:
            vm->cpu.ip = 0x0F3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x0F3Du; break;
        case 0x0F3Du:
            vm->cpu.ip = 0x0F3Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F3Eu; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F41u; break;
        case 0x0F41u:
            vm->cpu.ip = 0x0F41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F44u; break;
        case 0x0F44u:
            vm->cpu.ip = 0x0F44u;
            st = pr_vm_call_far(vm, 0x0F49u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F49u:
            vm->cpu.ip = 0x0F49u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0F4Bu; break;
        case 0x0F4Bu:
            vm->cpu.ip = 0x0F4Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0F4Cu; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_0c20(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_0c20(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
