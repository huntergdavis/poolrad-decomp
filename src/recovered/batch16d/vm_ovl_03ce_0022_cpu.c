#include "poolrad/batch16d_vm.h"

/* OVL_03CE_0022: canonical_seg=0x03CE entry=0x0022 reachable_end=0x00F1 (207 code B, 207 bound B) */
pr_vm_status pr_vm_body_ovl_03ce_0022(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0022u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0022u:
            vm->cpu.ip = 0x0022u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0023u; break;
        case 0x0023u:
            vm->cpu.ip = 0x0023u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0025u; break;
        case 0x0025u:
            vm->cpu.ip = 0x0025u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0108u));
            pc = 0x0029u; break;
        case 0x0029u:
            vm->cpu.ip = 0x0029u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x002Cu; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x002Du; break;
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x002Eu; break;
        case 0x002Eu:
            vm->cpu.ip = 0x002Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0032u; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0033u; break;
        case 0x0033u:
            vm->cpu.ip = 0x0033u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0034u; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0037u; break;
        case 0x0037u:
            vm->cpu.ip = 0x0037u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0038u; break;
        case 0x0038u:
            vm->cpu.ip = 0x0038u;
            st = pr_vm_call_far(vm, 0x003Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pc = pr_cc_be(&vm->cpu) ? 0x0064u : 0x0043u; break;
        case 0x0043u:
            vm->cpu.ip = 0x0043u;
            st = pr_vm_call_far(vm, 0x0048u, 0x0464u, 0x00FFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            vm->cpu.di = (uint16_t)(0x8608u);
            pc = 0x004Bu; break;
        case 0x004Bu:
            vm->cpu.ip = 0x004Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x0050u; break;
        case 0x0050u:
            vm->cpu.ip = 0x0050u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0052u; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            st = pr_vm_call_far(vm, 0x005Au, 0x0AF8u, 0x0919u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x005Au:
            vm->cpu.ip = 0x005Au;
            st = pr_vm_call_far(vm, 0x005Fu, 0x0AF8u, 0x084Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            st = pr_vm_call_far(vm, 0x0064u, 0x0899u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0064u:
            vm->cpu.ip = 0x0064u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x006Au; break;
        case 0x006Au:
            vm->cpu.ip = 0x006Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x006Eu; break;
        case 0x006Eu:
            vm->cpu.ip = 0x006Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0072u; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0074u; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0077u; break;
        case 0x0077u:
            vm->cpu.ip = 0x0077u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0079u; break;
        case 0x0079u:
            vm->cpu.ip = 0x0079u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x007Au; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x007Du; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            st = pr_vm_call_far(vm, 0x0088u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u))));
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x0096u; break;
        case 0x0096u:
            vm->cpu.ip = 0x0096u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00A3u; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x00ABu; break;
        case 0x00ABu:
            vm->cpu.ip = 0x00ABu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x00AFu; break;
        case 0x00AFu:
            vm->cpu.ip = 0x00AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E52u)));
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E54u))));
            pc = 0x00B6u; break;
        case 0x00B6u:
            vm->cpu.ip = 0x00B6u;
            pc = pr_cc_e(&vm->cpu) ? 0x00DBu : 0x00B8u; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu)));
            pc = 0x00BCu; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00C2u; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u)));
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5E52u)));
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00D2u; break;
        case 0x00D2u:
            vm->cpu.ip = 0x00D2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu)));
            pc = 0x00D6u; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            st = pr_vm_call_far(vm, 0x00DBu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00E0u; break;
        case 0x00E0u:
            vm->cpu.ip = 0x00E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            st = pr_vm_call_far(vm, 0x00E6u, 0x0464u, 0x2595u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            st = pr_vm_call_far(vm, 0x00EBu, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x00EDu; break;
        case 0x00EDu:
            vm->cpu.ip = 0x00EDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x00EEu; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03ce_0022(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03CEu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03ce_0022(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
