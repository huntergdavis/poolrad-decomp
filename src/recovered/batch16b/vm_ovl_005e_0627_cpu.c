#include "poolrad/batch16b_vm.h"

/* OVL_005E_0627: canonical_seg=0x005E entry=0x0627 reachable_end=0x0712 (235 code B, 235 bound B) */
pr_vm_status pr_vm_body_ovl_005e_0627(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0627u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0628u; break;
        case 0x0628u:
            vm->cpu.ip = 0x0628u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0630u; break;
        case 0x0630u:
            vm->cpu.ip = 0x0630u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0633u; break;
        case 0x0633u:
            vm->cpu.ip = 0x0633u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0635u; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            st = pr_vm_call_far(vm, 0x063Bu, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x063Bu:
            vm->cpu.ip = 0x063Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0641u; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0644u; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0649u; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            pc = pr_cc_be(&vm->cpu) ? 0x064Eu : 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            pc = 0x070Cu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0651u; break;
        case 0x0651u:
            vm->cpu.ip = 0x0651u;
            pc = 0x0656u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x065Fu; break;
        case 0x065Fu:
            vm->cpu.ip = 0x065Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0664u : 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pc = 0x0701u; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DE4u))));
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0675u; break;
        case 0x0675u:
            vm->cpu.ip = 0x0675u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0677u; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x067Bu; break;
        case 0x067Bu:
            vm->cpu.ip = 0x067Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0685u; break;
        case 0x0685u:
            vm->cpu.ip = 0x0685u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x068Du; break;
        case 0x068Du:
            vm->cpu.ip = 0x068Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0007u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0692u; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            pc = pr_cc_e(&vm->cpu) ? 0x0701u : 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x069Au; break;
        case 0x069Au:
            vm->cpu.ip = 0x069Au;
            st = pr_vm_call_far(vm, 0x069Fu, 0x00BAu, 0x0B73u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0701u : 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06A6u; break;
        case 0x06A6u:
            vm->cpu.ip = 0x06A6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            st = pr_vm_call_far(vm, 0x06AEu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06AEu:
            vm->cpu.ip = 0x06AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06AFu; break;
        case 0x06AFu:
            vm->cpu.ip = 0x06AFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06B5u; break;
        case 0x06B5u:
            vm->cpu.ip = 0x06B5u;
            st = pr_vm_call_far(vm, 0x06BAu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06BAu:
            vm->cpu.ip = 0x06BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06BBu; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06BEu; break;
        case 0x06BEu:
            vm->cpu.ip = 0x06BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            st = pr_vm_call_far(vm, 0x06C6u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x06C9u; break;
        case 0x06C9u:
            vm->cpu.ip = 0x06C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x06CEu; break;
        case 0x06CEu:
            vm->cpu.ip = 0x06CEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint8_t)(0x00u));
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06DFu; break;
        case 0x06DFu:
            vm->cpu.ip = 0x06DFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06E0u; break;
        case 0x06E0u:
            vm->cpu.ip = 0x06E0u;
            st = pr_vm_call_near(vm, 0x06E3u, 0x17F6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06ECu; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06F1u; break;
        case 0x06F1u:
            vm->cpu.ip = 0x06F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x06F4u; break;
        case 0x06F4u:
            vm->cpu.ip = 0x06F4u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x06F6u; break;
        case 0x06F6u:
            vm->cpu.ip = 0x06F6u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06F8u; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x06FBu; break;
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06FCu; break;
        case 0x06FCu:
            vm->cpu.ip = 0x06FCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            st = pr_vm_call_near(vm, 0x0701u, 0x1884u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0701u:
            vm->cpu.ip = 0x0701u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0704u; break;
        case 0x0704u:
            vm->cpu.ip = 0x0704u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pc = pr_cc_e(&vm->cpu) ? 0x070Cu : 0x0709u; break;
        case 0x0709u:
            vm->cpu.ip = 0x0709u;
            pc = 0x0653u; break;
        case 0x070Cu:
            vm->cpu.ip = 0x070Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x070Fu; break;
        case 0x070Fu:
            vm->cpu.ip = 0x070Fu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_0627(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_0627(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
