#include "poolrad/recovered/batch8a_vm.h"

/* RES_00BA_2199: canonical_seg=0x00BA entry=0x2199 reachable_end=0x2208 (111 code B, 143 bound B) */
pr_vm_status pr_vm_body_res_00ba_2199(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2199u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2199u:
            vm->cpu.ip = 0x2199u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x219Au; break;
        case 0x219Au:
            vm->cpu.ip = 0x219Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x219Cu; break;
        case 0x219Cu:
            vm->cpu.ip = 0x219Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x219Fu; break;
        case 0x219Fu:
            vm->cpu.ip = 0x219Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x21A3u; break;
        case 0x21A3u:
            vm->cpu.ip = 0x21A3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x21A6u; break;
        case 0x21A6u:
            vm->cpu.ip = 0x21A6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x21AAu; break;
        case 0x21AAu:
            vm->cpu.ip = 0x21AAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x21AFu; break;
        case 0x21AFu:
            vm->cpu.ip = 0x21AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x21B2u; break;
        case 0x21B2u:
            vm->cpu.ip = 0x21B2u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x21B5u; break;
        case 0x21B5u:
            vm->cpu.ip = 0x21B5u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x21B9u; break;
        case 0x21B9u:
            vm->cpu.ip = 0x21B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x21BCu; break;
        case 0x21BCu:
            vm->cpu.ip = 0x21BCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x21BFu; break;
        case 0x21BFu:
            vm->cpu.ip = 0x21BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x21C3u; break;
        case 0x21C3u:
            vm->cpu.ip = 0x21C3u;
            pc = pr_cc_e(&vm->cpu) ? 0x21F9u : 0x21C5u; break;
        case 0x21C5u:
            vm->cpu.ip = 0x21C5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x21C9u; break;
        case 0x21C9u:
            vm->cpu.ip = 0x21C9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21F9u : 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x21D1u; break;
        case 0x21D1u:
            vm->cpu.ip = 0x21D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x21D4u; break;
        case 0x21D4u:
            vm->cpu.ip = 0x21D4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x21D7u; break;
        case 0x21D7u:
            vm->cpu.ip = 0x21D7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21DFu : 0x21D9u; break;
        case 0x21D9u:
            vm->cpu.ip = 0x21D9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x21DDu; break;
        case 0x21DDu:
            vm->cpu.ip = 0x21DDu;
            pc = 0x21F7u; break;
        case 0x21DFu:
            vm->cpu.ip = 0x21DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x21E2u; break;
        case 0x21E2u:
            vm->cpu.ip = 0x21E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x21E5u; break;
        case 0x21E5u:
            vm->cpu.ip = 0x21E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x21E9u; break;
        case 0x21E9u:
            vm->cpu.ip = 0x21E9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x21EDu; break;
        case 0x21EDu:
            vm->cpu.ip = 0x21EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x21F0u; break;
        case 0x21F0u:
            vm->cpu.ip = 0x21F0u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x21F3u; break;
        case 0x21F3u:
            vm->cpu.ip = 0x21F3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x21F7u; break;
        case 0x21F7u:
            vm->cpu.ip = 0x21F7u;
            pc = 0x21B9u; break;
        case 0x21F9u:
            vm->cpu.ip = 0x21F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x21FCu; break;
        case 0x21FCu:
            vm->cpu.ip = 0x21FCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x21FFu; break;
        case 0x21FFu:
            vm->cpu.ip = 0x21FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2202u; break;
        case 0x2202u:
            vm->cpu.ip = 0x2202u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2204u; break;
        case 0x2204u:
            vm->cpu.ip = 0x2204u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2205u; break;
        case 0x2205u:
            vm->cpu.ip = 0x2205u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_2199(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_2199(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
