#include "poolrad/batch16c_vm.h"

/* OVL_006F_01B8: canonical_seg=0x006F entry=0x01B8 reachable_end=0x029A (226 code B, 246 bound B) */
pr_vm_status pr_vm_body_ovl_006f_01b8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x01B8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01B9u; break;
        case 0x01B9u:
            vm->cpu.ip = 0x01B9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0306u));
            pc = 0x01BFu; break;
        case 0x01BFu:
            vm->cpu.ip = 0x01BFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            st = pr_vm_call_near(vm, 0x01C3u, 0x02AEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01C8u; break;
        case 0x01C8u:
            vm->cpu.ip = 0x01C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01C9u; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFAu));
            pc = 0x01CDu; break;
        case 0x01CDu:
            vm->cpu.ip = 0x01CDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01CEu; break;
        case 0x01CEu:
            vm->cpu.ip = 0x01CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x01D3u; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01D4u; break;
        case 0x01D4u:
            vm->cpu.ip = 0x01D4u;
            st = pr_vm_call_far(vm, 0x01D9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01D9u:
            vm->cpu.ip = 0x01D9u;
            vm->cpu.di = (uint16_t)(0x0197u);
            pc = 0x01DCu; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01DDu; break;
        case 0x01DDu:
            vm->cpu.ip = 0x01DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            st = pr_vm_call_far(vm, 0x01E3u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            st = pr_vm_call_far(vm, 0x01E8u, 0x0AF8u, 0x04F7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x01ECu; break;
        case 0x01ECu:
            vm->cpu.ip = 0x01ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01EEu; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            st = pr_vm_call_far(vm, 0x01F3u, 0x0AF8u, 0x056Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F3u:
            vm->cpu.ip = 0x01F3u;
            st = pr_vm_call_far(vm, 0x01F8u, 0x0AF8u, 0x04A2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pc = pr_cc_e(&vm->cpu) ? 0x0239u : 0x0203u; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0205u; break;
        case 0x0205u:
            vm->cpu.ip = 0x0205u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCFAu));
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x020Bu; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            vm->cpu.di = (uint16_t)(0x01A4u);
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0211u; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            st = pr_vm_call_far(vm, 0x0216u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFAu));
            pc = 0x021Au; break;
        case 0x021Au:
            vm->cpu.ip = 0x021Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x021Cu; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x537Bu))));
            pc = 0x021Fu; break;
        case 0x021Fu:
            vm->cpu.ip = 0x021Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            st = pr_vm_call_far(vm, 0x0225u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            st = pr_vm_call_far(vm, 0x022Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Au:
            vm->cpu.ip = 0x022Au;
            vm->cpu.di = (uint16_t)(0x01B6u);
            pc = 0x022Du; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x022Eu; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x022Fu; break;
        case 0x022Fu:
            vm->cpu.ip = 0x022Fu;
            st = pr_vm_call_far(vm, 0x0234u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            st = pr_vm_call_far(vm, 0x0239u, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x01C3u : 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0243u; break;
        case 0x0243u:
            vm->cpu.ip = 0x0243u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0246u; break;
        case 0x0246u:
            vm->cpu.ip = 0x0246u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0252u; break;
        case 0x0252u:
            vm->cpu.ip = 0x0252u;
            pc = pr_cc_e(&vm->cpu) ? 0x0289u : 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0257u; break;
        case 0x0257u:
            vm->cpu.ip = 0x0257u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Au); }
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0276u : 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0263u; break;
        case 0x0263u:
            vm->cpu.ip = 0x0263u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0264u; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0267u; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x026Cu; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            st = pr_vm_call_far(vm, 0x0271u, 0x0AF8u, 0x0919u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            st = pr_vm_call_far(vm, 0x0276u, 0x0AF8u, 0x084Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0276u:
            vm->cpu.ip = 0x0276u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0279u; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x027Du; break;
        case 0x027Du:
            vm->cpu.ip = 0x027Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0281u; break;
        case 0x0281u:
            vm->cpu.ip = 0x0281u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0284u; break;
        case 0x0284u:
            vm->cpu.ip = 0x0284u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0287u; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            pc = 0x024Cu; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x028Du; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x028Eu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x028Fu; break;
        case 0x028Fu:
            vm->cpu.ip = 0x028Fu;
            st = pr_vm_call_far(vm, 0x0294u, 0x0AF8u, 0x05C1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0294u:
            vm->cpu.ip = 0x0294u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0297u; break;
        case 0x0297u:
            vm->cpu.ip = 0x0297u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_01b8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006f_01b8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
