#include "poolrad/batch16b_vm.h"

/* OVL_0038_0A65: canonical_seg=0x0038 entry=0x0A65 reachable_end=0x0B11 (172 code B, 182 bound B) */
pr_vm_status pr_vm_body_ovl_0038_0a65(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0A65u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0A66u; break;
        case 0x0A66u:
            vm->cpu.ip = 0x0A66u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0A68u; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0A73u; break;
        case 0x0A73u:
            vm->cpu.ip = 0x0A73u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A78u; break;
        case 0x0A78u:
            vm->cpu.ip = 0x0A78u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A9Au : 0x0A7Au; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0A80u; break;
        case 0x0A80u:
            vm->cpu.ip = 0x0A80u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0A83u; break;
        case 0x0A83u:
            vm->cpu.ip = 0x0A83u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A84u; break;
        case 0x0A84u:
            vm->cpu.ip = 0x0A84u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A85u; break;
        case 0x0A85u:
            vm->cpu.ip = 0x0A85u;
            vm->cpu.di = (uint16_t)(0x0A59u);
            pc = 0x0A88u; break;
        case 0x0A88u:
            vm->cpu.ip = 0x0A88u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A89u; break;
        case 0x0A89u:
            vm->cpu.ip = 0x0A89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A8Au; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            st = pr_vm_call_far(vm, 0x0A8Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A8Fu:
            vm->cpu.ip = 0x0A8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A95u; break;
        case 0x0A95u:
            vm->cpu.ip = 0x0A95u;
            st = pr_vm_call_far(vm, 0x0A9Au, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Au:
            vm->cpu.ip = 0x0A9Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0A9Du; break;
        case 0x0A9Du:
            vm->cpu.ip = 0x0A9Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0AA2u; break;
        case 0x0AA2u:
            vm->cpu.ip = 0x0AA2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint8_t)(0x00u));
            pc = 0x0AA7u; break;
        case 0x0AA7u:
            vm->cpu.ip = 0x0AA7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AAAu; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0AAFu; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x00u));
            pc = 0x0AB4u; break;
        case 0x0AB4u:
            vm->cpu.ip = 0x0AB4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0ABAu; break;
        case 0x0ABAu:
            vm->cpu.ip = 0x0ABAu;
            st = pr_vm_call_far(vm, 0x0ABFu, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ABFu:
            vm->cpu.ip = 0x0ABFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AC2u; break;
        case 0x0AC2u:
            vm->cpu.ip = 0x0AC2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x34u); }
            pc = 0x0AC8u; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pc = pr_cc_be(&vm->cpu) ? 0x0AD5u : 0x0ACAu; break;
        case 0x0ACAu:
            vm->cpu.ip = 0x0ACAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            pc = 0x0ADEu; break;
        case 0x0AD5u:
            vm->cpu.ip = 0x0AD5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AD8u; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0112u), (uint8_t)(0x32u));
            pc = 0x0ADEu; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AE1u; break;
        case 0x0AE1u:
            vm->cpu.ip = 0x0AE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0112u))));
            pc = 0x0AE6u; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0AF4u; break;
        case 0x0AF4u:
            vm->cpu.ip = 0x0AF4u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B0Bu : 0x0AFAu; break;
        case 0x0AFAu:
            vm->cpu.ip = 0x0AFAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B0Bu : 0x0B00u; break;
        case 0x0B00u:
            vm->cpu.ip = 0x0B00u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0B03u; break;
        case 0x0B03u:
            vm->cpu.ip = 0x0B03u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0B06u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            st = pr_vm_call_far(vm, 0x0B0Bu, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0B0Du; break;
        case 0x0B0Du:
            vm->cpu.ip = 0x0B0Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_0a65(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_0a65(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
