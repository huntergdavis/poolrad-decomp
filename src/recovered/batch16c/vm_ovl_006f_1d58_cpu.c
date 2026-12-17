#include "poolrad/batch16c_vm.h"

/* OVL_006F_1D58: canonical_seg=0x006F entry=0x1D58 reachable_end=0x22B7 (1375 code B, 1405 bound B) */
pr_vm_status pr_vm_body_ovl_006f_1d58(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1D58u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1D58u:
            vm->cpu.ip = 0x1D58u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1D59u; break;
        case 0x1D59u:
            vm->cpu.ip = 0x1D59u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1D5Bu; break;
        case 0x1D5Bu:
            vm->cpu.ip = 0x1D5Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x04FEu));
            pc = 0x1D5Fu; break;
        case 0x1D5Fu:
            vm->cpu.ip = 0x1D5Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF2u));
            pc = 0x1D63u; break;
        case 0x1D63u:
            vm->cpu.ip = 0x1D63u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D64u; break;
        case 0x1D64u:
            vm->cpu.ip = 0x1D64u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D65u; break;
        case 0x1D65u:
            vm->cpu.ip = 0x1D65u;
            vm->cpu.di = (uint16_t)(0x1CC5u);
            pc = 0x1D68u; break;
        case 0x1D68u:
            vm->cpu.ip = 0x1D68u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D69u; break;
        case 0x1D69u:
            vm->cpu.ip = 0x1D69u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D6Au; break;
        case 0x1D6Au:
            vm->cpu.ip = 0x1D6Au;
            st = pr_vm_call_far(vm, 0x1D6Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D6Fu:
            vm->cpu.ip = 0x1D6Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDDEu));
            pc = 0x1D73u; break;
        case 0x1D73u:
            vm->cpu.ip = 0x1D73u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D74u; break;
        case 0x1D74u:
            vm->cpu.ip = 0x1D74u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D75u; break;
        case 0x1D75u:
            vm->cpu.ip = 0x1D75u;
            vm->cpu.di = (uint16_t)(0x1CD7u);
            pc = 0x1D78u; break;
        case 0x1D78u:
            vm->cpu.ip = 0x1D78u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D79u; break;
        case 0x1D79u:
            vm->cpu.ip = 0x1D79u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D7Au; break;
        case 0x1D7Au:
            vm->cpu.ip = 0x1D7Au;
            st = pr_vm_call_far(vm, 0x1D7Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1D81u; break;
        case 0x1D81u:
            vm->cpu.ip = 0x1D81u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D82u; break;
        case 0x1D82u:
            vm->cpu.ip = 0x1D82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1D84u; break;
        case 0x1D84u:
            vm->cpu.ip = 0x1D84u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D85u; break;
        case 0x1D85u:
            vm->cpu.ip = 0x1D85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1D87u; break;
        case 0x1D87u:
            vm->cpu.ip = 0x1D87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D88u; break;
        case 0x1D88u:
            vm->cpu.ip = 0x1D88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D8Au; break;
        case 0x1D8Au:
            vm->cpu.ip = 0x1D8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D8Bu; break;
        case 0x1D8Bu:
            vm->cpu.ip = 0x1D8Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x1D90u; break;
        case 0x1D90u:
            vm->cpu.ip = 0x1D90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D92u; break;
        case 0x1D92u:
            vm->cpu.ip = 0x1D92u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D95u : 0x1D94u; break;
        case 0x1D94u:
            vm->cpu.ip = 0x1D94u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1D95u; break;
        case 0x1D95u:
            vm->cpu.ip = 0x1D95u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D96u; break;
        case 0x1D96u:
            vm->cpu.ip = 0x1D96u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE07u));
            pc = 0x1D9Au; break;
        case 0x1D9Au:
            vm->cpu.ip = 0x1D9Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D9Bu; break;
        case 0x1D9Bu:
            vm->cpu.ip = 0x1D9Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D9Cu; break;
        case 0x1D9Cu:
            vm->cpu.ip = 0x1D9Cu;
            st = pr_vm_call_far(vm, 0x1DA1u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DA1u:
            vm->cpu.ip = 0x1DA1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE06u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DA5u; break;
        case 0x1DA5u:
            vm->cpu.ip = 0x1DA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE06u))));
            pc = 0x1DA9u; break;
        case 0x1DA9u:
            vm->cpu.ip = 0x1DA9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DAAu; break;
        case 0x1DAAu:
            vm->cpu.ip = 0x1DAAu;
            vm->cpu.di = (uint16_t)(0x1CEBu);
            pc = 0x1DADu; break;
        case 0x1DADu:
            vm->cpu.ip = 0x1DADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DAEu; break;
        case 0x1DAEu:
            vm->cpu.ip = 0x1DAEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DAFu; break;
        case 0x1DAFu:
            vm->cpu.ip = 0x1DAFu;
            st = pr_vm_call_far(vm, 0x1DB4u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DB4u:
            vm->cpu.ip = 0x1DB4u;
            pc = pr_cc_e(&vm->cpu) ? 0x1D5Fu : 0x1DB6u; break;
        case 0x1DB6u:
            vm->cpu.ip = 0x1DB6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE06u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1DBBu; break;
        case 0x1DBBu:
            vm->cpu.ip = 0x1DBBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DC0u : 0x1DBDu; break;
        case 0x1DBDu:
            vm->cpu.ip = 0x1DBDu;
            pc = 0x22B3u; break;
        case 0x1DC0u:
            vm->cpu.ip = 0x1DC0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DC1u; break;
        case 0x1DC1u:
            vm->cpu.ip = 0x1DC1u;
            st = pr_vm_call_near(vm, 0x1DC4u, 0x02AEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DC4u:
            vm->cpu.ip = 0x1DC4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1DC8u; break;
        case 0x1DC8u:
            vm->cpu.ip = 0x1DC8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DC9u; break;
        case 0x1DC9u:
            vm->cpu.ip = 0x1DC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DCAu; break;
        case 0x1DCAu:
            vm->cpu.ip = 0x1DCAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD04u));
            pc = 0x1DCEu; break;
        case 0x1DCEu:
            vm->cpu.ip = 0x1DCEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DCFu; break;
        case 0x1DCFu:
            vm->cpu.ip = 0x1DCFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DD0u; break;
        case 0x1DD0u:
            vm->cpu.ip = 0x1DD0u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x1DD3u; break;
        case 0x1DD3u:
            vm->cpu.ip = 0x1DD3u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1DD4u; break;
        case 0x1DD4u:
            vm->cpu.ip = 0x1DD4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DD5u; break;
        case 0x1DD5u:
            vm->cpu.ip = 0x1DD5u;
            st = pr_vm_call_far(vm, 0x1DDAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            vm->cpu.di = (uint16_t)(0x1D0Bu);
            pc = 0x1DDDu; break;
        case 0x1DDDu:
            vm->cpu.ip = 0x1DDDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DDEu; break;
        case 0x1DDEu:
            vm->cpu.ip = 0x1DDEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DDFu; break;
        case 0x1DDFu:
            vm->cpu.ip = 0x1DDFu;
            st = pr_vm_call_far(vm, 0x1DE4u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DE4u:
            vm->cpu.ip = 0x1DE4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC04u));
            pc = 0x1DE8u; break;
        case 0x1DE8u:
            vm->cpu.ip = 0x1DE8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DE9u; break;
        case 0x1DE9u:
            vm->cpu.ip = 0x1DE9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DEAu; break;
        case 0x1DEAu:
            vm->cpu.ip = 0x1DEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE06u))));
            pc = 0x1DEEu; break;
        case 0x1DEEu:
            vm->cpu.ip = 0x1DEEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DEFu; break;
        case 0x1DEFu:
            vm->cpu.ip = 0x1DEFu;
            st = pr_vm_call_far(vm, 0x1DF4u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DF4u:
            vm->cpu.ip = 0x1DF4u;
            st = pr_vm_call_far(vm, 0x1DF9u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DF9u:
            vm->cpu.ip = 0x1DF9u;
            vm->cpu.di = (uint16_t)(0x1D12u);
            pc = 0x1DFCu; break;
        case 0x1DFCu:
            vm->cpu.ip = 0x1DFCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DFDu; break;
        case 0x1DFDu:
            vm->cpu.ip = 0x1DFDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DFEu; break;
        case 0x1DFEu:
            vm->cpu.ip = 0x1DFEu;
            st = pr_vm_call_far(vm, 0x1E03u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E03u:
            vm->cpu.ip = 0x1E03u;
            st = pr_vm_call_far(vm, 0x1E08u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1E0Cu; break;
        case 0x1E0Cu:
            vm->cpu.ip = 0x1E0Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E0Du; break;
        case 0x1E0Du:
            vm->cpu.ip = 0x1E0Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E0Eu; break;
        case 0x1E0Eu:
            vm->cpu.ip = 0x1E0Eu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1E11u; break;
        case 0x1E11u:
            vm->cpu.ip = 0x1E11u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E12u; break;
        case 0x1E12u:
            vm->cpu.ip = 0x1E12u;
            st = pr_vm_call_far(vm, 0x1E17u, 0x0AF8u, 0x1419u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E17u:
            vm->cpu.ip = 0x1E17u;
            st = pr_vm_call_far(vm, 0x1E1Cu, 0x0AF8u, 0x04A2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E1Cu:
            vm->cpu.ip = 0x1E1Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE04u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E20u; break;
        case 0x1E20u:
            vm->cpu.ip = 0x1E20u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE04u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1E25u; break;
        case 0x1E25u:
            vm->cpu.ip = 0x1E25u;
            pc = pr_cc_e(&vm->cpu) ? 0x1E5Du : 0x1E27u; break;
        case 0x1E27u:
            vm->cpu.ip = 0x1E27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1E29u; break;
        case 0x1E29u:
            vm->cpu.ip = 0x1E29u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E2Au; break;
        case 0x1E2Au:
            vm->cpu.ip = 0x1E2Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC04u));
            pc = 0x1E2Eu; break;
        case 0x1E2Eu:
            vm->cpu.ip = 0x1E2Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E2Fu; break;
        case 0x1E2Fu:
            vm->cpu.ip = 0x1E2Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E30u; break;
        case 0x1E30u:
            vm->cpu.ip = 0x1E30u;
            vm->cpu.di = (uint16_t)(0x1D17u);
            pc = 0x1E33u; break;
        case 0x1E33u:
            vm->cpu.ip = 0x1E33u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E34u; break;
        case 0x1E34u:
            vm->cpu.ip = 0x1E34u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E35u; break;
        case 0x1E35u:
            vm->cpu.ip = 0x1E35u;
            st = pr_vm_call_far(vm, 0x1E3Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E3Au:
            vm->cpu.ip = 0x1E3Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD04u));
            pc = 0x1E3Eu; break;
        case 0x1E3Eu:
            vm->cpu.ip = 0x1E3Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E3Fu; break;
        case 0x1E3Fu:
            vm->cpu.ip = 0x1E3Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E40u; break;
        case 0x1E40u:
            vm->cpu.ip = 0x1E40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x537Bu))));
            pc = 0x1E43u; break;
        case 0x1E43u:
            vm->cpu.ip = 0x1E43u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E44u; break;
        case 0x1E44u:
            vm->cpu.ip = 0x1E44u;
            st = pr_vm_call_far(vm, 0x1E49u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E49u:
            vm->cpu.ip = 0x1E49u;
            st = pr_vm_call_far(vm, 0x1E4Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E4Eu:
            vm->cpu.ip = 0x1E4Eu;
            vm->cpu.di = (uint16_t)(0x1D29u);
            pc = 0x1E51u; break;
        case 0x1E51u:
            vm->cpu.ip = 0x1E51u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E52u; break;
        case 0x1E52u:
            vm->cpu.ip = 0x1E52u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E53u; break;
        case 0x1E53u:
            vm->cpu.ip = 0x1E53u;
            st = pr_vm_call_far(vm, 0x1E58u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E58u:
            vm->cpu.ip = 0x1E58u;
            st = pr_vm_call_far(vm, 0x1E5Du, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E5Du:
            vm->cpu.ip = 0x1E5Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE04u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1E62u; break;
        case 0x1E62u:
            vm->cpu.ip = 0x1E62u;
            pc = pr_cc_e(&vm->cpu) ? 0x1E67u : 0x1E64u; break;
        case 0x1E64u:
            vm->cpu.ip = 0x1E64u;
            pc = 0x1DC4u; break;
        case 0x1E67u:
            vm->cpu.ip = 0x1E67u;
            st = pr_vm_call_far(vm, 0x1E6Cu, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E6Cu:
            vm->cpu.ip = 0x1E6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E6Eu; break;
        case 0x1E6Eu:
            vm->cpu.ip = 0x1E6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E6Fu; break;
        case 0x1E6Fu:
            vm->cpu.ip = 0x1E6Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x1E71u; break;
        case 0x1E71u:
            vm->cpu.ip = 0x1E71u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E72u; break;
        case 0x1E72u:
            vm->cpu.ip = 0x1E72u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1E74u; break;
        case 0x1E74u:
            vm->cpu.ip = 0x1E74u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E75u; break;
        case 0x1E75u:
            vm->cpu.ip = 0x1E75u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDEFu));
            pc = 0x1E79u; break;
        case 0x1E79u:
            vm->cpu.ip = 0x1E79u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E7Au; break;
        case 0x1E7Au:
            vm->cpu.ip = 0x1E7Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E7Bu; break;
        case 0x1E7Bu:
            vm->cpu.ip = 0x1E7Bu;
            vm->cpu.di = (uint16_t)(0x1D2Bu);
            pc = 0x1E7Eu; break;
        case 0x1E7Eu:
            vm->cpu.ip = 0x1E7Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E7Fu; break;
        case 0x1E7Fu:
            vm->cpu.ip = 0x1E7Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E80u; break;
        case 0x1E80u:
            vm->cpu.ip = 0x1E80u;
            st = pr_vm_call_far(vm, 0x1E85u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E85u:
            vm->cpu.ip = 0x1E85u;
            st = pr_vm_call_far(vm, 0x1E8Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E8Au:
            vm->cpu.ip = 0x1E8Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u), (uint8_t)(0x01u));
            pc = 0x1E8Fu; break;
        case 0x1E8Fu:
            vm->cpu.ip = 0x1E8Fu;
            pc = 0x1E95u; break;
        case 0x1E91u:
            vm->cpu.ip = 0x1E91u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE37u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1E95u; break;
        case 0x1E95u:
            vm->cpu.ip = 0x1E95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1E99u; break;
        case 0x1E99u:
            vm->cpu.ip = 0x1E99u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E9Bu; break;
        case 0x1E9Bu:
            vm->cpu.ip = 0x1E9Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E9Du; break;
        case 0x1E9Du:
            vm->cpu.ip = 0x1E9Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1E9Fu; break;
        case 0x1E9Fu:
            vm->cpu.ip = 0x1E9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1EA1u; break;
        case 0x1EA1u:
            vm->cpu.ip = 0x1EA1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AAEu)));
            pc = 0x1EA5u; break;
        case 0x1EA5u:
            vm->cpu.ip = 0x1EA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1EA9u; break;
        case 0x1EA9u:
            vm->cpu.ip = 0x1EA9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1EABu; break;
        case 0x1EABu:
            vm->cpu.ip = 0x1EABu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x4AF9u));
            pc = 0x1EAEu; break;
        case 0x1EAEu:
            vm->cpu.ip = 0x1EAEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1EB0u; break;
        case 0x1EB0u:
            vm->cpu.ip = 0x1EB0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1EB4u; break;
        case 0x1EB4u:
            vm->cpu.ip = 0x1EB4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1EB6u; break;
        case 0x1EB6u:
            vm->cpu.ip = 0x1EB6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6E00u), (uint16_t)(vm->cpu.dx));
            pc = 0x1EBBu; break;
        case 0x1EBBu:
            vm->cpu.ip = 0x1EBBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1EBFu; break;
        case 0x1EBFu:
            vm->cpu.ip = 0x1EBFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1EC1u; break;
        case 0x1EC1u:
            vm->cpu.ip = 0x1EC1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1EC3u; break;
        case 0x1EC3u:
            vm->cpu.ip = 0x1EC3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1EC5u; break;
        case 0x1EC5u:
            vm->cpu.ip = 0x1EC5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1EC7u; break;
        case 0x1EC7u:
            vm->cpu.ip = 0x1EC7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AB0u)));
            pc = 0x1ECBu; break;
        case 0x1ECBu:
            vm->cpu.ip = 0x1ECBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1ECFu; break;
        case 0x1ECFu:
            vm->cpu.ip = 0x1ECFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1ED1u; break;
        case 0x1ED1u:
            vm->cpu.ip = 0x1ED1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x4AFCu));
            pc = 0x1ED4u; break;
        case 0x1ED4u:
            vm->cpu.ip = 0x1ED4u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1ED6u; break;
        case 0x1ED6u:
            vm->cpu.ip = 0x1ED6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1EDAu; break;
        case 0x1EDAu:
            vm->cpu.ip = 0x1EDAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1EDCu; break;
        case 0x1EDCu:
            vm->cpu.ip = 0x1EDCu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6E00u), (uint16_t)(vm->cpu.dx));
            pc = 0x1EE1u; break;
        case 0x1EE1u:
            vm->cpu.ip = 0x1EE1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE37u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x1EE6u; break;
        case 0x1EE6u:
            vm->cpu.ip = 0x1EE6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E91u : 0x1EE8u; break;
        case 0x1EE8u:
            vm->cpu.ip = 0x1EE8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49E2u))));
            pc = 0x1EEBu; break;
        case 0x1EEBu:
            vm->cpu.ip = 0x1EEBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1EEDu; break;
        case 0x1EEDu:
            vm->cpu.ip = 0x1EEDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1EF1u; break;
        case 0x1EF1u:
            vm->cpu.ip = 0x1EF1u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01F8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1EF6u; break;
        case 0x1EF6u:
            vm->cpu.ip = 0x1EF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49F5u))));
            pc = 0x1EF9u; break;
        case 0x1EF9u:
            vm->cpu.ip = 0x1EF9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1EFBu; break;
        case 0x1EFBu:
            vm->cpu.ip = 0x1EFBu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1EFDu; break;
        case 0x1EFDu:
            vm->cpu.ip = 0x1EFDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49F6u))));
            pc = 0x1F00u; break;
        case 0x1F00u:
            vm->cpu.ip = 0x1F00u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F02u; break;
        case 0x1F02u:
            vm->cpu.ip = 0x1F02u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1F04u; break;
        case 0x1F04u:
            vm->cpu.ip = 0x1F04u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1F06u; break;
        case 0x1F06u:
            vm->cpu.ip = 0x1F06u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1F0Au; break;
        case 0x1F0Au:
            vm->cpu.ip = 0x1F0Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01FEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1F0Fu; break;
        case 0x1F0Fu:
            vm->cpu.ip = 0x1F0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x1F12u; break;
        case 0x1F12u:
            vm->cpu.ip = 0x1F12u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F14u; break;
        case 0x1F14u:
            vm->cpu.ip = 0x1F14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1F18u; break;
        case 0x1F18u:
            vm->cpu.ip = 0x1F18u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0624u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F1Du; break;
        case 0x1F1Du:
            vm->cpu.ip = 0x1F1Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1F21u; break;
        case 0x1F21u:
            vm->cpu.ip = 0x1F21u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F22u; break;
        case 0x1F22u:
            vm->cpu.ip = 0x1F22u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F23u; break;
        case 0x1F23u:
            vm->cpu.ip = 0x1F23u;
            vm->cpu.di = (uint16_t)(0x5376u);
            pc = 0x1F26u; break;
        case 0x1F26u:
            vm->cpu.ip = 0x1F26u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1F27u; break;
        case 0x1F27u:
            vm->cpu.ip = 0x1F27u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F28u; break;
        case 0x1F28u:
            vm->cpu.ip = 0x1F28u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1F2Bu; break;
        case 0x1F2Bu:
            vm->cpu.ip = 0x1F2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F2Cu; break;
        case 0x1F2Cu:
            vm->cpu.ip = 0x1F2Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1F2Eu; break;
        case 0x1F2Eu:
            vm->cpu.ip = 0x1F2Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F2Fu; break;
        case 0x1F2Fu:
            vm->cpu.ip = 0x1F2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F30u; break;
        case 0x1F30u:
            vm->cpu.ip = 0x1F30u;
            st = pr_vm_call_far(vm, 0x1F35u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F35u:
            vm->cpu.ip = 0x1F35u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1F39u; break;
        case 0x1F39u:
            vm->cpu.ip = 0x1F39u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F3Au; break;
        case 0x1F3Au:
            vm->cpu.ip = 0x1F3Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F3Bu; break;
        case 0x1F3Bu:
            vm->cpu.ip = 0x1F3Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1F3Fu; break;
        case 0x1F3Fu:
            vm->cpu.ip = 0x1F3Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1F40u; break;
        case 0x1F40u:
            vm->cpu.ip = 0x1F40u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F41u; break;
        case 0x1F41u:
            vm->cpu.ip = 0x1F41u;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x1F44u; break;
        case 0x1F44u:
            vm->cpu.ip = 0x1F44u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F45u; break;
        case 0x1F45u:
            vm->cpu.ip = 0x1F45u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1F47u; break;
        case 0x1F47u:
            vm->cpu.ip = 0x1F47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F48u; break;
        case 0x1F48u:
            vm->cpu.ip = 0x1F48u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F49u; break;
        case 0x1F49u:
            vm->cpu.ip = 0x1F49u;
            st = pr_vm_call_far(vm, 0x1F4Eu, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F4Eu:
            vm->cpu.ip = 0x1F4Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1F52u; break;
        case 0x1F52u:
            vm->cpu.ip = 0x1F52u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F53u; break;
        case 0x1F53u:
            vm->cpu.ip = 0x1F53u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F54u; break;
        case 0x1F54u:
            vm->cpu.ip = 0x1F54u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1F58u; break;
        case 0x1F58u:
            vm->cpu.ip = 0x1F58u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1F59u; break;
        case 0x1F59u:
            vm->cpu.ip = 0x1F59u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F5Au; break;
        case 0x1F5Au:
            vm->cpu.ip = 0x1F5Au;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x1F5Du; break;
        case 0x1F5Du:
            vm->cpu.ip = 0x1F5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F5Eu; break;
        case 0x1F5Eu:
            vm->cpu.ip = 0x1F5Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1F60u; break;
        case 0x1F60u:
            vm->cpu.ip = 0x1F60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F61u; break;
        case 0x1F61u:
            vm->cpu.ip = 0x1F61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F62u; break;
        case 0x1F62u:
            vm->cpu.ip = 0x1F62u;
            st = pr_vm_call_far(vm, 0x1F67u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F67u:
            vm->cpu.ip = 0x1F67u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1F6Bu; break;
        case 0x1F6Bu:
            vm->cpu.ip = 0x1F6Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F6Cu; break;
        case 0x1F6Cu:
            vm->cpu.ip = 0x1F6Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F6Du; break;
        case 0x1F6Du:
            vm->cpu.ip = 0x1F6Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DAu)));
            pc = 0x1F71u; break;
        case 0x1F71u:
            vm->cpu.ip = 0x1F71u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1F72u; break;
        case 0x1F72u:
            vm->cpu.ip = 0x1F72u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F73u; break;
        case 0x1F73u:
            vm->cpu.ip = 0x1F73u;
            vm->cpu.ax = (uint16_t)(0x0400u);
            pc = 0x1F76u; break;
        case 0x1F76u:
            vm->cpu.ip = 0x1F76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F77u; break;
        case 0x1F77u:
            vm->cpu.ip = 0x1F77u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1F79u; break;
        case 0x1F79u:
            vm->cpu.ip = 0x1F79u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F7Au; break;
        case 0x1F7Au:
            vm->cpu.ip = 0x1F7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F7Bu; break;
        case 0x1F7Bu:
            vm->cpu.ip = 0x1F7Bu;
            st = pr_vm_call_far(vm, 0x1F80u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F80u:
            vm->cpu.ip = 0x1F80u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1F84u; break;
        case 0x1F84u:
            vm->cpu.ip = 0x1F84u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F85u; break;
        case 0x1F85u:
            vm->cpu.ip = 0x1F85u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F86u; break;
        case 0x1F86u:
            vm->cpu.ip = 0x1F86u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DEu)));
            pc = 0x1F8Au; break;
        case 0x1F8Au:
            vm->cpu.ip = 0x1F8Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1F8Bu; break;
        case 0x1F8Bu:
            vm->cpu.ip = 0x1F8Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F8Cu; break;
        case 0x1F8Cu:
            vm->cpu.ip = 0x1F8Cu;
            vm->cpu.ax = (uint16_t)(0x1E00u);
            pc = 0x1F8Fu; break;
        case 0x1F8Fu:
            vm->cpu.ip = 0x1F8Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F90u; break;
        case 0x1F90u:
            vm->cpu.ip = 0x1F90u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1F92u; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F93u; break;
        case 0x1F93u:
            vm->cpu.ip = 0x1F93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F94u; break;
        case 0x1F94u:
            vm->cpu.ip = 0x1F94u;
            st = pr_vm_call_far(vm, 0x1F99u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F99u:
            vm->cpu.ip = 0x1F99u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1F9Du; break;
        case 0x1F9Du:
            vm->cpu.ip = 0x1F9Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F9Eu; break;
        case 0x1F9Eu:
            vm->cpu.ip = 0x1F9Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F9Fu; break;
        case 0x1F9Fu:
            vm->cpu.ip = 0x1F9Fu;
            vm->cpu.di = (uint16_t)(0x6AADu);
            pc = 0x1FA2u; break;
        case 0x1FA2u:
            vm->cpu.ip = 0x1FA2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1FA3u; break;
        case 0x1FA3u:
            vm->cpu.ip = 0x1FA3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FA4u; break;
        case 0x1FA4u:
            vm->cpu.ip = 0x1FA4u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x1FA7u; break;
        case 0x1FA7u:
            vm->cpu.ip = 0x1FA7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FA8u; break;
        case 0x1FA8u:
            vm->cpu.ip = 0x1FA8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1FAAu; break;
        case 0x1FAAu:
            vm->cpu.ip = 0x1FAAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FABu; break;
        case 0x1FABu:
            vm->cpu.ip = 0x1FABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FACu; break;
        case 0x1FACu:
            vm->cpu.ip = 0x1FACu;
            st = pr_vm_call_far(vm, 0x1FB1u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FB1u:
            vm->cpu.ip = 0x1FB1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1FB5u; break;
        case 0x1FB5u:
            vm->cpu.ip = 0x1FB5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FB6u; break;
        case 0x1FB6u:
            vm->cpu.ip = 0x1FB6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FB7u; break;
        case 0x1FB7u:
            vm->cpu.ip = 0x1FB7u;
            vm->cpu.di = (uint16_t)(0x49FAu);
            pc = 0x1FBAu; break;
        case 0x1FBAu:
            vm->cpu.ip = 0x1FBAu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1FBBu; break;
        case 0x1FBBu:
            vm->cpu.ip = 0x1FBBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FBCu; break;
        case 0x1FBCu:
            vm->cpu.ip = 0x1FBCu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1FBFu; break;
        case 0x1FBFu:
            vm->cpu.ip = 0x1FBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FC0u; break;
        case 0x1FC0u:
            vm->cpu.ip = 0x1FC0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1FC2u; break;
        case 0x1FC2u:
            vm->cpu.ip = 0x1FC2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FC3u; break;
        case 0x1FC3u:
            vm->cpu.ip = 0x1FC3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FC4u; break;
        case 0x1FC4u:
            vm->cpu.ip = 0x1FC4u;
            st = pr_vm_call_far(vm, 0x1FC9u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FC9u:
            vm->cpu.ip = 0x1FC9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1FCDu; break;
        case 0x1FCDu:
            vm->cpu.ip = 0x1FCDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FCEu; break;
        case 0x1FCEu:
            vm->cpu.ip = 0x1FCEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FCFu; break;
        case 0x1FCFu:
            vm->cpu.ip = 0x1FCFu;
            vm->cpu.di = (uint16_t)(0x49F3u);
            pc = 0x1FD2u; break;
        case 0x1FD2u:
            vm->cpu.ip = 0x1FD2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1FD3u; break;
        case 0x1FD3u:
            vm->cpu.ip = 0x1FD3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FD4u; break;
        case 0x1FD4u:
            vm->cpu.ip = 0x1FD4u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1FD7u; break;
        case 0x1FD7u:
            vm->cpu.ip = 0x1FD7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FD8u; break;
        case 0x1FD8u:
            vm->cpu.ip = 0x1FD8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1FDAu; break;
        case 0x1FDAu:
            vm->cpu.ip = 0x1FDAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FDBu; break;
        case 0x1FDBu:
            vm->cpu.ip = 0x1FDBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FDCu; break;
        case 0x1FDCu:
            vm->cpu.ip = 0x1FDCu;
            st = pr_vm_call_far(vm, 0x1FE1u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FE1u:
            vm->cpu.ip = 0x1FE1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u), (uint8_t)(0x00u));
            pc = 0x1FE6u; break;
        case 0x1FE6u:
            vm->cpu.ip = 0x1FE6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1FE9u; break;
        case 0x1FE9u:
            vm->cpu.ip = 0x1FE9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1FEDu; break;
        case 0x1FEDu:
            vm->cpu.ip = 0x1FEDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u), (uint16_t)(vm->cpu.ax));
            pc = 0x1FF1u; break;
        case 0x1FF1u:
            vm->cpu.ip = 0x1FF1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u), (uint16_t)(vm->cpu.dx));
            pc = 0x1FF5u; break;
        case 0x1FF5u:
            vm->cpu.ip = 0x1FF5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x1FF9u; break;
        case 0x1FF9u:
            vm->cpu.ip = 0x1FF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u))));
            pc = 0x1FFDu; break;
        case 0x1FFDu:
            vm->cpu.ip = 0x1FFDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2002u : 0x1FFFu; break;
        case 0x1FFFu:
            vm->cpu.ip = 0x1FFFu;
            pc = 0x2087u; break;
        case 0x2002u:
            vm->cpu.ip = 0x2002u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE37u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2006u; break;
        case 0x2006u:
            vm->cpu.ip = 0x2006u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x200Au; break;
        case 0x200Au:
            vm->cpu.ip = 0x200Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x200Cu; break;
        case 0x200Cu:
            vm->cpu.ip = 0x200Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x200Eu; break;
        case 0x200Eu:
            vm->cpu.ip = 0x200Eu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x200Fu; break;
        case 0x200Fu:
            vm->cpu.ip = 0x200Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2010u; break;
        case 0x2010u:
            vm->cpu.ip = 0x2010u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2012u; break;
        case 0x2012u:
            vm->cpu.ip = 0x2012u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2013u; break;
        case 0x2013u:
            vm->cpu.ip = 0x2013u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x2017u; break;
        case 0x2017u:
            vm->cpu.ip = 0x2017u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2018u; break;
        case 0x2018u:
            vm->cpu.ip = 0x2018u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2019u; break;
        case 0x2019u:
            vm->cpu.ip = 0x2019u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x201Cu; break;
        case 0x201Cu:
            vm->cpu.ip = 0x201Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x201Du; break;
        case 0x201Du:
            vm->cpu.ip = 0x201Du;
            st = pr_vm_call_far(vm, 0x2022u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2022u:
            vm->cpu.ip = 0x2022u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC04u));
            pc = 0x2026u; break;
        case 0x2026u:
            vm->cpu.ip = 0x2026u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2027u; break;
        case 0x2027u:
            vm->cpu.ip = 0x2027u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2028u; break;
        case 0x2028u:
            vm->cpu.ip = 0x2028u;
            vm->cpu.di = (uint16_t)(0x1D40u);
            pc = 0x202Bu; break;
        case 0x202Bu:
            vm->cpu.ip = 0x202Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x202Cu; break;
        case 0x202Cu:
            vm->cpu.ip = 0x202Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x202Du; break;
        case 0x202Du:
            vm->cpu.ip = 0x202Du;
            st = pr_vm_call_far(vm, 0x2032u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2032u:
            vm->cpu.ip = 0x2032u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD04u));
            pc = 0x2036u; break;
        case 0x2036u:
            vm->cpu.ip = 0x2036u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2037u; break;
        case 0x2037u:
            vm->cpu.ip = 0x2037u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2038u; break;
        case 0x2038u:
            vm->cpu.ip = 0x2038u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE06u))));
            pc = 0x203Cu; break;
        case 0x203Cu:
            vm->cpu.ip = 0x203Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x203Du; break;
        case 0x203Du:
            vm->cpu.ip = 0x203Du;
            st = pr_vm_call_far(vm, 0x2042u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2042u:
            vm->cpu.ip = 0x2042u;
            st = pr_vm_call_far(vm, 0x2047u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2047u:
            vm->cpu.ip = 0x2047u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x204Bu; break;
        case 0x204Bu:
            vm->cpu.ip = 0x204Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x204Cu; break;
        case 0x204Cu:
            vm->cpu.ip = 0x204Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x204Du; break;
        case 0x204Du:
            vm->cpu.ip = 0x204Du;
            st = pr_vm_call_far(vm, 0x2052u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2052u:
            vm->cpu.ip = 0x2052u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x2056u; break;
        case 0x2056u:
            vm->cpu.ip = 0x2056u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2058u; break;
        case 0x2058u:
            vm->cpu.ip = 0x2058u;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x205Bu; break;
        case 0x205Bu:
            vm->cpu.ip = 0x205Bu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x205Du; break;
        case 0x205Du:
            vm->cpu.ip = 0x205Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x205Fu; break;
        case 0x205Fu:
            vm->cpu.ip = 0x205Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFE8Fu));
            pc = 0x2063u; break;
        case 0x2063u:
            vm->cpu.ip = 0x2063u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2064u; break;
        case 0x2064u:
            vm->cpu.ip = 0x2064u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2065u; break;
        case 0x2065u:
            vm->cpu.ip = 0x2065u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2068u; break;
        case 0x2068u:
            vm->cpu.ip = 0x2068u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2069u; break;
        case 0x2069u:
            vm->cpu.ip = 0x2069u;
            st = pr_vm_call_far(vm, 0x206Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x206Eu:
            vm->cpu.ip = 0x206Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x2072u; break;
        case 0x2072u:
            vm->cpu.ip = 0x2072u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x2077u; break;
        case 0x2077u:
            vm->cpu.ip = 0x2077u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x207Cu; break;
        case 0x207Cu:
            vm->cpu.ip = 0x207Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u), (uint16_t)(vm->cpu.ax));
            pc = 0x2080u; break;
        case 0x2080u:
            vm->cpu.ip = 0x2080u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u), (uint16_t)(vm->cpu.dx));
            pc = 0x2084u; break;
        case 0x2084u:
            vm->cpu.ip = 0x2084u;
            pc = 0x1FF5u; break;
        case 0x2087u:
            vm->cpu.ip = 0x2087u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x208Bu; break;
        case 0x208Bu:
            vm->cpu.ip = 0x208Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x208Cu; break;
        case 0x208Cu:
            vm->cpu.ip = 0x208Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x208Du; break;
        case 0x208Du:
            vm->cpu.ip = 0x208Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE37u));
            pc = 0x2091u; break;
        case 0x2091u:
            vm->cpu.ip = 0x2091u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2092u; break;
        case 0x2092u:
            vm->cpu.ip = 0x2092u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2093u; break;
        case 0x2093u:
            vm->cpu.ip = 0x2093u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x2096u; break;
        case 0x2096u:
            vm->cpu.ip = 0x2096u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2097u; break;
        case 0x2097u:
            vm->cpu.ip = 0x2097u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2099u; break;
        case 0x2099u:
            vm->cpu.ip = 0x2099u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x209Au; break;
        case 0x209Au:
            vm->cpu.ip = 0x209Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x209Bu; break;
        case 0x209Bu:
            vm->cpu.ip = 0x209Bu;
            st = pr_vm_call_far(vm, 0x20A0u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20A0u:
            vm->cpu.ip = 0x20A0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x20A4u; break;
        case 0x20A4u:
            vm->cpu.ip = 0x20A4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20A5u; break;
        case 0x20A5u:
            vm->cpu.ip = 0x20A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20A6u; break;
        case 0x20A6u:
            vm->cpu.ip = 0x20A6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEB8u));
            pc = 0x20AAu; break;
        case 0x20AAu:
            vm->cpu.ip = 0x20AAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20ABu; break;
        case 0x20ABu:
            vm->cpu.ip = 0x20ABu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20ACu; break;
        case 0x20ACu:
            vm->cpu.ip = 0x20ACu;
            vm->cpu.ax = (uint16_t)(0x0148u);
            pc = 0x20AFu; break;
        case 0x20AFu:
            vm->cpu.ip = 0x20AFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20B0u; break;
        case 0x20B0u:
            vm->cpu.ip = 0x20B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x20B2u; break;
        case 0x20B2u:
            vm->cpu.ip = 0x20B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20B3u; break;
        case 0x20B3u:
            vm->cpu.ip = 0x20B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20B4u; break;
        case 0x20B4u:
            vm->cpu.ip = 0x20B4u;
            st = pr_vm_call_far(vm, 0x20B9u, 0x0AF8u, 0x1502u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20B9u:
            vm->cpu.ip = 0x20B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x20BDu; break;
        case 0x20BDu:
            vm->cpu.ip = 0x20BDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20BEu; break;
        case 0x20BEu:
            vm->cpu.ip = 0x20BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20BFu; break;
        case 0x20BFu:
            vm->cpu.ip = 0x20BFu;
            st = pr_vm_call_far(vm, 0x20C4u, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20C4u:
            vm->cpu.ip = 0x20C4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x20C7u; break;
        case 0x20C7u:
            vm->cpu.ip = 0x20C7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x20CBu; break;
        case 0x20CBu:
            vm->cpu.ip = 0x20CBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u), (uint16_t)(vm->cpu.ax));
            pc = 0x20CFu; break;
        case 0x20CFu:
            vm->cpu.ip = 0x20CFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u), (uint16_t)(vm->cpu.dx));
            pc = 0x20D3u; break;
        case 0x20D3u:
            vm->cpu.ip = 0x20D3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u), (uint8_t)(0x00u));
            pc = 0x20D8u; break;
        case 0x20D8u:
            vm->cpu.ip = 0x20D8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x20DCu; break;
        case 0x20DCu:
            vm->cpu.ip = 0x20DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u))));
            pc = 0x20E0u; break;
        case 0x20E0u:
            vm->cpu.ip = 0x20E0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x20E5u : 0x20E2u; break;
        case 0x20E2u:
            vm->cpu.ip = 0x20E2u;
            pc = 0x22A9u; break;
        case 0x20E5u:
            vm->cpu.ip = 0x20E5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE37u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x20E9u; break;
        case 0x20E9u:
            vm->cpu.ip = 0x20E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x20EDu; break;
        case 0x20EDu:
            vm->cpu.ip = 0x20EDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x20EFu; break;
        case 0x20EFu:
            vm->cpu.ip = 0x20EFu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x20F1u; break;
        case 0x20F1u:
            vm->cpu.ip = 0x20F1u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x20F2u; break;
        case 0x20F2u:
            vm->cpu.ip = 0x20F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20F3u; break;
        case 0x20F3u:
            vm->cpu.ip = 0x20F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x20F5u; break;
        case 0x20F5u:
            vm->cpu.ip = 0x20F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20F6u; break;
        case 0x20F6u:
            vm->cpu.ip = 0x20F6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x20FAu; break;
        case 0x20FAu:
            vm->cpu.ip = 0x20FAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20FBu; break;
        case 0x20FBu:
            vm->cpu.ip = 0x20FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20FCu; break;
        case 0x20FCu:
            vm->cpu.ip = 0x20FCu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x20FFu; break;
        case 0x20FFu:
            vm->cpu.ip = 0x20FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2100u; break;
        case 0x2100u:
            vm->cpu.ip = 0x2100u;
            st = pr_vm_call_far(vm, 0x2105u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2105u:
            vm->cpu.ip = 0x2105u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u)));
            pc = 0x2109u; break;
        case 0x2109u:
            vm->cpu.ip = 0x2109u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x210Du; break;
        case 0x210Du:
            vm->cpu.ip = 0x210Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC04u));
            pc = 0x2111u; break;
        case 0x2111u:
            vm->cpu.ip = 0x2111u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2112u; break;
        case 0x2112u:
            vm->cpu.ip = 0x2112u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2113u; break;
        case 0x2113u:
            vm->cpu.ip = 0x2113u;
            vm->cpu.di = (uint16_t)(0x1D40u);
            pc = 0x2116u; break;
        case 0x2116u:
            vm->cpu.ip = 0x2116u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2117u; break;
        case 0x2117u:
            vm->cpu.ip = 0x2117u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2118u; break;
        case 0x2118u:
            vm->cpu.ip = 0x2118u;
            st = pr_vm_call_far(vm, 0x211Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x211Du:
            vm->cpu.ip = 0x211Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD04u));
            pc = 0x2121u; break;
        case 0x2121u:
            vm->cpu.ip = 0x2121u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2122u; break;
        case 0x2122u:
            vm->cpu.ip = 0x2122u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2123u; break;
        case 0x2123u:
            vm->cpu.ip = 0x2123u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE06u))));
            pc = 0x2127u; break;
        case 0x2127u:
            vm->cpu.ip = 0x2127u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2128u; break;
        case 0x2128u:
            vm->cpu.ip = 0x2128u;
            st = pr_vm_call_far(vm, 0x212Du, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x212Du:
            vm->cpu.ip = 0x212Du;
            st = pr_vm_call_far(vm, 0x2132u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2132u:
            vm->cpu.ip = 0x2132u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE31u));
            pc = 0x2136u; break;
        case 0x2136u:
            vm->cpu.ip = 0x2136u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2137u; break;
        case 0x2137u:
            vm->cpu.ip = 0x2137u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2138u; break;
        case 0x2138u:
            vm->cpu.ip = 0x2138u;
            st = pr_vm_call_far(vm, 0x213Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x213Du:
            vm->cpu.ip = 0x213Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x213Eu; break;
        case 0x213Eu:
            vm->cpu.ip = 0x213Eu;
            st = pr_vm_call_near(vm, 0x2141u, 0x069Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2141u:
            vm->cpu.ip = 0x2141u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFB02u));
            pc = 0x2145u; break;
        case 0x2145u:
            vm->cpu.ip = 0x2145u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2146u; break;
        case 0x2146u:
            vm->cpu.ip = 0x2146u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2147u; break;
        case 0x2147u:
            vm->cpu.ip = 0x2147u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x214Au; break;
        case 0x214Au:
            vm->cpu.ip = 0x214Au;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x214Bu; break;
        case 0x214Bu:
            vm->cpu.ip = 0x214Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x214Cu; break;
        case 0x214Cu:
            vm->cpu.ip = 0x214Cu;
            st = pr_vm_call_far(vm, 0x2151u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2151u:
            vm->cpu.ip = 0x2151u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC02u));
            pc = 0x2155u; break;
        case 0x2155u:
            vm->cpu.ip = 0x2155u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2156u; break;
        case 0x2156u:
            vm->cpu.ip = 0x2156u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2157u; break;
        case 0x2157u:
            vm->cpu.ip = 0x2157u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD02u));
            pc = 0x215Bu; break;
        case 0x215Bu:
            vm->cpu.ip = 0x215Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x215Cu; break;
        case 0x215Cu:
            vm->cpu.ip = 0x215Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x215Du; break;
        case 0x215Du:
            vm->cpu.ip = 0x215Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x2161u; break;
        case 0x2161u:
            vm->cpu.ip = 0x2161u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2162u; break;
        case 0x2162u:
            vm->cpu.ip = 0x2162u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2163u; break;
        case 0x2163u:
            vm->cpu.ip = 0x2163u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE02u));
            pc = 0x2167u; break;
        case 0x2167u:
            vm->cpu.ip = 0x2167u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2168u; break;
        case 0x2168u:
            vm->cpu.ip = 0x2168u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2169u; break;
        case 0x2169u:
            vm->cpu.ip = 0x2169u;
            vm->cpu.di = (uint16_t)(0x1D47u);
            pc = 0x216Cu; break;
        case 0x216Cu:
            vm->cpu.ip = 0x216Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x216Du; break;
        case 0x216Du:
            vm->cpu.ip = 0x216Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x216Eu; break;
        case 0x216Eu:
            vm->cpu.ip = 0x216Eu;
            st = pr_vm_call_far(vm, 0x2173u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2173u:
            vm->cpu.ip = 0x2173u;
            st = pr_vm_call_far(vm, 0x2178u, 0x0802u, 0x0356u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2178u:
            vm->cpu.ip = 0x2178u;
            st = pr_vm_call_far(vm, 0x217Du, 0x0802u, 0x0425u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x217Du:
            vm->cpu.ip = 0x217Du;
            st = pr_vm_call_far(vm, 0x2182u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2182u:
            vm->cpu.ip = 0x2182u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x2186u; break;
        case 0x2186u:
            vm->cpu.ip = 0x2186u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2187u; break;
        case 0x2187u:
            vm->cpu.ip = 0x2187u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2188u; break;
        case 0x2188u:
            vm->cpu.ip = 0x2188u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x218Bu; break;
        case 0x218Bu:
            vm->cpu.ip = 0x218Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x218Cu; break;
        case 0x218Cu:
            vm->cpu.ip = 0x218Cu;
            st = pr_vm_call_far(vm, 0x2191u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2191u:
            vm->cpu.ip = 0x2191u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD04u));
            pc = 0x2195u; break;
        case 0x2195u:
            vm->cpu.ip = 0x2195u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2196u; break;
        case 0x2196u:
            vm->cpu.ip = 0x2196u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2197u; break;
        case 0x2197u:
            vm->cpu.ip = 0x2197u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x219Bu; break;
        case 0x219Bu:
            vm->cpu.ip = 0x219Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x219Cu; break;
        case 0x219Cu:
            vm->cpu.ip = 0x219Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x219Du; break;
        case 0x219Du:
            vm->cpu.ip = 0x219Du;
            st = pr_vm_call_far(vm, 0x21A2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21A2u:
            vm->cpu.ip = 0x21A2u;
            vm->cpu.di = (uint16_t)(0x1D49u);
            pc = 0x21A5u; break;
        case 0x21A5u:
            vm->cpu.ip = 0x21A5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21A6u; break;
        case 0x21A6u:
            vm->cpu.ip = 0x21A6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21A7u; break;
        case 0x21A7u:
            vm->cpu.ip = 0x21A7u;
            st = pr_vm_call_far(vm, 0x21ACu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21ACu:
            vm->cpu.ip = 0x21ACu;
            st = pr_vm_call_far(vm, 0x21B1u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21B1u:
            vm->cpu.ip = 0x21B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x21B3u; break;
        case 0x21B3u:
            vm->cpu.ip = 0x21B3u;
            pc = pr_cc_e(&vm->cpu) ? 0x21E6u : 0x21B5u; break;
        case 0x21B5u:
            vm->cpu.ip = 0x21B5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x21B9u; break;
        case 0x21B9u:
            vm->cpu.ip = 0x21B9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21BAu; break;
        case 0x21BAu:
            vm->cpu.ip = 0x21BAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21BBu; break;
        case 0x21BBu:
            vm->cpu.ip = 0x21BBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC04u));
            pc = 0x21BFu; break;
        case 0x21BFu:
            vm->cpu.ip = 0x21BFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21C0u; break;
        case 0x21C0u:
            vm->cpu.ip = 0x21C0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21C1u; break;
        case 0x21C1u:
            vm->cpu.ip = 0x21C1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x21C5u; break;
        case 0x21C5u:
            vm->cpu.ip = 0x21C5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21C6u; break;
        case 0x21C6u:
            vm->cpu.ip = 0x21C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21C7u; break;
        case 0x21C7u:
            vm->cpu.ip = 0x21C7u;
            st = pr_vm_call_far(vm, 0x21CCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21CCu:
            vm->cpu.ip = 0x21CCu;
            vm->cpu.di = (uint16_t)(0x1D49u);
            pc = 0x21CFu; break;
        case 0x21CFu:
            vm->cpu.ip = 0x21CFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21D0u; break;
        case 0x21D0u:
            vm->cpu.ip = 0x21D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21D1u; break;
        case 0x21D1u:
            vm->cpu.ip = 0x21D1u;
            st = pr_vm_call_far(vm, 0x21D6u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21D6u:
            vm->cpu.ip = 0x21D6u;
            st = pr_vm_call_far(vm, 0x21DBu, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21DBu:
            vm->cpu.ip = 0x21DBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x21DFu; break;
        case 0x21DFu:
            vm->cpu.ip = 0x21DFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21E0u; break;
        case 0x21E0u:
            vm->cpu.ip = 0x21E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21E1u; break;
        case 0x21E1u:
            vm->cpu.ip = 0x21E1u;
            st = pr_vm_call_far(vm, 0x21E6u, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21E6u:
            vm->cpu.ip = 0x21E6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD04u));
            pc = 0x21EAu; break;
        case 0x21EAu:
            vm->cpu.ip = 0x21EAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21EBu; break;
        case 0x21EBu:
            vm->cpu.ip = 0x21EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21ECu; break;
        case 0x21ECu:
            vm->cpu.ip = 0x21ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x21F0u; break;
        case 0x21F0u:
            vm->cpu.ip = 0x21F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21F1u; break;
        case 0x21F1u:
            vm->cpu.ip = 0x21F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21F2u; break;
        case 0x21F2u:
            vm->cpu.ip = 0x21F2u;
            st = pr_vm_call_far(vm, 0x21F7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21F7u:
            vm->cpu.ip = 0x21F7u;
            vm->cpu.di = (uint16_t)(0x1D4Eu);
            pc = 0x21FAu; break;
        case 0x21FAu:
            vm->cpu.ip = 0x21FAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21FBu; break;
        case 0x21FBu:
            vm->cpu.ip = 0x21FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21FCu; break;
        case 0x21FCu:
            vm->cpu.ip = 0x21FCu;
            st = pr_vm_call_far(vm, 0x2201u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2201u:
            vm->cpu.ip = 0x2201u;
            st = pr_vm_call_far(vm, 0x2206u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2206u:
            vm->cpu.ip = 0x2206u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2208u; break;
        case 0x2208u:
            vm->cpu.ip = 0x2208u;
            pc = pr_cc_e(&vm->cpu) ? 0x223Bu : 0x220Au; break;
        case 0x220Au:
            vm->cpu.ip = 0x220Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x220Eu; break;
        case 0x220Eu:
            vm->cpu.ip = 0x220Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x220Fu; break;
        case 0x220Fu:
            vm->cpu.ip = 0x220Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2210u; break;
        case 0x2210u:
            vm->cpu.ip = 0x2210u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC04u));
            pc = 0x2214u; break;
        case 0x2214u:
            vm->cpu.ip = 0x2214u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2215u; break;
        case 0x2215u:
            vm->cpu.ip = 0x2215u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2216u; break;
        case 0x2216u:
            vm->cpu.ip = 0x2216u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x221Au; break;
        case 0x221Au:
            vm->cpu.ip = 0x221Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x221Bu; break;
        case 0x221Bu:
            vm->cpu.ip = 0x221Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x221Cu; break;
        case 0x221Cu:
            vm->cpu.ip = 0x221Cu;
            st = pr_vm_call_far(vm, 0x2221u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2221u:
            vm->cpu.ip = 0x2221u;
            vm->cpu.di = (uint16_t)(0x1D4Eu);
            pc = 0x2224u; break;
        case 0x2224u:
            vm->cpu.ip = 0x2224u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2225u; break;
        case 0x2225u:
            vm->cpu.ip = 0x2225u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2226u; break;
        case 0x2226u:
            vm->cpu.ip = 0x2226u;
            st = pr_vm_call_far(vm, 0x222Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x222Bu:
            vm->cpu.ip = 0x222Bu;
            st = pr_vm_call_far(vm, 0x2230u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2230u:
            vm->cpu.ip = 0x2230u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x2234u; break;
        case 0x2234u:
            vm->cpu.ip = 0x2234u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2235u; break;
        case 0x2235u:
            vm->cpu.ip = 0x2235u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2236u; break;
        case 0x2236u:
            vm->cpu.ip = 0x2236u;
            st = pr_vm_call_far(vm, 0x223Bu, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x223Bu:
            vm->cpu.ip = 0x223Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD04u));
            pc = 0x223Fu; break;
        case 0x223Fu:
            vm->cpu.ip = 0x223Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2240u; break;
        case 0x2240u:
            vm->cpu.ip = 0x2240u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2241u; break;
        case 0x2241u:
            vm->cpu.ip = 0x2241u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x2245u; break;
        case 0x2245u:
            vm->cpu.ip = 0x2245u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2246u; break;
        case 0x2246u:
            vm->cpu.ip = 0x2246u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2247u; break;
        case 0x2247u:
            vm->cpu.ip = 0x2247u;
            st = pr_vm_call_far(vm, 0x224Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x224Cu:
            vm->cpu.ip = 0x224Cu;
            vm->cpu.di = (uint16_t)(0x1D53u);
            pc = 0x224Fu; break;
        case 0x224Fu:
            vm->cpu.ip = 0x224Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2250u; break;
        case 0x2250u:
            vm->cpu.ip = 0x2250u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2251u; break;
        case 0x2251u:
            vm->cpu.ip = 0x2251u;
            st = pr_vm_call_far(vm, 0x2256u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2256u:
            vm->cpu.ip = 0x2256u;
            st = pr_vm_call_far(vm, 0x225Bu, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x225Bu:
            vm->cpu.ip = 0x225Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x225Du; break;
        case 0x225Du:
            vm->cpu.ip = 0x225Du;
            pc = pr_cc_e(&vm->cpu) ? 0x2290u : 0x225Fu; break;
        case 0x225Fu:
            vm->cpu.ip = 0x225Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x2263u; break;
        case 0x2263u:
            vm->cpu.ip = 0x2263u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2264u; break;
        case 0x2264u:
            vm->cpu.ip = 0x2264u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2265u; break;
        case 0x2265u:
            vm->cpu.ip = 0x2265u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFC04u));
            pc = 0x2269u; break;
        case 0x2269u:
            vm->cpu.ip = 0x2269u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x226Au; break;
        case 0x226Au:
            vm->cpu.ip = 0x226Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x226Bu; break;
        case 0x226Bu:
            vm->cpu.ip = 0x226Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x226Fu; break;
        case 0x226Fu:
            vm->cpu.ip = 0x226Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2270u; break;
        case 0x2270u:
            vm->cpu.ip = 0x2270u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2271u; break;
        case 0x2271u:
            vm->cpu.ip = 0x2271u;
            st = pr_vm_call_far(vm, 0x2276u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2276u:
            vm->cpu.ip = 0x2276u;
            vm->cpu.di = (uint16_t)(0x1D53u);
            pc = 0x2279u; break;
        case 0x2279u:
            vm->cpu.ip = 0x2279u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x227Au; break;
        case 0x227Au:
            vm->cpu.ip = 0x227Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x227Bu; break;
        case 0x227Bu:
            vm->cpu.ip = 0x227Bu;
            st = pr_vm_call_far(vm, 0x2280u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2280u:
            vm->cpu.ip = 0x2280u;
            st = pr_vm_call_far(vm, 0x2285u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2285u:
            vm->cpu.ip = 0x2285u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x2289u; break;
        case 0x2289u:
            vm->cpu.ip = 0x2289u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x228Au; break;
        case 0x228Au:
            vm->cpu.ip = 0x228Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x228Bu; break;
        case 0x228Bu:
            vm->cpu.ip = 0x228Bu;
            st = pr_vm_call_far(vm, 0x2290u, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2290u:
            vm->cpu.ip = 0x2290u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x2294u; break;
        case 0x2294u:
            vm->cpu.ip = 0x2294u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x2299u; break;
        case 0x2299u:
            vm->cpu.ip = 0x2299u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x229Eu; break;
        case 0x229Eu:
            vm->cpu.ip = 0x229Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u), (uint16_t)(vm->cpu.ax));
            pc = 0x22A2u; break;
        case 0x22A2u:
            vm->cpu.ip = 0x22A2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u), (uint16_t)(vm->cpu.dx));
            pc = 0x22A6u; break;
        case 0x22A6u:
            vm->cpu.ip = 0x22A6u;
            pc = 0x20D8u; break;
        case 0x22A9u:
            vm->cpu.ip = 0x22A9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x557Du), (uint8_t)(0x01u));
            pc = 0x22AEu; break;
        case 0x22AEu:
            vm->cpu.ip = 0x22AEu;
            st = pr_vm_call_far(vm, 0x22B3u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22B3u:
            vm->cpu.ip = 0x22B3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x22B5u; break;
        case 0x22B5u:
            vm->cpu.ip = 0x22B5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x22B6u; break;
        case 0x22B6u:
            vm->cpu.ip = 0x22B6u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_1d58(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006f_1d58(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
