#include "poolrad/batch16c_vm.h"

/* OVL_007D_0871: canonical_seg=0x007D entry=0x0871 reachable_end=0x0917 (166 code B, 180 bound B) */
pr_vm_status pr_vm_body_ovl_007d_0871(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0871u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0871u:
            vm->cpu.ip = 0x0871u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0020u));
            pc = 0x0877u; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DD8u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DD8u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0120u); }
            pc = 0x0881u; break;
        case 0x0881u:
            vm->cpu.ip = 0x0881u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0886u : 0x0883u; break;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            pc = 0x0913u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x088Du; break;
        case 0x088Du:
            vm->cpu.ip = 0x088Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0891u; break;
        case 0x0891u:
            vm->cpu.ip = 0x0891u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0894u; break;
        case 0x0894u:
            vm->cpu.ip = 0x0894u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0897u; break;
        case 0x0897u:
            vm->cpu.ip = 0x0897u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x089Au; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            pc = pr_cc_e(&vm->cpu) ? 0x08CDu : 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x08A5u; break;
        case 0x08A5u:
            vm->cpu.ip = 0x08A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08A8u; break;
        case 0x08A8u:
            vm->cpu.ip = 0x08A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08AAu; break;
        case 0x08AAu:
            vm->cpu.ip = 0x08AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            st = pr_vm_call_far(vm, 0x08B0u, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08B0u:
            vm->cpu.ip = 0x08B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x08B2u; break;
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pc = pr_cc_e(&vm->cpu) ? 0x08B8u : 0x08B4u; break;
        case 0x08B4u:
            vm->cpu.ip = 0x08B4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x08B8u; break;
        case 0x08B8u:
            vm->cpu.ip = 0x08B8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x08C0u; break;
        case 0x08C0u:
            vm->cpu.ip = 0x08C0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x08C5u; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x08C8u; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x08CBu; break;
        case 0x08CBu:
            vm->cpu.ip = 0x08CBu;
            pc = 0x0897u; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08CFu; break;
        case 0x08CFu:
            vm->cpu.ip = 0x08CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08D1u; break;
        case 0x08D1u:
            vm->cpu.ip = 0x08D1u;
            st = pr_vm_call_near(vm, 0x08D4u, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08D4u:
            vm->cpu.ip = 0x08D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x08D9u; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x08DCu; break;
        case 0x08DCu:
            vm->cpu.ip = 0x08DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE1u));
            pc = 0x08E0u; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            vm->cpu.di = (uint16_t)(0x0857u);
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08E6u; break;
        case 0x08E6u:
            vm->cpu.ip = 0x08E6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08E7u; break;
        case 0x08E7u:
            vm->cpu.ip = 0x08E7u;
            st = pr_vm_call_far(vm, 0x08ECu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            st = pr_vm_call_far(vm, 0x08F1u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x08F5u; break;
        case 0x08F5u:
            vm->cpu.ip = 0x08F5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0904u : 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x08FBu; break;
        case 0x08FBu:
            vm->cpu.ip = 0x08FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            st = pr_vm_call_far(vm, 0x0904u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0904u:
            vm->cpu.ip = 0x0904u;
            st = pr_vm_call_far(vm, 0x0909u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            st = pr_vm_call_far(vm, 0x090Eu, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x090Eu:
            vm->cpu.ip = 0x090Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DD8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0913u; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0915u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_0871(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x007Du };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_007d_0871(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
