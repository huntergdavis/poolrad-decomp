#include "poolrad/batch16b_vm.h"

/* OVL_006A_077A: canonical_seg=0x006A entry=0x077A reachable_end=0x0824 (170 code B, 170 bound B) */
pr_vm_status pr_vm_body_ovl_006a_077a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x077Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x077Au:
            vm->cpu.ip = 0x077Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x077Bu; break;
        case 0x077Bu:
            vm->cpu.ip = 0x077Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x077Du; break;
        case 0x077Du:
            vm->cpu.ip = 0x077Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0785u; break;
        case 0x0785u:
            vm->cpu.ip = 0x0785u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0788u; break;
        case 0x0788u:
            vm->cpu.ip = 0x0788u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x078Fu; break;
        case 0x078Fu:
            vm->cpu.ip = 0x078Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0798u; break;
        case 0x0798u:
            vm->cpu.ip = 0x0798u;
            pc = pr_cc_e(&vm->cpu) ? 0x07CAu : 0x079Au; break;
        case 0x079Au:
            vm->cpu.ip = 0x079Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x079Du; break;
        case 0x079Du:
            vm->cpu.ip = 0x079Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07A1u; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            st = pr_vm_call_near(vm, 0x07A4u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x07AAu; break;
        case 0x07AAu:
            vm->cpu.ip = 0x07AAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x07ADu; break;
        case 0x07ADu:
            vm->cpu.ip = 0x07ADu;
            pc = pr_cc_ae(&vm->cpu) ? 0x07B5u : 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x07B5u; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07B8u; break;
        case 0x07B8u:
            vm->cpu.ip = 0x07B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x07BDu; break;
        case 0x07BDu:
            vm->cpu.ip = 0x07BDu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x07C2u; break;
        case 0x07C2u:
            vm->cpu.ip = 0x07C2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x07C5u; break;
        case 0x07C5u:
            vm->cpu.ip = 0x07C5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x07C8u; break;
        case 0x07C8u:
            vm->cpu.ip = 0x07C8u;
            pc = 0x0792u; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x07CDu; break;
        case 0x07CDu:
            vm->cpu.ip = 0x07CDu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x07CFu; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            vm->cpu.cx = (uint16_t)(0x003Cu);
            pc = 0x07D2u; break;
        case 0x07D2u:
            vm->cpu.ip = 0x07D2u;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x07D4u; break;
        case 0x07D4u:
            vm->cpu.ip = 0x07D4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DC8u), (uint16_t)(vm->cpu.ax));
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            vm->cpu.ax = (uint16_t)(0x003Cu);
            pc = 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DC8u)));
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x07E7u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            vm->cpu.cx = (uint16_t)(0x000Au);
            pc = 0x07EAu; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x07ECu; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DC6u), (uint16_t)(vm->cpu.ax));
            pc = 0x07EFu; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x07F2u; break;
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x07F4u; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            vm->cpu.cx = (uint16_t)(0x000Au);
            pc = 0x07F7u; break;
        case 0x07F7u:
            vm->cpu.ip = 0x07F7u;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DC4u), (uint16_t)(vm->cpu.ax));
            pc = 0x07FDu; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            st = pr_vm_call_far(vm, 0x0802u, 0x008Cu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0805u; break;
        case 0x0805u:
            vm->cpu.ip = 0x0805u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            vm->cpu.di = (uint16_t)(0x6DC2u);
            pc = 0x080Bu; break;
        case 0x080Bu:
            vm->cpu.ip = 0x080Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x080Cu; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x080Du; break;
        case 0x080Du:
            vm->cpu.ip = 0x080Du;
            vm->cpu.ax = (uint16_t)(0x000Eu);
            pc = 0x0810u; break;
        case 0x0810u:
            vm->cpu.ip = 0x0810u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0811u; break;
        case 0x0811u:
            vm->cpu.ip = 0x0811u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0814u; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            st = pr_vm_call_far(vm, 0x0819u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            st = pr_vm_call_far(vm, 0x081Eu, 0x00BAu, 0x290Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x081Eu:
            vm->cpu.ip = 0x081Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0821u; break;
        case 0x0821u:
            vm->cpu.ip = 0x0821u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_077a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_077a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
