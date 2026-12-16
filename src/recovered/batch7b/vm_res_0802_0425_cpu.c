#include "poolrad/recovered/batch7b_vm.h"

/* RES_0802_0425: canonical_seg=0x0802 entry=0x0425 reachable_end=0x050F (234 code B, 234 bound B) */
pr_vm_status pr_vm_body_res_0802_0425(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0425u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0428u; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0302u));
            pc = 0x042Cu; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0431u; break;
        case 0x0431u:
            vm->cpu.ip = 0x0431u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0435u; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0437u; break;
        case 0x0437u:
            vm->cpu.ip = 0x0437u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x043Bu; break;
        case 0x043Bu:
            vm->cpu.ip = 0x043Bu;
            st = pr_vm_call_far(vm, 0x0440u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFFu), (uint8_t)(0x01u));
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            pc = 0x044Bu; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCFFu));
            pc = 0x044Fu; break;
        case 0x044Fu:
            vm->cpu.ip = 0x044Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0450u; break;
        case 0x0450u:
            vm->cpu.ip = 0x0450u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0455u; break;
        case 0x0455u:
            vm->cpu.ip = 0x0455u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0456u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFFu));
            pc = 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x045Cu; break;
        case 0x045Cu:
            vm->cpu.ip = 0x045Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFFu))));
            pc = 0x0461u; break;
        case 0x0461u:
            vm->cpu.ip = 0x0461u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0463u; break;
        case 0x0463u:
            vm->cpu.ip = 0x0463u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0465u; break;
        case 0x0465u:
            vm->cpu.ip = 0x0465u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D19u))));
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Au; break;
        case 0x046Au:
            vm->cpu.ip = 0x046Au;
            st = pr_vm_call_far(vm, 0x046Fu, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            st = pr_vm_call_near(vm, 0x0473u, 0x0356u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0478u; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0479u; break;
        case 0x0479u:
            vm->cpu.ip = 0x0479u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x047Cu; break;
        case 0x047Cu:
            vm->cpu.ip = 0x047Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            st = pr_vm_call_far(vm, 0x0482u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Au); }
            pc = 0x0487u; break;
        case 0x0487u:
            vm->cpu.ip = 0x0487u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0447u : 0x0489u; break;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFFu));
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x048Eu; break;
        case 0x048Eu:
            vm->cpu.ip = 0x048Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0493u; break;
        case 0x0493u:
            vm->cpu.ip = 0x0493u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0495u; break;
        case 0x0495u:
            vm->cpu.ip = 0x0495u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0498u; break;
        case 0x0498u:
            vm->cpu.ip = 0x0498u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x049Cu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x049Du; break;
        case 0x049Du:
            vm->cpu.ip = 0x049Du;
            st = pr_vm_call_far(vm, 0x04A2u, 0x0AF8u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x04A6u; break;
        case 0x04A6u:
            vm->cpu.ip = 0x04A6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04A7u; break;
        case 0x04A7u:
            vm->cpu.ip = 0x04A7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x04ABu; break;
        case 0x04ABu:
            vm->cpu.ip = 0x04ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04ACu; break;
        case 0x04ACu:
            vm->cpu.ip = 0x04ACu;
            st = pr_vm_call_far(vm, 0x04B1u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF00u))));
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu)));
            pc = 0x04BFu; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            pc = pr_cc_a(&vm->cpu) ? 0x04F5u : 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            pc = 0x04CBu; break;
        case 0x04C7u:
            vm->cpu.ip = 0x04C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFFu))));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFF00u))));
            pc = 0x04D7u; break;
        case 0x04D7u:
            vm->cpu.ip = 0x04D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            st = pr_vm_call_far(vm, 0x04DDu, 0x0AF8u, 0x182Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04DDu:
            vm->cpu.ip = 0x04DDu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFFu))));
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04E5u; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFF00u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x04EBu; break;
        case 0x04EBu:
            vm->cpu.ip = 0x04EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFFu))));
            pc = 0x04EFu; break;
        case 0x04EFu:
            vm->cpu.ip = 0x04EFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu)));
            pc = 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04C7u : 0x04F5u; break;
        case 0x04F5u:
            vm->cpu.ip = 0x04F5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x04F9u; break;
        case 0x04F9u:
            vm->cpu.ip = 0x04F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            st = pr_vm_call_far(vm, 0x0509u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x050Bu; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x050Cu; break;
        case 0x050Cu:
            vm->cpu.ip = 0x050Cu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0802_0425(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0802u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0802_0425(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
