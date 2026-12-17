#include "poolrad/batch16d_vm.h"

/* OVL_03D2_0004: canonical_seg=0x03D2 entry=0x0004 reachable_end=0x00F7 (243 code B, 243 bound B) */
pr_vm_status pr_vm_body_ovl_03d2_0004(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0004u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0004u:
            vm->cpu.ip = 0x0004u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0005u; break;
        case 0x0005u:
            vm->cpu.ip = 0x0005u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0007u; break;
        case 0x0007u:
            vm->cpu.ip = 0x0007u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x042Au));
            pc = 0x000Bu; break;
        case 0x000Bu:
            vm->cpu.ip = 0x000Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x000Eu; break;
        case 0x000Eu:
            vm->cpu.ip = 0x000Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x000Fu; break;
        case 0x000Fu:
            vm->cpu.ip = 0x000Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0010u; break;
        case 0x0010u:
            vm->cpu.ip = 0x0010u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0013u; break;
        case 0x0013u:
            vm->cpu.ip = 0x0013u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0014u; break;
        case 0x0014u:
            vm->cpu.ip = 0x0014u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0015u; break;
        case 0x0015u:
            vm->cpu.ip = 0x0015u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0018u; break;
        case 0x0018u:
            vm->cpu.ip = 0x0018u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0019u; break;
        case 0x0019u:
            vm->cpu.ip = 0x0019u;
            st = pr_vm_call_far(vm, 0x001Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0023u; break;
        case 0x0023u:
            vm->cpu.ip = 0x0023u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0028u : 0x0025u; break;
        case 0x0025u:
            vm->cpu.ip = 0x0025u;
            pc = 0x00F1u; break;
        case 0x0028u:
            vm->cpu.ip = 0x0028u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x002Bu; break;
        case 0x002Bu:
            vm->cpu.ip = 0x002Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x002Du; break;
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0030u; break;
        case 0x0030u:
            vm->cpu.ip = 0x0030u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0031u; break;
        case 0x0031u:
            vm->cpu.ip = 0x0031u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0033u; break;
        case 0x0033u:
            vm->cpu.ip = 0x0033u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0034u; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x0038u; break;
        case 0x0038u:
            vm->cpu.ip = 0x0038u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0039u; break;
        case 0x0039u:
            vm->cpu.ip = 0x0039u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x003Au; break;
        case 0x003Au:
            vm->cpu.ip = 0x003Au;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x003Du; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            st = pr_vm_call_far(vm, 0x0043u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0043u:
            vm->cpu.ip = 0x0043u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0046u; break;
        case 0x0046u:
            vm->cpu.ip = 0x0046u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x004Au; break;
        case 0x004Au:
            vm->cpu.ip = 0x004Au;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x004Bu; break;
        case 0x004Bu:
            vm->cpu.ip = 0x004Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x004Eu; break;
        case 0x004Eu:
            vm->cpu.ip = 0x004Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x004Fu; break;
        case 0x004Fu:
            vm->cpu.ip = 0x004Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD7u));
            pc = 0x0053u; break;
        case 0x0053u:
            vm->cpu.ip = 0x0053u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            st = pr_vm_call_far(vm, 0x005Eu, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x005Eu:
            vm->cpu.ip = 0x005Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0061u; break;
        case 0x0061u:
            vm->cpu.ip = 0x0061u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0063u; break;
        case 0x0063u:
            vm->cpu.ip = 0x0063u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0065u; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0067u; break;
        case 0x0067u:
            vm->cpu.ip = 0x0067u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0069u; break;
        case 0x0069u:
            vm->cpu.ip = 0x0069u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x006Au; break;
        case 0x006Au:
            vm->cpu.ip = 0x006Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCD7u));
            pc = 0x006Eu; break;
        case 0x006Eu:
            vm->cpu.ip = 0x006Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x006Fu; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0074u; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            st = pr_vm_call_far(vm, 0x0079u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0079u:
            vm->cpu.ip = 0x0079u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x007Bu; break;
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x007Fu; break;
        case 0x007Fu:
            vm->cpu.ip = 0x007Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            st = pr_vm_call_far(vm, 0x008Au, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x008Au:
            vm->cpu.ip = 0x008Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x008Du; break;
        case 0x008Du:
            vm->cpu.ip = 0x008Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x008Fu; break;
        case 0x008Fu:
            vm->cpu.ip = 0x008Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0093u; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBD7u));
            pc = 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0098u; break;
        case 0x0098u:
            vm->cpu.ip = 0x0098u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0099u; break;
        case 0x0099u:
            vm->cpu.ip = 0x0099u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x009Du; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x009Fu; break;
        case 0x009Fu:
            vm->cpu.ip = 0x009Fu;
            st = pr_vm_call_far(vm, 0x00A4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00A8u; break;
        case 0x00A8u:
            vm->cpu.ip = 0x00A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            st = pr_vm_call_far(vm, 0x00AEu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00AEu:
            vm->cpu.ip = 0x00AEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD7u));
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            st = pr_vm_call_far(vm, 0x00B9u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00B9u:
            vm->cpu.ip = 0x00B9u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x00BCu; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00BEu; break;
        case 0x00BEu:
            vm->cpu.ip = 0x00BEu;
            st = pr_vm_call_far(vm, 0x00C3u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCD7u));
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00C9u; break;
        case 0x00C9u:
            vm->cpu.ip = 0x00C9u;
            st = pr_vm_call_far(vm, 0x00CEu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            st = pr_vm_call_far(vm, 0x00D3u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00D6u; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x00D9u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00DAu; break;
        case 0x00DAu:
            vm->cpu.ip = 0x00DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            st = pr_vm_call_far(vm, 0x00E0u, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00E0u:
            vm->cpu.ip = 0x00E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00E3u; break;
        case 0x00E3u:
            vm->cpu.ip = 0x00E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x00E8u; break;
        case 0x00E8u:
            vm->cpu.ip = 0x00E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00E9u; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00ECu; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            st = pr_vm_call_far(vm, 0x00F1u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03d2_0004(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03D2u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03d2_0004(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
