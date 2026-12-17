#include "poolrad/batch16a_vm.h"

/* OVL_001E_0401: canonical_seg=0x001E entry=0x0401 reachable_end=0x04F8 (247 code B, 271 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0401(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0401u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0401u:
            vm->cpu.ip = 0x0401u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0402u; break;
        case 0x0402u:
            vm->cpu.ip = 0x0402u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0404u; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0018u));
            pc = 0x0407u; break;
        case 0x0407u:
            vm->cpu.ip = 0x0407u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x040Au; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0456u : 0x040Eu; break;
        case 0x040Eu:
            vm->cpu.ip = 0x040Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            vm->cpu.di = (uint16_t)(0x03C6u);
            pc = 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0418u; break;
        case 0x0418u:
            vm->cpu.ip = 0x0418u;
            st = pr_vm_call_far(vm, 0x041Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x0420u; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            st = pr_vm_call_near(vm, 0x0425u, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0428u; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x042Cu; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0453u : 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0431u; break;
        case 0x0431u:
            vm->cpu.ip = 0x0431u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0434u; break;
        case 0x0434u:
            vm->cpu.ip = 0x0434u;
            st = pr_vm_call_far(vm, 0x0439u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x043Cu; break;
        case 0x043Cu:
            vm->cpu.ip = 0x043Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0440u; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0448u; break;
        case 0x0448u:
            vm->cpu.ip = 0x0448u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x044Au; break;
        case 0x044Au:
            vm->cpu.ip = 0x044Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            st = pr_vm_call_far(vm, 0x0450u, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0450u:
            vm->cpu.ip = 0x0450u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            pc = 0x04F2u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0458u; break;
        case 0x0458u:
            vm->cpu.ip = 0x0458u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04A4u : 0x045Au; break;
        case 0x045Au:
            vm->cpu.ip = 0x045Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x045Eu; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x045Fu; break;
        case 0x045Fu:
            vm->cpu.ip = 0x045Fu;
            vm->cpu.di = (uint16_t)(0x03D8u);
            pc = 0x0462u; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0463u; break;
        case 0x0463u:
            vm->cpu.ip = 0x0463u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            st = pr_vm_call_far(vm, 0x0469u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            vm->cpu.ax = (uint16_t)(0x015Eu);
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            st = pr_vm_call_near(vm, 0x0471u, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0478u; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04A2u : 0x047Au; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x047Cu; break;
        case 0x047Cu:
            vm->cpu.ip = 0x047Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0480u; break;
        case 0x0480u:
            vm->cpu.ip = 0x0480u;
            st = pr_vm_call_far(vm, 0x0485u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0487u; break;
        case 0x0487u:
            vm->cpu.ip = 0x0487u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0488u; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x048Bu; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0493u; break;
        case 0x0493u:
            vm->cpu.ip = 0x0493u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0496u; break;
        case 0x0496u:
            vm->cpu.ip = 0x0496u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0497u; break;
        case 0x0497u:
            vm->cpu.ip = 0x0497u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x049Au; break;
        case 0x049Au:
            vm->cpu.ip = 0x049Au;
            st = pr_vm_call_far(vm, 0x049Fu, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            pc = 0x04F2u; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x04A6u; break;
        case 0x04A6u:
            vm->cpu.ip = 0x04A6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04F2u : 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x04ABu; break;
        case 0x04ABu:
            vm->cpu.ip = 0x04ABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04ACu; break;
        case 0x04ACu:
            vm->cpu.ip = 0x04ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04ADu; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            vm->cpu.di = (uint16_t)(0x03ECu);
            pc = 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04B2u; break;
        case 0x04B2u:
            vm->cpu.ip = 0x04B2u;
            st = pr_vm_call_far(vm, 0x04B7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B7u:
            vm->cpu.ip = 0x04B7u;
            vm->cpu.ax = (uint16_t)(0x0258u);
            pc = 0x04BAu; break;
        case 0x04BAu:
            vm->cpu.ip = 0x04BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04BCu; break;
        case 0x04BCu:
            vm->cpu.ip = 0x04BCu;
            st = pr_vm_call_near(vm, 0x04BFu, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x04C6u; break;
        case 0x04C6u:
            vm->cpu.ip = 0x04C6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04F2u : 0x04C8u; break;
        case 0x04C8u:
            vm->cpu.ip = 0x04C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04CAu; break;
        case 0x04CAu:
            vm->cpu.ip = 0x04CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x04CDu; break;
        case 0x04CDu:
            vm->cpu.ip = 0x04CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04CEu; break;
        case 0x04CEu:
            vm->cpu.ip = 0x04CEu;
            st = pr_vm_call_far(vm, 0x04D3u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04EAu; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            st = pr_vm_call_far(vm, 0x04EFu, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EFu:
            vm->cpu.ip = 0x04EFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x04F4u; break;
        case 0x04F4u:
            vm->cpu.ip = 0x04F4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x04F5u; break;
        case 0x04F5u:
            vm->cpu.ip = 0x04F5u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0401(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_0401(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
