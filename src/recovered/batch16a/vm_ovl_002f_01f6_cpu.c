#include "poolrad/batch16a_vm.h"

/* OVL_002F_01F6: canonical_seg=0x002F entry=0x01F6 reachable_end=0x02F5 (255 code B, 292 bound B) */
pr_vm_status pr_vm_body_ovl_002f_01f6(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x01F6u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x01F6u:
            vm->cpu.ip = 0x01F6u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01F7u; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x01F9u; break;
        case 0x01F9u:
            vm->cpu.ip = 0x01F9u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0204u; break;
        case 0x0204u:
            vm->cpu.ip = 0x0204u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Fu), (uint8_t)(0x00u));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0211u; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0012u), (uint8_t)(0x00u));
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0219u; break;
        case 0x0219u:
            vm->cpu.ip = 0x0219u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x021Eu; break;
        case 0x021Eu:
            vm->cpu.ip = 0x021Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint8_t)(0x00u));
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x022Cu; break;
        case 0x022Cu:
            vm->cpu.ip = 0x022Cu;
            st = pr_vm_call_far(vm, 0x0231u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0231u:
            vm->cpu.ip = 0x0231u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pc = pr_cc_g(&vm->cpu) ? 0x0243u : 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            pc = 0x02EFu; break;
        case 0x0243u:
            vm->cpu.ip = 0x0243u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0246u; break;
        case 0x0246u:
            vm->cpu.ip = 0x0246u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x024Bu; break;
        case 0x024Bu:
            vm->cpu.ip = 0x024Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            pc = pr_cc_ne(&vm->cpu) ? 0x025Fu : 0x0252u; break;
        case 0x0252u:
            vm->cpu.ip = 0x0252u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0255u; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x13u));
            pc = 0x025Fu; break;
        case 0x025Fu:
            vm->cpu.ip = 0x025Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x026Cu; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x026Fu; break;
        case 0x026Fu:
            vm->cpu.ip = 0x026Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0272u; break;
        case 0x0272u:
            vm->cpu.ip = 0x0272u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0274u; break;
        case 0x0274u:
            vm->cpu.ip = 0x0274u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0275u; break;
        case 0x0275u:
            vm->cpu.ip = 0x0275u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            st = pr_vm_call_far(vm, 0x027Du, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x027Du:
            vm->cpu.ip = 0x027Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0280u; break;
        case 0x0280u:
            vm->cpu.ip = 0x0280u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            st = pr_vm_call_far(vm, 0x0288u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0288u:
            vm->cpu.ip = 0x0288u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x028Bu; break;
        case 0x028Bu:
            vm->cpu.ip = 0x028Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x028Eu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            st = pr_vm_call_far(vm, 0x0293u, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0293u:
            vm->cpu.ip = 0x0293u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0295u; break;
        case 0x0295u:
            vm->cpu.ip = 0x0295u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0299u; break;
        case 0x0299u:
            vm->cpu.ip = 0x0299u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x029Cu; break;
        case 0x029Cu:
            vm->cpu.ip = 0x029Cu;
            st = pr_vm_call_far(vm, 0x02A1u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02A1u:
            vm->cpu.ip = 0x02A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x02A4u; break;
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x02A9u; break;
        case 0x02A9u:
            vm->cpu.ip = 0x02A9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x02AEu; break;
        case 0x02AEu:
            vm->cpu.ip = 0x02AEu;
            pc = pr_cc_le(&vm->cpu) ? 0x02D2u : 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x02B3u; break;
        case 0x02B3u:
            vm->cpu.ip = 0x02B3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x02B9u; break;
        case 0x02B9u:
            vm->cpu.ip = 0x02B9u;
            pc = pr_cc_e(&vm->cpu) ? 0x02C8u : 0x02BBu; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x02BEu; break;
        case 0x02BEu:
            vm->cpu.ip = 0x02BEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x02C1u; break;
        case 0x02C1u:
            vm->cpu.ip = 0x02C1u;
            st = pr_vm_call_far(vm, 0x02C6u, 0x0038u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            pc = 0x02D2u; break;
        case 0x02C8u:
            vm->cpu.ip = 0x02C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x02CBu; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            st = pr_vm_call_near(vm, 0x02D2u, 0x031Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            st = pr_vm_call_far(vm, 0x02DDu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x02E1u; break;
        case 0x02E1u:
            vm->cpu.ip = 0x02E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            st = pr_vm_call_far(vm, 0x02E9u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02EAu; break;
        case 0x02EAu:
            vm->cpu.ip = 0x02EAu;
            st = pr_vm_call_far(vm, 0x02EFu, 0x03E0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_01f6(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x002Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_002f_01f6(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
