#include "poolrad/batch16a_vm.h"

/* OVL_002F_0FFF: canonical_seg=0x002F entry=0x0FFF reachable_end=0x10AF (176 code B, 247 bound B) */
pr_vm_status pr_vm_body_ovl_002f_0fff(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0FFFu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0FFFu:
            vm->cpu.ip = 0x0FFFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1000u; break;
        case 0x1000u:
            vm->cpu.ip = 0x1000u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1002u; break;
        case 0x1002u:
            vm->cpu.ip = 0x1002u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x1005u; break;
        case 0x1005u:
            vm->cpu.ip = 0x1005u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x1009u; break;
        case 0x1009u:
            vm->cpu.ip = 0x1009u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x100Cu; break;
        case 0x100Cu:
            vm->cpu.ip = 0x100Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x1013u; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x1016u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x101Cu; break;
        case 0x101Cu:
            vm->cpu.ip = 0x101Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1021u : 0x101Eu; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            pc = 0x10A0u; break;
        case 0x1021u:
            vm->cpu.ip = 0x1021u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1024u; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0013u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x102Eu; break;
        case 0x102Eu:
            vm->cpu.ip = 0x102Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x108Au : 0x1030u; break;
        case 0x1030u:
            vm->cpu.ip = 0x1030u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1033u; break;
        case 0x1033u:
            vm->cpu.ip = 0x1033u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1039u; break;
        case 0x1039u:
            vm->cpu.ip = 0x1039u;
            pc = pr_cc_ne(&vm->cpu) ? 0x108Au : 0x103Bu; break;
        case 0x103Bu:
            vm->cpu.ip = 0x103Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1044u; break;
        case 0x1044u:
            vm->cpu.ip = 0x1044u;
            pc = pr_cc_ne(&vm->cpu) ? 0x108Au : 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x104Au; break;
        case 0x104Au:
            vm->cpu.ip = 0x104Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x104Eu; break;
        case 0x104Eu:
            vm->cpu.ip = 0x104Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x108Au : 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1053u; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x04u));
            pc = 0x1059u; break;
        case 0x1059u:
            vm->cpu.ip = 0x1059u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x105Cu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1061u; break;
        case 0x1061u:
            vm->cpu.ip = 0x1061u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Eu), (uint8_t)(0x00u));
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x1069u; break;
        case 0x1069u:
            vm->cpu.ip = 0x1069u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x106Cu; break;
        case 0x106Cu:
            vm->cpu.ip = 0x106Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x106Fu; break;
        case 0x106Fu:
            vm->cpu.ip = 0x106Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1071u; break;
        case 0x1071u:
            vm->cpu.ip = 0x1071u;
            vm->cpu.di = (uint16_t)(0x0FF3u);
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1075u; break;
        case 0x1075u:
            vm->cpu.ip = 0x1075u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1076u; break;
        case 0x1076u:
            vm->cpu.ip = 0x1076u;
            st = pr_vm_call_far(vm, 0x107Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x107Bu:
            vm->cpu.ip = 0x107Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x107Du; break;
        case 0x107Du:
            vm->cpu.ip = 0x107Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x107Eu; break;
        case 0x107Eu:
            vm->cpu.ip = 0x107Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1080u; break;
        case 0x1080u:
            vm->cpu.ip = 0x1080u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1081u; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            st = pr_vm_call_far(vm, 0x1086u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1086u:
            vm->cpu.ip = 0x1086u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u), (uint8_t)(0x00u));
            pc = 0x108Au; break;
        case 0x108Au:
            vm->cpu.ip = 0x108Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x108Du; break;
        case 0x108Du:
            vm->cpu.ip = 0x108Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1097u; break;
        case 0x1097u:
            vm->cpu.ip = 0x1097u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x109Au; break;
        case 0x109Au:
            vm->cpu.ip = 0x109Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            pc = 0x1016u; break;
        case 0x10A0u:
            vm->cpu.ip = 0x10A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x10A3u; break;
        case 0x10A3u:
            vm->cpu.ip = 0x10A3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x10A6u; break;
        case 0x10A6u:
            vm->cpu.ip = 0x10A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x10A9u; break;
        case 0x10A9u:
            vm->cpu.ip = 0x10A9u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10ABu; break;
        case 0x10ABu:
            vm->cpu.ip = 0x10ABu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10ACu; break;
        case 0x10ACu:
            vm->cpu.ip = 0x10ACu;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_0fff(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_002f_0fff(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
