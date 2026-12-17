#include "poolrad/batch16b_vm.h"

/* OVL_005E_39D2: canonical_seg=0x005E entry=0x39D2 reachable_end=0x3A86 (180 code B, 180 bound B) */
pr_vm_status pr_vm_body_ovl_005e_39d2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x39D2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x39D2u:
            vm->cpu.ip = 0x39D2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x39D3u; break;
        case 0x39D3u:
            vm->cpu.ip = 0x39D3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x39D5u; break;
        case 0x39D5u:
            vm->cpu.ip = 0x39D5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x39D8u; break;
        case 0x39D8u:
            vm->cpu.ip = 0x39D8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6823u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x39DDu; break;
        case 0x39DDu:
            vm->cpu.ip = 0x39DDu;
            pc = pr_cc_e(&vm->cpu) ? 0x39E2u : 0x39DFu; break;
        case 0x39DFu:
            vm->cpu.ip = 0x39DFu;
            pc = 0x3A80u; break;
        case 0x39E2u:
            vm->cpu.ip = 0x39E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x39E5u; break;
        case 0x39E5u:
            vm->cpu.ip = 0x39E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x39EAu; break;
        case 0x39EAu:
            vm->cpu.ip = 0x39EAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x39EEu; break;
        case 0x39EEu:
            vm->cpu.ip = 0x39EEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x39F4u; break;
        case 0x39F4u:
            vm->cpu.ip = 0x39F4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x39F9u : 0x39F6u; break;
        case 0x39F6u:
            vm->cpu.ip = 0x39F6u;
            pc = 0x3A80u; break;
        case 0x39F9u:
            vm->cpu.ip = 0x39F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x39FCu; break;
        case 0x39FCu:
            vm->cpu.ip = 0x39FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x3A01u; break;
        case 0x3A01u:
            vm->cpu.ip = 0x3A01u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x02u));
            pc = 0x3A06u; break;
        case 0x3A06u:
            vm->cpu.ip = 0x3A06u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A09u; break;
        case 0x3A09u:
            vm->cpu.ip = 0x3A09u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0114u), (uint8_t)(0x02u));
            pc = 0x3A0Fu; break;
        case 0x3A0Fu:
            vm->cpu.ip = 0x3A0Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A12u; break;
        case 0x3A12u:
            vm->cpu.ip = 0x3A12u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0116u), (uint8_t)(0x02u));
            pc = 0x3A18u; break;
        case 0x3A18u:
            vm->cpu.ip = 0x3A18u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A1Bu; break;
        case 0x3A1Bu:
            vm->cpu.ip = 0x3A1Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0118u), (uint8_t)(0x04u));
            pc = 0x3A21u; break;
        case 0x3A21u:
            vm->cpu.ip = 0x3A21u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A24u; break;
        case 0x3A24u:
            vm->cpu.ip = 0x3A24u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u), (uint8_t)(0x00u));
            pc = 0x3A2Au; break;
        case 0x3A2Au:
            vm->cpu.ip = 0x3A2Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3A2Du; break;
        case 0x3A2Du:
            vm->cpu.ip = 0x3A2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A30u; break;
        case 0x3A30u:
            vm->cpu.ip = 0x3A30u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x3A33u; break;
        case 0x3A33u:
            vm->cpu.ip = 0x3A33u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3A34u; break;
        case 0x3A34u:
            vm->cpu.ip = 0x3A34u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A35u; break;
        case 0x3A35u:
            vm->cpu.ip = 0x3A35u;
            vm->cpu.di = (uint16_t)(0x39C9u);
            pc = 0x3A38u; break;
        case 0x3A38u:
            vm->cpu.ip = 0x3A38u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3A39u; break;
        case 0x3A39u:
            vm->cpu.ip = 0x3A39u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A3Au; break;
        case 0x3A3Au:
            vm->cpu.ip = 0x3A3Au;
            st = pr_vm_call_far(vm, 0x3A3Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A3Fu:
            vm->cpu.ip = 0x3A3Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3A41u; break;
        case 0x3A41u:
            vm->cpu.ip = 0x3A41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A42u; break;
        case 0x3A42u:
            vm->cpu.ip = 0x3A42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3A44u; break;
        case 0x3A44u:
            vm->cpu.ip = 0x3A44u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A45u; break;
        case 0x3A45u:
            vm->cpu.ip = 0x3A45u;
            st = pr_vm_call_far(vm, 0x3A4Au, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A4Au:
            vm->cpu.ip = 0x3A4Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3A4Du; break;
        case 0x3A4Du:
            vm->cpu.ip = 0x3A4Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A50u; break;
        case 0x3A50u:
            vm->cpu.ip = 0x3A50u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A53u; break;
        case 0x3A53u:
            vm->cpu.ip = 0x3A53u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x3A58u; break;
        case 0x3A58u:
            vm->cpu.ip = 0x3A58u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x3A5Cu; break;
        case 0x3A5Cu:
            vm->cpu.ip = 0x3A5Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x3A60u; break;
        case 0x3A60u:
            vm->cpu.ip = 0x3A60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3A62u; break;
        case 0x3A62u:
            vm->cpu.ip = 0x3A62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A63u; break;
        case 0x3A63u:
            vm->cpu.ip = 0x3A63u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x3A65u; break;
        case 0x3A65u:
            vm->cpu.ip = 0x3A65u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x3A67u; break;
        case 0x3A67u:
            vm->cpu.ip = 0x3A67u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x3A68u; break;
        case 0x3A68u:
            vm->cpu.ip = 0x3A68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3A69u; break;
        case 0x3A69u:
            vm->cpu.ip = 0x3A69u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x3A6Cu; break;
        case 0x3A6Cu:
            vm->cpu.ip = 0x3A6Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3A6Du; break;
        case 0x3A6Du:
            vm->cpu.ip = 0x3A6Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3A6Eu; break;
        case 0x3A6Eu:
            vm->cpu.ip = 0x3A6Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3A6Fu; break;
        case 0x3A6Fu:
            vm->cpu.ip = 0x3A6Fu;
            st = pr_vm_call_near(vm, 0x3A72u, 0x1884u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A72u:
            vm->cpu.ip = 0x3A72u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3A75u; break;
        case 0x3A75u:
            vm->cpu.ip = 0x3A75u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3A78u; break;
        case 0x3A78u:
            vm->cpu.ip = 0x3A78u;
            st = pr_vm_call_far(vm, 0x3A7Du, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3A7Du:
            vm->cpu.ip = 0x3A7Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3A80u; break;
        case 0x3A80u:
            vm->cpu.ip = 0x3A80u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3A82u; break;
        case 0x3A82u:
            vm->cpu.ip = 0x3A82u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3A83u; break;
        case 0x3A83u:
            vm->cpu.ip = 0x3A83u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_39d2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_39d2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
