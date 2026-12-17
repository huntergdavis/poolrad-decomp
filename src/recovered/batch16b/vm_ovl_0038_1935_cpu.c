#include "poolrad/batch16b_vm.h"

/* OVL_0038_1935: canonical_seg=0x0038 entry=0x1935 reachable_end=0x19D9 (164 code B, 164 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1935(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1935u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1935u:
            vm->cpu.ip = 0x1935u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1936u; break;
        case 0x1936u:
            vm->cpu.ip = 0x1936u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1938u; break;
        case 0x1938u:
            vm->cpu.ip = 0x1938u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x193Bu; break;
        case 0x193Bu:
            vm->cpu.ip = 0x193Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x193Eu; break;
        case 0x193Eu:
            vm->cpu.ip = 0x193Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1943u; break;
        case 0x1943u:
            vm->cpu.ip = 0x1943u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1947u; break;
        case 0x1947u:
            vm->cpu.ip = 0x1947u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x194Bu; break;
        case 0x194Bu:
            vm->cpu.ip = 0x194Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x194Eu; break;
        case 0x194Eu:
            vm->cpu.ip = 0x194Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x1952u; break;
        case 0x1952u:
            vm->cpu.ip = 0x1952u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1956u; break;
        case 0x1956u:
            vm->cpu.ip = 0x1956u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x13u); }
            pc = 0x195Bu; break;
        case 0x195Bu:
            vm->cpu.ip = 0x195Bu;
            pc = pr_cc_ae(&vm->cpu) ? 0x19D3u : 0x195Du; break;
        case 0x195Du:
            vm->cpu.ip = 0x195Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1960u; break;
        case 0x1960u:
            vm->cpu.ip = 0x1960u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1963u; break;
        case 0x1963u:
            vm->cpu.ip = 0x1963u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Au));
            pc = 0x1965u; break;
        case 0x1965u:
            vm->cpu.ip = 0x1965u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1966u; break;
        case 0x1966u:
            vm->cpu.ip = 0x1966u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1968u; break;
        case 0x1968u:
            vm->cpu.ip = 0x1968u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1969u; break;
        case 0x1969u:
            vm->cpu.ip = 0x1969u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x196Du; break;
        case 0x196Du:
            vm->cpu.ip = 0x196Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1971u; break;
        case 0x1971u:
            vm->cpu.ip = 0x1971u;
            st = pr_vm_call_far(vm, 0x1976u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1976u:
            vm->cpu.ip = 0x1976u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1977u; break;
        case 0x1977u:
            vm->cpu.ip = 0x1977u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1979u; break;
        case 0x1979u:
            vm->cpu.ip = 0x1979u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x197Au; break;
        case 0x197Au:
            vm->cpu.ip = 0x197Au;
            st = pr_vm_call_far(vm, 0x197Fu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x197Fu:
            vm->cpu.ip = 0x197Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1983u; break;
        case 0x1983u:
            vm->cpu.ip = 0x1983u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1987u; break;
        case 0x1987u:
            vm->cpu.ip = 0x1987u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Au));
            pc = 0x1989u; break;
        case 0x1989u:
            vm->cpu.ip = 0x1989u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x198Au; break;
        case 0x198Au:
            vm->cpu.ip = 0x198Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x198Cu; break;
        case 0x198Cu:
            vm->cpu.ip = 0x198Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x198Du; break;
        case 0x198Du:
            vm->cpu.ip = 0x198Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x198Fu; break;
        case 0x198Fu:
            vm->cpu.ip = 0x198Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1990u; break;
        case 0x1990u:
            vm->cpu.ip = 0x1990u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1992u; break;
        case 0x1992u:
            vm->cpu.ip = 0x1992u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1993u; break;
        case 0x1993u:
            vm->cpu.ip = 0x1993u;
            st = pr_vm_call_far(vm, 0x1998u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1998u:
            vm->cpu.ip = 0x1998u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Au));
            pc = 0x199Au; break;
        case 0x199Au:
            vm->cpu.ip = 0x199Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x199Bu; break;
        case 0x199Bu:
            vm->cpu.ip = 0x199Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x199Fu; break;
        case 0x199Fu:
            vm->cpu.ip = 0x199Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x19A3u; break;
        case 0x19A3u:
            vm->cpu.ip = 0x19A3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x19A5u; break;
        case 0x19A5u:
            vm->cpu.ip = 0x19A5u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x19A7u; break;
        case 0x19A7u:
            vm->cpu.ip = 0x19A7u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x19A8u; break;
        case 0x19A8u:
            vm->cpu.ip = 0x19A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19A9u; break;
        case 0x19A9u:
            vm->cpu.ip = 0x19A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19ABu; break;
        case 0x19ABu:
            vm->cpu.ip = 0x19ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19ACu; break;
        case 0x19ACu:
            vm->cpu.ip = 0x19ACu;
            st = pr_vm_call_far(vm, 0x19B1u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19B1u:
            vm->cpu.ip = 0x19B1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x19B5u; break;
        case 0x19B5u:
            vm->cpu.ip = 0x19B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x19B9u; break;
        case 0x19B9u:
            vm->cpu.ip = 0x19B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x19BCu; break;
        case 0x19BCu:
            vm->cpu.ip = 0x19BCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x19BDu; break;
        case 0x19BDu:
            vm->cpu.ip = 0x19BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19BEu; break;
        case 0x19BEu:
            vm->cpu.ip = 0x19BEu;
            vm->cpu.di = (uint16_t)(0x1928u);
            pc = 0x19C1u; break;
        case 0x19C1u:
            vm->cpu.ip = 0x19C1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19C2u; break;
        case 0x19C2u:
            vm->cpu.ip = 0x19C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19C3u; break;
        case 0x19C3u:
            vm->cpu.ip = 0x19C3u;
            st = pr_vm_call_far(vm, 0x19C8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19C8u:
            vm->cpu.ip = 0x19C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x19CAu; break;
        case 0x19CAu:
            vm->cpu.ip = 0x19CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19CBu; break;
        case 0x19CBu:
            vm->cpu.ip = 0x19CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19CDu; break;
        case 0x19CDu:
            vm->cpu.ip = 0x19CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19CEu; break;
        case 0x19CEu:
            vm->cpu.ip = 0x19CEu;
            st = pr_vm_call_far(vm, 0x19D3u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19D3u:
            vm->cpu.ip = 0x19D3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x19D5u; break;
        case 0x19D5u:
            vm->cpu.ip = 0x19D5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1935(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1935(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
