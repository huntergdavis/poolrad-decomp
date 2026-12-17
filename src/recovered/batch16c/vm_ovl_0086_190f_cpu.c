#include "poolrad/batch16c_vm.h"

/* OVL_0086_190F: canonical_seg=0x0086 entry=0x190F reachable_end=0x19C2 (179 code B, 180 bound B) */
pr_vm_status pr_vm_body_ovl_0086_190f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x190Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x190Fu:
            vm->cpu.ip = 0x190Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1910u; break;
        case 0x1910u:
            vm->cpu.ip = 0x1910u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1912u; break;
        case 0x1912u:
            vm->cpu.ip = 0x1912u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x1915u; break;
        case 0x1915u:
            vm->cpu.ip = 0x1915u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1919u; break;
        case 0x1919u:
            vm->cpu.ip = 0x1919u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x191Eu; break;
        case 0x191Eu:
            vm->cpu.ip = 0x191Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4844u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1921u; break;
        case 0x1921u:
            vm->cpu.ip = 0x1921u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(0x00u));
            pc = 0x1926u; break;
        case 0x1926u:
            vm->cpu.ip = 0x1926u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1929u; break;
        case 0x1929u:
            vm->cpu.ip = 0x1929u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x192Du; break;
        case 0x192Du:
            vm->cpu.ip = 0x192Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1930u; break;
        case 0x1930u:
            vm->cpu.ip = 0x1930u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1933u; break;
        case 0x1933u:
            vm->cpu.ip = 0x1933u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1936u; break;
        case 0x1936u:
            vm->cpu.ip = 0x1936u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1939u; break;
        case 0x1939u:
            vm->cpu.ip = 0x1939u;
            pc = pr_cc_e(&vm->cpu) ? 0x199Bu : 0x193Bu; break;
        case 0x193Bu:
            vm->cpu.ip = 0x193Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x193Eu; break;
        case 0x193Eu:
            vm->cpu.ip = 0x193Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x009Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Eu); }
            pc = 0x1944u; break;
        case 0x1944u:
            vm->cpu.ip = 0x1944u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1986u : 0x1946u; break;
        case 0x1946u:
            vm->cpu.ip = 0x1946u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4844u))));
            pc = 0x1949u; break;
        case 0x1949u:
            vm->cpu.ip = 0x1949u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x194Cu; break;
        case 0x194Cu:
            vm->cpu.ip = 0x194Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu)));
            pc = 0x1951u; break;
        case 0x1951u:
            vm->cpu.ip = 0x1951u;
            pc = pr_cc_b(&vm->cpu) ? 0x1986u : 0x1953u; break;
        case 0x1953u:
            vm->cpu.ip = 0x1953u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1956u; break;
        case 0x1956u:
            vm->cpu.ip = 0x1956u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x195Bu; break;
        case 0x195Bu:
            vm->cpu.ip = 0x195Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x195Du; break;
        case 0x195Du:
            vm->cpu.ip = 0x195Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x195Fu; break;
        case 0x195Fu:
            vm->cpu.ip = 0x195Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4844u))));
            pc = 0x1962u; break;
        case 0x1962u:
            vm->cpu.ip = 0x1962u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1964u; break;
        case 0x1964u:
            vm->cpu.ip = 0x1964u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1966u; break;
        case 0x1966u:
            vm->cpu.ip = 0x1966u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4844u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1969u; break;
        case 0x1969u:
            vm->cpu.ip = 0x1969u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6C94u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x196Du; break;
        case 0x196Du:
            vm->cpu.ip = 0x196Du;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1970u; break;
        case 0x1970u:
            vm->cpu.ip = 0x1970u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1973u; break;
        case 0x1973u:
            vm->cpu.ip = 0x1973u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x1976u; break;
        case 0x1976u:
            vm->cpu.ip = 0x1976u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1978u; break;
        case 0x1978u:
            vm->cpu.ip = 0x1978u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x197Au; break;
        case 0x197Au:
            vm->cpu.ip = 0x197Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x197Cu; break;
        case 0x197Cu:
            vm->cpu.ip = 0x197Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x197Eu; break;
        case 0x197Eu:
            vm->cpu.ip = 0x197Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.cx));
            pc = 0x1982u; break;
        case 0x1982u:
            vm->cpu.ip = 0x1982u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.bx));
            pc = 0x1986u; break;
        case 0x1986u:
            vm->cpu.ip = 0x1986u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1989u; break;
        case 0x1989u:
            vm->cpu.ip = 0x1989u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x198Eu; break;
        case 0x198Eu:
            vm->cpu.ip = 0x198Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1993u; break;
        case 0x1993u:
            vm->cpu.ip = 0x1993u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1996u; break;
        case 0x1996u:
            vm->cpu.ip = 0x1996u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1999u; break;
        case 0x1999u:
            vm->cpu.ip = 0x1999u;
            pc = 0x1933u; break;
        case 0x199Bu:
            vm->cpu.ip = 0x199Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x199Eu; break;
        case 0x199Eu:
            vm->cpu.ip = 0x199Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x199Fu; break;
        case 0x199Fu:
            vm->cpu.ip = 0x199Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19A1u; break;
        case 0x19A1u:
            vm->cpu.ip = 0x19A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19A2u; break;
        case 0x19A2u:
            vm->cpu.ip = 0x19A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19A4u; break;
        case 0x19A4u:
            vm->cpu.ip = 0x19A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19A5u; break;
        case 0x19A5u:
            vm->cpu.ip = 0x19A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19A7u; break;
        case 0x19A7u:
            vm->cpu.ip = 0x19A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19A8u; break;
        case 0x19A8u:
            vm->cpu.ip = 0x19A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19AAu; break;
        case 0x19AAu:
            vm->cpu.ip = 0x19AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19ABu; break;
        case 0x19ABu:
            vm->cpu.ip = 0x19ABu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x19AEu; break;
        case 0x19AEu:
            vm->cpu.ip = 0x19AEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x19AFu; break;
        case 0x19AFu:
            vm->cpu.ip = 0x19AFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19B0u; break;
        case 0x19B0u:
            vm->cpu.ip = 0x19B0u;
            vm->cpu.di = (uint16_t)(0x1904u);
            pc = 0x19B3u; break;
        case 0x19B3u:
            vm->cpu.ip = 0x19B3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19B4u; break;
        case 0x19B4u:
            vm->cpu.ip = 0x19B4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19B5u; break;
        case 0x19B5u:
            vm->cpu.ip = 0x19B5u;
            st = pr_vm_call_far(vm, 0x19BAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19BAu:
            vm->cpu.ip = 0x19BAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19BBu; break;
        case 0x19BBu:
            vm->cpu.ip = 0x19BBu;
            st = pr_vm_call_near(vm, 0x19BEu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19BEu:
            vm->cpu.ip = 0x19BEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x19C0u; break;
        case 0x19C0u:
            vm->cpu.ip = 0x19C0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x19C1u; break;
        case 0x19C1u:
            vm->cpu.ip = 0x19C1u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_190f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_190f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
