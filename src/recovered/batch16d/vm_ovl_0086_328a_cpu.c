#include "poolrad/batch16d_vm.h"

/* OVL_0086_328A: canonical_seg=0x0086 entry=0x328A reachable_end=0x3305 (123 code B, 144 bound B) */
pr_vm_status pr_vm_body_ovl_0086_328a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x328Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x328Au:
            vm->cpu.ip = 0x328Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x328Bu; break;
        case 0x328Bu:
            vm->cpu.ip = 0x328Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x328Du; break;
        case 0x328Du:
            vm->cpu.ip = 0x328Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x3290u; break;
        case 0x3290u:
            vm->cpu.ip = 0x3290u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x3293u; break;
        case 0x3293u:
            vm->cpu.ip = 0x3293u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x3295u; break;
        case 0x3295u:
            vm->cpu.ip = 0x3295u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3298u; break;
        case 0x3298u:
            vm->cpu.ip = 0x3298u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x329Cu; break;
        case 0x329Cu:
            vm->cpu.ip = 0x329Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x32A0u; break;
        case 0x32A0u:
            vm->cpu.ip = 0x32A0u;
            pc = 0x32A5u; break;
        case 0x32A2u:
            vm->cpu.ip = 0x32A2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x32A5u; break;
        case 0x32A5u:
            vm->cpu.ip = 0x32A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x32A8u; break;
        case 0x32A8u:
            vm->cpu.ip = 0x32A8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x32AAu; break;
        case 0x32AAu:
            vm->cpu.ip = 0x32AAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x32ADu; break;
        case 0x32ADu:
            vm->cpu.ip = 0x32ADu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x32AFu; break;
        case 0x32AFu:
            vm->cpu.ip = 0x32AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu))));
            pc = 0x32B3u; break;
        case 0x32B3u:
            vm->cpu.ip = 0x32B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x32B5u; break;
        case 0x32B5u:
            vm->cpu.ip = 0x32B5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu)));
            pc = 0x32B8u; break;
        case 0x32B8u:
            vm->cpu.ip = 0x32B8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x32C0u : 0x32BAu; break;
        case 0x32BAu:
            vm->cpu.ip = 0x32BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x32BDu; break;
        case 0x32BDu:
            vm->cpu.ip = 0x32BDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x32C0u; break;
        case 0x32C0u:
            vm->cpu.ip = 0x32C0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x32C4u; break;
        case 0x32C4u:
            vm->cpu.ip = 0x32C4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x32A2u : 0x32C6u; break;
        case 0x32C6u:
            vm->cpu.ip = 0x32C6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x32CAu; break;
        case 0x32CAu:
            vm->cpu.ip = 0x32CAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x32CEu : 0x32CCu; break;
        case 0x32CCu:
            vm->cpu.ip = 0x32CCu;
            pc = 0x32FFu; break;
        case 0x32CEu:
            vm->cpu.ip = 0x32CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x32D1u; break;
        case 0x32D1u:
            vm->cpu.ip = 0x32D1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x32D3u; break;
        case 0x32D3u:
            vm->cpu.ip = 0x32D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x32D6u; break;
        case 0x32D6u:
            vm->cpu.ip = 0x32D6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x32D8u; break;
        case 0x32D8u:
            vm->cpu.ip = 0x32D8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu), (uint8_t)(0x00u));
            pc = 0x32DDu; break;
        case 0x32DDu:
            vm->cpu.ip = 0x32DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x32E0u; break;
        case 0x32E0u:
            vm->cpu.ip = 0x32E0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0030u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x32E4u; break;
        case 0x32E4u:
            vm->cpu.ip = 0x32E4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x32E7u; break;
        case 0x32E7u:
            vm->cpu.ip = 0x32E7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0030u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xD2u); }
            pc = 0x32ECu; break;
        case 0x32ECu:
            vm->cpu.ip = 0x32ECu;
            pc = pr_cc_ae(&vm->cpu) ? 0x32FFu : 0x32EEu; break;
        case 0x32EEu:
            vm->cpu.ip = 0x32EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x32F1u; break;
        case 0x32F1u:
            vm->cpu.ip = 0x32F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x32F4u; break;
        case 0x32F4u:
            vm->cpu.ip = 0x32F4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x32F7u; break;
        case 0x32F7u:
            vm->cpu.ip = 0x32F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x32FAu; break;
        case 0x32FAu:
            vm->cpu.ip = 0x32FAu;
            st = pr_vm_call_far(vm, 0x32FFu, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x32FFu:
            vm->cpu.ip = 0x32FFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3301u; break;
        case 0x3301u:
            vm->cpu.ip = 0x3301u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3302u; break;
        case 0x3302u:
            vm->cpu.ip = 0x3302u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_328a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_328a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
