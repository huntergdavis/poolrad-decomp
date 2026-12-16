#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C6_04BE: canonical_seg=0x03C6 entry=0x04BE reachable_end=0x052B (109 code B, 109 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_04be(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x04BEu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x04BFu; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            pc = pr_cc_l(&vm->cpu) ? 0x0519u : 0x04C7u; break;
        case 0x04C7u:
            vm->cpu.ip = 0x04C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x31u); }
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pc = pr_cc_g(&vm->cpu) ? 0x0519u : 0x04CDu; break;
        case 0x04CDu:
            vm->cpu.ip = 0x04CDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            pc = pr_cc_l(&vm->cpu) ? 0x0519u : 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x18u); }
            pc = 0x04D7u; break;
        case 0x04D7u:
            vm->cpu.ip = 0x04D7u;
            pc = pr_cc_g(&vm->cpu) ? 0x0519u : 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            pr_vm_cbw(vm);
            pc = 0x04DDu; break;
        case 0x04DDu:
            vm->cpu.ip = 0x04DDu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x04E2u; break;
        case 0x04E2u:
            vm->cpu.ip = 0x04E2u;
            pr_vm_cbw(vm);
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x04ECu; break;
        case 0x04ECu:
            vm->cpu.ip = 0x04ECu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x04EEu; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x04F4u; break;
        case 0x04F4u:
            vm->cpu.ip = 0x04F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04F7u; break;
        case 0x04F7u:
            vm->cpu.ip = 0x04F7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x04FDu; break;
        case 0x04FDu:
            vm->cpu.ip = 0x04FDu;
            pr_vm_cbw(vm);
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            pr_vm_cbw(vm);
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x0507u; break;
        case 0x0507u:
            vm->cpu.ip = 0x0507u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0509u; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x050Bu; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x050Du; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x60DBu))));
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            pc = 0x0527u; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0520u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0523u; break;
        case 0x0523u:
            vm->cpu.ip = 0x0523u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0527u; break;
        case 0x0527u:
            vm->cpu.ip = 0x0527u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_04be(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_04be(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
