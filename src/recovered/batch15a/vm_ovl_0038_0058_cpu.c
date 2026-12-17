#include "poolrad/batch15a_vm.h"

/* OVL_0038_0058: canonical_seg=0x0038 entry=0x0058 reachable_end=0x010D (181 code B, 181 bound B) */
pr_vm_status pr_vm_body_ovl_0038_0058(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0058u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x005Bu; break;
        case 0x005Bu:
            vm->cpu.ip = 0x005Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Au));
            pc = 0x005Eu; break;
        case 0x005Eu:
            vm->cpu.ip = 0x005Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0061u; break;
        case 0x0061u:
            vm->cpu.ip = 0x0061u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0062u; break;
        case 0x0062u:
            vm->cpu.ip = 0x0062u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0063u; break;
        case 0x0063u:
            vm->cpu.ip = 0x0063u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0067u; break;
        case 0x0067u:
            vm->cpu.ip = 0x0067u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x006Bu; break;
        case 0x006Bu:
            vm->cpu.ip = 0x006Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x006Cu; break;
        case 0x006Cu:
            vm->cpu.ip = 0x006Cu;
            st = pr_vm_call_far(vm, 0x0071u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0071u:
            vm->cpu.ip = 0x0071u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0074u; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0077u; break;
        case 0x0077u:
            vm->cpu.ip = 0x0077u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x007Au; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x007Bu; break;
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x007Fu; break;
        case 0x007Fu:
            vm->cpu.ip = 0x007Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            st = pr_vm_call_far(vm, 0x0087u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0087u:
            vm->cpu.ip = 0x0087u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x008Au; break;
        case 0x008Au:
            vm->cpu.ip = 0x008Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu))));
            pc = 0x008Fu; break;
        case 0x008Fu:
            vm->cpu.ip = 0x008Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x0091u; break;
        case 0x0091u:
            vm->cpu.ip = 0x0091u;
            pc = pr_cc_e(&vm->cpu) ? 0x009Bu : 0x0093u; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x0095u; break;
        case 0x0095u:
            vm->cpu.ip = 0x0095u;
            pc = pr_cc_e(&vm->cpu) ? 0x009Bu : 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x0099u; break;
        case 0x0099u:
            vm->cpu.ip = 0x0099u;
            pc = pr_cc_ne(&vm->cpu) ? 0x009Du : 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pc = 0x0107u; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00A3u; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00A8u; break;
        case 0x00A8u:
            vm->cpu.ip = 0x00A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00ABu; break;
        case 0x00ABu:
            vm->cpu.ip = 0x00ABu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x00u));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(0x00u));
            pc = 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            st = pr_vm_call_far(vm, 0x00C5u, 0x00B0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            st = pr_vm_call_far(vm, 0x00D3u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00D6u; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00DCu; break;
        case 0x00DCu:
            vm->cpu.ip = 0x00DCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x00E9u : 0x00DEu; break;
        case 0x00DEu:
            vm->cpu.ip = 0x00DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            st = pr_vm_call_far(vm, 0x00E9u, 0x03E0u, 0x0075u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            st = pr_vm_call_far(vm, 0x00EEu, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            st = pr_vm_call_far(vm, 0x00F3u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            pc = pr_cc_e(&vm->cpu) ? 0x0107u : 0x00FAu; break;
        case 0x00FAu:
            vm->cpu.ip = 0x00FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0102u; break;
        case 0x0102u:
            vm->cpu.ip = 0x0102u;
            st = pr_vm_call_far(vm, 0x0107u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x010Au; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_0058(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_0058(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
