#include "poolrad/batch16a_vm.h"

/* OVL_001E_0751: canonical_seg=0x001E entry=0x0751 reachable_end=0x081E (205 code B, 233 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0751(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0751u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0751u:
            vm->cpu.ip = 0x0751u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0754u; break;
        case 0x0754u:
            vm->cpu.ip = 0x0754u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0118u));
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x00u));
            pc = 0x075Du; break;
        case 0x075Du:
            vm->cpu.ip = 0x075Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint8_t)(0x00u));
            pc = 0x0762u; break;
        case 0x0762u:
            vm->cpu.ip = 0x0762u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x59u));
            pc = 0x0767u; break;
        case 0x0767u:
            vm->cpu.ip = 0x0767u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x076Bu; break;
        case 0x076Bu:
            vm->cpu.ip = 0x076Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x37u));
            pc = 0x0771u; break;
        case 0x0771u:
            vm->cpu.ip = 0x0771u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0775u; break;
        case 0x0775u:
            vm->cpu.ip = 0x0775u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0776u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0777u; break;
        case 0x0777u:
            vm->cpu.ip = 0x0777u;
            st = pr_vm_call_far(vm, 0x077Cu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0785u : 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x01u));
            pc = 0x0785u; break;
        case 0x0785u:
            vm->cpu.ip = 0x0785u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x078Au; break;
        case 0x078Au:
            vm->cpu.ip = 0x078Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x07A4u : 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE9u));
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0791u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            vm->cpu.di = (uint16_t)(0x072Eu);
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0797u; break;
        case 0x0797u:
            vm->cpu.ip = 0x0797u;
            st = pr_vm_call_far(vm, 0x079Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x079Du; break;
        case 0x079Du:
            vm->cpu.ip = 0x079Du;
            st = pr_vm_call_near(vm, 0x07A0u, 0x0013u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x07A9u; break;
        case 0x07A9u:
            vm->cpu.ip = 0x07A9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x081Au : 0x07ABu; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE8u));
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            vm->cpu.di = (uint16_t)(0x073Fu);
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07B5u; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            st = pr_vm_call_far(vm, 0x07BBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07BBu:
            vm->cpu.ip = 0x07BBu;
            vm->cpu.ax = (uint16_t)(0x03E8u);
            pc = 0x07BEu; break;
        case 0x07BEu:
            vm->cpu.ip = 0x07BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07BFu; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07C0u; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            st = pr_vm_call_near(vm, 0x07C3u, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C3u:
            vm->cpu.ip = 0x07C3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07C7u; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x07CCu; break;
        case 0x07CCu:
            vm->cpu.ip = 0x07CCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x081Au : 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x01u));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x07DBu; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x37u));
            pc = 0x07DDu; break;
        case 0x07DDu:
            vm->cpu.ip = 0x07DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E4u; break;
        case 0x07E4u:
            vm->cpu.ip = 0x07E4u;
            st = pr_vm_call_far(vm, 0x07E9u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x07F1u; break;
        case 0x07F1u:
            vm->cpu.ip = 0x07F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x07F3u; break;
        case 0x07F3u:
            vm->cpu.ip = 0x07F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07F4u; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x07F8u; break;
        case 0x07F8u:
            vm->cpu.ip = 0x07F8u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            st = pr_vm_call_far(vm, 0x07FFu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x080Au; break;
        case 0x080Au:
            vm->cpu.ip = 0x080Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0810u; break;
        case 0x0810u:
            vm->cpu.ip = 0x0810u;
            st = pr_vm_call_far(vm, 0x0815u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0815u:
            vm->cpu.ip = 0x0815u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x00u));
            pc = 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x081Du; break;
        case 0x081Du:
            vm->cpu.ip = 0x081Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0751(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001e_0751(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
