#include "poolrad/batch16a_vm.h"

/* OVL_001C_31B4: canonical_seg=0x001C entry=0x31B4 reachable_end=0x32F8 (324 code B, 324 bound B) */
pr_vm_status pr_vm_body_ovl_001c_31b4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x31B4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x31B4u:
            vm->cpu.ip = 0x31B4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x31B5u; break;
        case 0x31B5u:
            vm->cpu.ip = 0x31B5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x31B7u; break;
        case 0x31B7u:
            vm->cpu.ip = 0x31B7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x31BAu; break;
        case 0x31BAu:
            vm->cpu.ip = 0x31BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x31BDu; break;
        case 0x31BDu:
            vm->cpu.ip = 0x31BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31BEu; break;
        case 0x31BEu:
            vm->cpu.ip = 0x31BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x31C1u; break;
        case 0x31C1u:
            vm->cpu.ip = 0x31C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x31C2u; break;
        case 0x31C2u:
            vm->cpu.ip = 0x31C2u;
            st = pr_vm_call_far(vm, 0x31C7u, 0x03D5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31C7u:
            vm->cpu.ip = 0x31C7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x31CAu; break;
        case 0x31CAu:
            vm->cpu.ip = 0x31CAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x31CEu; break;
        case 0x31CEu:
            vm->cpu.ip = 0x31CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x31D0u; break;
        case 0x31D0u:
            vm->cpu.ip = 0x31D0u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05AAu), (uint16_t)(vm->cpu.ax));
            pc = 0x31D5u; break;
        case 0x31D5u:
            vm->cpu.ip = 0x31D5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x31D8u; break;
        case 0x31D8u:
            vm->cpu.ip = 0x31D8u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x31DCu; break;
        case 0x31DCu:
            vm->cpu.ip = 0x31DCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x31DFu; break;
        case 0x31DFu:
            vm->cpu.ip = 0x31DFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x31E2u; break;
        case 0x31E2u:
            vm->cpu.ip = 0x31E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49FAu))));
            pc = 0x31E5u; break;
        case 0x31E5u:
            vm->cpu.ip = 0x31E5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x31E8u; break;
        case 0x31E8u:
            vm->cpu.ip = 0x31E8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FAu), (uint8_t)(0x01u));
            pc = 0x31EDu; break;
        case 0x31EDu:
            vm->cpu.ip = 0x31EDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49EBu)));
            pc = 0x31F1u; break;
        case 0x31F1u:
            vm->cpu.ip = 0x31F1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x31F2u; break;
        case 0x31F2u:
            vm->cpu.ip = 0x31F2u;
            st = pr_vm_call_near(vm, 0x31F5u, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x31F5u:
            vm->cpu.ip = 0x31F5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x04u));
            pc = 0x31FAu; break;
        case 0x31FAu:
            vm->cpu.ip = 0x31FAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x31FEu; break;
        case 0x31FEu:
            vm->cpu.ip = 0x31FEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x3204u; break;
        case 0x3204u:
            vm->cpu.ip = 0x3204u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3258u : 0x3206u; break;
        case 0x3206u:
            vm->cpu.ip = 0x3206u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84DCu))));
            pc = 0x3209u; break;
        case 0x3209u:
            vm->cpu.ip = 0x3209u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x320Bu; break;
        case 0x320Bu:
            vm->cpu.ip = 0x320Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3219u : 0x320Du; break;
        case 0x320Du:
            vm->cpu.ip = 0x320Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FAu), (uint8_t)(0x02u));
            pc = 0x3212u; break;
        case 0x3212u:
            vm->cpu.ip = 0x3212u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x03u));
            pc = 0x3217u; break;
        case 0x3217u:
            vm->cpu.ip = 0x3217u;
            pc = 0x3258u; break;
        case 0x3219u:
            vm->cpu.ip = 0x3219u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x321Bu; break;
        case 0x321Bu:
            vm->cpu.ip = 0x321Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x324Au : 0x321Du; break;
        case 0x321Du:
            vm->cpu.ip = 0x321Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FAu), (uint8_t)(0x03u));
            pc = 0x3222u; break;
        case 0x3222u:
            vm->cpu.ip = 0x3222u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x03u));
            pc = 0x3227u; break;
        case 0x3227u:
            vm->cpu.ip = 0x3227u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x322Bu; break;
        case 0x322Bu:
            vm->cpu.ip = 0x322Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0366u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00FEu); }
            pc = 0x3232u; break;
        case 0x3232u:
            vm->cpu.ip = 0x3232u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3248u : 0x3234u; break;
        case 0x3234u:
            vm->cpu.ip = 0x3234u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x3238u; break;
        case 0x3238u:
            vm->cpu.ip = 0x3238u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0344u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x323Eu; break;
        case 0x323Eu:
            vm->cpu.ip = 0x323Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3248u : 0x3240u; break;
        case 0x3240u:
            vm->cpu.ip = 0x3240u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3242u; break;
        case 0x3242u:
            vm->cpu.ip = 0x3242u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3243u; break;
        case 0x3243u:
            vm->cpu.ip = 0x3243u;
            st = pr_vm_call_far(vm, 0x3248u, 0x0082u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3248u:
            vm->cpu.ip = 0x3248u;
            pc = 0x3258u; break;
        case 0x324Au:
            vm->cpu.ip = 0x324Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x324Cu; break;
        case 0x324Cu:
            vm->cpu.ip = 0x324Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3258u : 0x324Eu; break;
        case 0x324Eu:
            vm->cpu.ip = 0x324Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FAu), (uint8_t)(0x04u));
            pc = 0x3253u; break;
        case 0x3253u:
            vm->cpu.ip = 0x3253u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x03u));
            pc = 0x3258u; break;
        case 0x3258u:
            vm->cpu.ip = 0x3258u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x325Du; break;
        case 0x325Du:
            vm->cpu.ip = 0x325Du;
            pc = pr_cc_be(&vm->cpu) ? 0x328Cu : 0x325Fu; break;
        case 0x325Fu:
            vm->cpu.ip = 0x325Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3264u; break;
        case 0x3264u:
            vm->cpu.ip = 0x3264u;
            pc = pr_cc_ne(&vm->cpu) ? 0x328Cu : 0x3266u; break;
        case 0x3266u:
            vm->cpu.ip = 0x3266u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x3268u; break;
        case 0x3268u:
            vm->cpu.ip = 0x3268u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3269u; break;
        case 0x3269u:
            vm->cpu.ip = 0x3269u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x326Bu; break;
        case 0x326Bu:
            vm->cpu.ip = 0x326Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x326Cu; break;
        case 0x326Cu:
            vm->cpu.ip = 0x326Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x326Eu; break;
        case 0x326Eu:
            vm->cpu.ip = 0x326Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x326Fu; break;
        case 0x326Fu:
            vm->cpu.ip = 0x326Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x3271u; break;
        case 0x3271u:
            vm->cpu.ip = 0x3271u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3272u; break;
        case 0x3272u:
            vm->cpu.ip = 0x3272u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3274u; break;
        case 0x3274u:
            vm->cpu.ip = 0x3274u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3275u; break;
        case 0x3275u:
            vm->cpu.ip = 0x3275u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3277u; break;
        case 0x3277u:
            vm->cpu.ip = 0x3277u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3278u; break;
        case 0x3278u:
            vm->cpu.ip = 0x3278u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x327Bu; break;
        case 0x327Bu:
            vm->cpu.ip = 0x327Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x327Cu; break;
        case 0x327Cu:
            vm->cpu.ip = 0x327Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x327Du; break;
        case 0x327Du:
            vm->cpu.ip = 0x327Du;
            vm->cpu.di = (uint16_t)(0x31B3u);
            pc = 0x3280u; break;
        case 0x3280u:
            vm->cpu.ip = 0x3280u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3281u; break;
        case 0x3281u:
            vm->cpu.ip = 0x3281u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3282u; break;
        case 0x3282u:
            vm->cpu.ip = 0x3282u;
            st = pr_vm_call_far(vm, 0x3287u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3287u:
            vm->cpu.ip = 0x3287u;
            st = pr_vm_call_far(vm, 0x328Cu, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x328Cu:
            vm->cpu.ip = 0x328Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3291u; break;
        case 0x3291u:
            vm->cpu.ip = 0x3291u;
            pc = pr_cc_a(&vm->cpu) ? 0x329Au : 0x3293u; break;
        case 0x3293u:
            vm->cpu.ip = 0x3293u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3298u; break;
        case 0x3298u:
            vm->cpu.ip = 0x3298u;
            pc = pr_cc_ne(&vm->cpu) ? 0x32A1u : 0x329Au; break;
        case 0x329Au:
            vm->cpu.ip = 0x329Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4431u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x329Fu; break;
        case 0x329Fu:
            vm->cpu.ip = 0x329Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x32AFu : 0x32A1u; break;
        case 0x32A1u:
            vm->cpu.ip = 0x32A1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x32A6u; break;
        case 0x32A6u:
            vm->cpu.ip = 0x32A6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x32B4u : 0x32A8u; break;
        case 0x32A8u:
            vm->cpu.ip = 0x32A8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x32ADu; break;
        case 0x32ADu:
            vm->cpu.ip = 0x32ADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x32B4u : 0x32AFu; break;
        case 0x32AFu:
            vm->cpu.ip = 0x32AFu;
            st = pr_vm_call_far(vm, 0x32B4u, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32B4u:
            vm->cpu.ip = 0x32B4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x442Fu), (uint8_t)(0x00u));
            pc = 0x32B9u; break;
        case 0x32B9u:
            vm->cpu.ip = 0x32B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E3u)));
            pc = 0x32BDu; break;
        case 0x32BDu:
            vm->cpu.ip = 0x32BDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x32BEu; break;
        case 0x32BEu:
            vm->cpu.ip = 0x32BEu;
            st = pr_vm_call_near(vm, 0x32C1u, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32C1u:
            vm->cpu.ip = 0x32C1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x442Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x32C6u; break;
        case 0x32C6u:
            vm->cpu.ip = 0x32C6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x32EAu : 0x32C8u; break;
        case 0x32C8u:
            vm->cpu.ip = 0x32C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E5u)));
            pc = 0x32CCu; break;
        case 0x32CCu:
            vm->cpu.ip = 0x32CCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x32CDu; break;
        case 0x32CDu:
            vm->cpu.ip = 0x32CDu;
            st = pr_vm_call_near(vm, 0x32D0u, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32D0u:
            vm->cpu.ip = 0x32D0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x32D3u; break;
        case 0x32D3u:
            vm->cpu.ip = 0x32D3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x32D6u; break;
        case 0x32D6u:
            vm->cpu.ip = 0x32D6u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x32D9u; break;
        case 0x32D9u:
            vm->cpu.ip = 0x32D9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x32DDu; break;
        case 0x32DDu:
            vm->cpu.ip = 0x32DDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x32E1u; break;
        case 0x32E1u:
            vm->cpu.ip = 0x32E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x32E5u; break;
        case 0x32E5u:
            vm->cpu.ip = 0x32E5u;
            st = pr_vm_call_far(vm, 0x32EAu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32EAu:
            vm->cpu.ip = 0x32EAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x442Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x32EFu; break;
        case 0x32EFu:
            vm->cpu.ip = 0x32EFu;
            pc = pr_cc_e(&vm->cpu) ? 0x32F4u : 0x32F1u; break;
        case 0x32F1u:
            vm->cpu.ip = 0x32F1u;
            pc = 0x31BAu; break;
        case 0x32F4u:
            vm->cpu.ip = 0x32F4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x32F6u; break;
        case 0x32F6u:
            vm->cpu.ip = 0x32F6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x32F7u; break;
        case 0x32F7u:
            vm->cpu.ip = 0x32F7u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_31b4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_31b4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
