#include "poolrad/batch16b_vm.h"

/* OVL_005E_0191: canonical_seg=0x005E entry=0x0191 reachable_end=0x0232 (161 code B, 360 bound B) */
pr_vm_status pr_vm_body_ovl_005e_0191(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0191u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0191u:
            vm->cpu.ip = 0x0191u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0192u; break;
        case 0x0192u:
            vm->cpu.ip = 0x0192u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0197u; break;
        case 0x0197u:
            vm->cpu.ip = 0x0197u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x019Cu; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0114u))));
            pc = 0x01A3u; break;
        case 0x01A3u:
            vm->cpu.ip = 0x01A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x01A7u; break;
        case 0x01A7u:
            vm->cpu.ip = 0x01A7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01A9u; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0116u))));
            pc = 0x01B3u; break;
        case 0x01B3u:
            vm->cpu.ip = 0x01B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            st = pr_vm_call_far(vm, 0x01B9u, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01B9u:
            vm->cpu.ip = 0x01B9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x01BDu; break;
        case 0x01BDu:
            vm->cpu.ip = 0x01BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x01C2u; break;
        case 0x01C2u:
            vm->cpu.ip = 0x01C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x01C5u; break;
        case 0x01C5u:
            vm->cpu.ip = 0x01C5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0118u))));
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_vm_cbw(vm);
            pc = 0x01CDu; break;
        case 0x01CDu:
            vm->cpu.ip = 0x01CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6818u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x01D7u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            pc = pr_cc_ae(&vm->cpu) ? 0x01DEu : 0x01D9u; break;
        case 0x01D9u:
            vm->cpu.ip = 0x01D9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(0x00u));
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x01E1u; break;
        case 0x01E1u:
            vm->cpu.ip = 0x01E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x01E4u; break;
        case 0x01E4u:
            vm->cpu.ip = 0x01E4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x01E7u; break;
        case 0x01E7u:
            vm->cpu.ip = 0x01E7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x01EAu; break;
        case 0x01EAu:
            vm->cpu.ip = 0x01EAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01EBu; break;
        case 0x01EBu:
            vm->cpu.ip = 0x01EBu;
            st = pr_vm_call_near(vm, 0x01EEu, 0x2574u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x01F0u; break;
        case 0x01F0u:
            vm->cpu.ip = 0x01F0u;
            pc = pr_cc_e(&vm->cpu) ? 0x020Du : 0x01F2u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x01F5u; break;
        case 0x01F5u:
            vm->cpu.ip = 0x01F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Cu))));
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            pr_vm_cbw(vm);
            pc = 0x01FBu; break;
        case 0x01FBu:
            vm->cpu.ip = 0x01FBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0200u; break;
        case 0x0200u:
            vm->cpu.ip = 0x0200u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0203u; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6818u))));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0208u; break;
        case 0x0208u:
            vm->cpu.ip = 0x0208u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x00u));
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0215u; break;
        case 0x0215u:
            vm->cpu.ip = 0x0215u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            st = pr_vm_call_far(vm, 0x0220u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0222u; break;
        case 0x0222u:
            vm->cpu.ip = 0x0222u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            st = pr_vm_call_far(vm, 0x022Eu, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x022Fu; break;
        case 0x022Fu:
            vm->cpu.ip = 0x022Fu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_0191(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_0191(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
