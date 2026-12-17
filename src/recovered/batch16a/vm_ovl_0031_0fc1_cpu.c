#include "poolrad/batch16a_vm.h"

/* OVL_0031_0FC1: canonical_seg=0x0031 entry=0x0FC1 reachable_end=0x10BA (249 code B, 278 bound B) */
pr_vm_status pr_vm_body_ovl_0031_0fc1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0FC1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0FC1u:
            vm->cpu.ip = 0x0FC1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0FC4u; break;
        case 0x0FC4u:
            vm->cpu.ip = 0x0FC4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x0FC7u; break;
        case 0x0FC7u:
            vm->cpu.ip = 0x0FC7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0FCBu; break;
        case 0x0FCBu:
            vm->cpu.ip = 0x0FCBu;
            st = pr_vm_call_far(vm, 0x0FD0u, 0x0A40u, 0x02FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FD0u:
            vm->cpu.ip = 0x0FD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0FD2u; break;
        case 0x0FD2u:
            vm->cpu.ip = 0x0FD2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FD7u : 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            pc = 0x10ACu; break;
        case 0x0FD7u:
            vm->cpu.ip = 0x0FD7u;
            st = pr_vm_call_far(vm, 0x0FDCu, 0x0899u, 0x0059u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FDCu:
            vm->cpu.ip = 0x0FDCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FDFu; break;
        case 0x0FDFu:
            vm->cpu.ip = 0x0FDFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FEDu : 0x0FE5u; break;
        case 0x0FE5u:
            vm->cpu.ip = 0x0FE5u;
            st = pr_vm_call_far(vm, 0x0FEAu, 0x0899u, 0x0059u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FEDu; break;
        case 0x0FEDu:
            vm->cpu.ip = 0x0FEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0FF0u; break;
        case 0x0FF0u:
            vm->cpu.ip = 0x0FF0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1034u : 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6E30u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FFBu; break;
        case 0x0FFBu:
            vm->cpu.ip = 0x0FFBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FFEu : 0x0FFDu; break;
        case 0x0FFDu:
            vm->cpu.ip = 0x0FFDu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0FFEu; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6E30u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1001u; break;
        case 0x1001u:
            vm->cpu.ip = 0x1001u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6E30u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1006u; break;
        case 0x1006u:
            vm->cpu.ip = 0x1006u;
            pc = pr_cc_e(&vm->cpu) ? 0x101Eu : 0x1008u; break;
        case 0x1008u:
            vm->cpu.ip = 0x1008u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x100Bu; break;
        case 0x100Bu:
            vm->cpu.ip = 0x100Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x100Cu; break;
        case 0x100Cu:
            vm->cpu.ip = 0x100Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            vm->cpu.di = (uint16_t)(0x0FAEu);
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1011u; break;
        case 0x1011u:
            vm->cpu.ip = 0x1011u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1012u; break;
        case 0x1012u:
            vm->cpu.ip = 0x1012u;
            st = pr_vm_call_far(vm, 0x1017u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1017u:
            vm->cpu.ip = 0x1017u;
            st = pr_vm_call_far(vm, 0x101Cu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x101Cu:
            vm->cpu.ip = 0x101Cu;
            pc = 0x1032u; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x1021u; break;
        case 0x1021u:
            vm->cpu.ip = 0x1021u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            vm->cpu.di = (uint16_t)(0x0FB7u);
            pc = 0x1026u; break;
        case 0x1026u:
            vm->cpu.ip = 0x1026u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1027u; break;
        case 0x1027u:
            vm->cpu.ip = 0x1027u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1028u; break;
        case 0x1028u:
            vm->cpu.ip = 0x1028u;
            st = pr_vm_call_far(vm, 0x102Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x102Du:
            vm->cpu.ip = 0x102Du;
            st = pr_vm_call_far(vm, 0x1032u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            pc = 0x10ACu; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x20u);
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            pc = pr_cc_ne(&vm->cpu) ? 0x109Fu : 0x1038u; break;
        case 0x1038u:
            vm->cpu.ip = 0x1038u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x103Bu; break;
        case 0x103Bu:
            vm->cpu.ip = 0x103Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x103Fu; break;
        case 0x103Fu:
            vm->cpu.ip = 0x103Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x1042u; break;
        case 0x1042u:
            vm->cpu.ip = 0x1042u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x1045u; break;
        case 0x1045u:
            vm->cpu.ip = 0x1045u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1048u; break;
        case 0x1048u:
            vm->cpu.ip = 0x1048u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x104Bu; break;
        case 0x104Bu:
            vm->cpu.ip = 0x104Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x1081u : 0x104Du; break;
        case 0x104Du:
            vm->cpu.ip = 0x104Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x1056u; break;
        case 0x1056u:
            vm->cpu.ip = 0x1056u;
            pc = pr_cc_ae(&vm->cpu) ? 0x106Cu : 0x1058u; break;
        case 0x1058u:
            vm->cpu.ip = 0x1058u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x105Bu; break;
        case 0x105Bu:
            vm->cpu.ip = 0x105Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1061u; break;
        case 0x1061u:
            vm->cpu.ip = 0x1061u;
            pc = pr_cc_e(&vm->cpu) ? 0x106Cu : 0x1063u; break;
        case 0x1063u:
            vm->cpu.ip = 0x1063u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Fu), (uint8_t)(0x00u));
            pc = 0x106Cu; break;
        case 0x106Cu:
            vm->cpu.ip = 0x106Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x106Fu; break;
        case 0x106Fu:
            vm->cpu.ip = 0x106Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1079u; break;
        case 0x1079u:
            vm->cpu.ip = 0x1079u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x107Cu; break;
        case 0x107Cu:
            vm->cpu.ip = 0x107Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            pc = 0x1045u; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1084u; break;
        case 0x1084u:
            vm->cpu.ip = 0x1084u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x108Au; break;
        case 0x108Au:
            vm->cpu.ip = 0x108Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x109Du : 0x108Cu; break;
        case 0x108Cu:
            vm->cpu.ip = 0x108Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x108Fu; break;
        case 0x108Fu:
            vm->cpu.ip = 0x108Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1094u; break;
        case 0x1094u:
            vm->cpu.ip = 0x1094u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x14u));
            pc = 0x1099u; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            pc = 0x10ACu; break;
        case 0x109Fu:
            vm->cpu.ip = 0x109Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Du);
            pc = 0x10A1u; break;
        case 0x10A1u:
            vm->cpu.ip = 0x10A1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x10ACu : 0x10A3u; break;
        case 0x10A3u:
            vm->cpu.ip = 0x10A3u;
            st = pr_vm_call_far(vm, 0x10A8u, 0x0068u, 0x0098u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10A8u:
            vm->cpu.ip = 0x10A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x10AAu; break;
        case 0x10AAu:
            vm->cpu.ip = 0x10AAu;
            pc = pr_cc_e(&vm->cpu) ? 0x10ACu : 0x10ACu; break;
        case 0x10ACu:
            vm->cpu.ip = 0x10ACu;
            st = pr_vm_call_far(vm, 0x10B1u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10B1u:
            vm->cpu.ip = 0x10B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x10B4u; break;
        case 0x10B4u:
            vm->cpu.ip = 0x10B4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10B6u; break;
        case 0x10B6u:
            vm->cpu.ip = 0x10B6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10B7u; break;
        case 0x10B7u:
            vm->cpu.ip = 0x10B7u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_0fc1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_0fc1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
