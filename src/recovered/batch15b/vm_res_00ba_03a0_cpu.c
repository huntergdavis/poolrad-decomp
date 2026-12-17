#include "poolrad/batch15b_vm.h"

/* RES_00BA_03A0: canonical_seg=0x00BA entry=0x03A0 reachable_end=0x042D (141 code B, 162 bound B) */
pr_vm_status pr_vm_body_res_00ba_03a0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x03A0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x03A0u:
            vm->cpu.ip = 0x03A0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x03A6u; break;
        case 0x03A6u:
            vm->cpu.ip = 0x03A6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03A9u; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03ACu; break;
        case 0x03ACu:
            vm->cpu.ip = 0x03ACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            st = pr_vm_call_near(vm, 0x03B0u, 0x13ABu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            pr_vm_cwd(vm);
            pc = 0x03B1u; break;
        case 0x03B1u:
            vm->cpu.ip = 0x03B1u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x03B3u; break;
        case 0x03B3u:
            vm->cpu.ip = 0x03B3u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x03B5u; break;
        case 0x03B5u:
            vm->cpu.ip = 0x03B5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03B8u; break;
        case 0x03B8u:
            vm->cpu.ip = 0x03B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u)));
            pc = 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x03BFu; break;
        case 0x03BFu:
            vm->cpu.ip = 0x03BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x03C3u; break;
        case 0x03C3u:
            vm->cpu.ip = 0x03C3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x03CAu; break;
        case 0x03CAu:
            vm->cpu.ip = 0x03CAu;
            pc = pr_cc_ge(&vm->cpu) ? 0x03D1u : 0x03CCu; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03CEu; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x03D1u; break;
        case 0x03D1u:
            vm->cpu.ip = 0x03D1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x03D4u; break;
        case 0x03D4u:
            vm->cpu.ip = 0x03D4u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0000u);
            pc = 0x03D7u; break;
        case 0x03D7u:
            vm->cpu.ip = 0x03D7u;
            pc = pr_cc_l(&vm->cpu) ? 0x03EBu : 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0200u);
            pc = 0x03DCu; break;
        case 0x03DCu:
            vm->cpu.ip = 0x03DCu;
            pc = pr_cc_g(&vm->cpu) ? 0x03EBu : 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu))));
            pc = 0x03E6u; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03E9u; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            pc = 0x040Fu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0201u);
            pc = 0x03EEu; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pc = pr_cc_l(&vm->cpu) ? 0x03FBu : 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0300u);
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            pc = pr_cc_g(&vm->cpu) ? 0x03FBu : 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x09u));
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pc = 0x040Fu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0301u);
            pc = 0x03FEu; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            pc = pr_cc_l(&vm->cpu) ? 0x040Bu : 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0400u);
            pc = 0x0403u; break;
        case 0x0403u:
            vm->cpu.ip = 0x0403u;
            pc = pr_cc_g(&vm->cpu) ? 0x040Bu : 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x06u));
            pc = 0x0409u; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            pc = 0x040Fu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x03u));
            pc = 0x040Fu; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu)));
            pc = 0x041Au; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            pc = pr_cc_ae(&vm->cpu) ? 0x0427u : 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0427u; break;
        case 0x0427u:
            vm->cpu.ip = 0x0427u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0429u; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x042Au; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_03a0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_03a0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
