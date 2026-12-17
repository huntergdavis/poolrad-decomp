#include "poolrad/batch16b_vm.h"

/* OVL_0038_1AAA: canonical_seg=0x0038 entry=0x1AAA reachable_end=0x1B91 (231 code B, 254 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1aaa(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1AAAu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1AAAu:
            vm->cpu.ip = 0x1AAAu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1AABu; break;
        case 0x1AABu:
            vm->cpu.ip = 0x1AABu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1AADu; break;
        case 0x1AADu:
            vm->cpu.ip = 0x1AADu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Cu));
            pc = 0x1AB0u; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1AB3u; break;
        case 0x1AB3u:
            vm->cpu.ip = 0x1AB3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1AB7u; break;
        case 0x1AB7u:
            vm->cpu.ip = 0x1AB7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1ABAu; break;
        case 0x1ABAu:
            vm->cpu.ip = 0x1ABAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1ABDu; break;
        case 0x1ABDu:
            vm->cpu.ip = 0x1ABDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1AC0u; break;
        case 0x1AC0u:
            vm->cpu.ip = 0x1AC0u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1AC3u; break;
        case 0x1AC3u:
            vm->cpu.ip = 0x1AC3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1AC8u : 0x1AC5u; break;
        case 0x1AC5u:
            vm->cpu.ip = 0x1AC5u;
            pc = 0x1B8Bu; break;
        case 0x1AC8u:
            vm->cpu.ip = 0x1AC8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1ACBu; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1AD1u; break;
        case 0x1AD1u:
            vm->cpu.ip = 0x1AD1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1AD6u : 0x1AD3u; break;
        case 0x1AD3u:
            vm->cpu.ip = 0x1AD3u;
            pc = 0x1B75u; break;
        case 0x1AD6u:
            vm->cpu.ip = 0x1AD6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1AD9u; break;
        case 0x1AD9u:
            vm->cpu.ip = 0x1AD9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1ADCu; break;
        case 0x1ADCu:
            vm->cpu.ip = 0x1ADCu;
            st = pr_vm_call_far(vm, 0x1AE1u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AE1u:
            vm->cpu.ip = 0x1AE1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1AE4u; break;
        case 0x1AE4u:
            vm->cpu.ip = 0x1AE4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu)));
            pc = 0x1AE9u; break;
        case 0x1AE9u:
            vm->cpu.ip = 0x1AE9u;
            pc = pr_cc_e(&vm->cpu) ? 0x1AEEu : 0x1AEBu; break;
        case 0x1AEBu:
            vm->cpu.ip = 0x1AEBu;
            pc = 0x1B75u; break;
        case 0x1AEEu:
            vm->cpu.ip = 0x1AEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1AF1u; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1AF4u; break;
        case 0x1AF4u:
            vm->cpu.ip = 0x1AF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1AF6u; break;
        case 0x1AF6u:
            vm->cpu.ip = 0x1AF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AF7u; break;
        case 0x1AF7u:
            vm->cpu.ip = 0x1AF7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1AF9u; break;
        case 0x1AF9u:
            vm->cpu.ip = 0x1AF9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AFAu; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            st = pr_vm_call_far(vm, 0x1AFFu, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AFFu:
            vm->cpu.ip = 0x1AFFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B02u; break;
        case 0x1B02u:
            vm->cpu.ip = 0x1B02u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B05u; break;
        case 0x1B05u:
            vm->cpu.ip = 0x1B05u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0073u))));
            pc = 0x1B09u; break;
        case 0x1B09u:
            vm->cpu.ip = 0x1B09u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1B0Bu; break;
        case 0x1B0Bu:
            vm->cpu.ip = 0x1B0Bu;
            pc = pr_cc_l(&vm->cpu) ? 0x1B40u : 0x1B0Du; break;
        case 0x1B0Du:
            vm->cpu.ip = 0x1B0Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x1B0Fu; break;
        case 0x1B0Fu:
            vm->cpu.ip = 0x1B0Fu;
            pc = pr_cc_g(&vm->cpu) ? 0x1B40u : 0x1B11u; break;
        case 0x1B11u:
            vm->cpu.ip = 0x1B11u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1B14u; break;
        case 0x1B14u:
            vm->cpu.ip = 0x1B14u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B17u; break;
        case 0x1B17u:
            vm->cpu.ip = 0x1B17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x34u));
            pc = 0x1B19u; break;
        case 0x1B19u:
            vm->cpu.ip = 0x1B19u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B1Au; break;
        case 0x1B1Au:
            vm->cpu.ip = 0x1B1Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1B1Cu; break;
        case 0x1B1Cu:
            vm->cpu.ip = 0x1B1Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B1Du; break;
        case 0x1B1Du:
            vm->cpu.ip = 0x1B1Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x1B1Fu; break;
        case 0x1B1Fu:
            vm->cpu.ip = 0x1B1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B20u; break;
        case 0x1B20u:
            vm->cpu.ip = 0x1B20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B22u; break;
        case 0x1B22u:
            vm->cpu.ip = 0x1B22u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B23u; break;
        case 0x1B23u:
            vm->cpu.ip = 0x1B23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B25u; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B26u; break;
        case 0x1B26u:
            vm->cpu.ip = 0x1B26u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x1B29u; break;
        case 0x1B29u:
            vm->cpu.ip = 0x1B29u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B2Au; break;
        case 0x1B2Au:
            vm->cpu.ip = 0x1B2Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x1B2Du; break;
        case 0x1B2Du:
            vm->cpu.ip = 0x1B2Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B2Eu; break;
        case 0x1B2Eu:
            vm->cpu.ip = 0x1B2Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B2Fu; break;
        case 0x1B2Fu:
            vm->cpu.ip = 0x1B2Fu;
            vm->cpu.di = (uint16_t)(0x1A7Fu);
            pc = 0x1B32u; break;
        case 0x1B32u:
            vm->cpu.ip = 0x1B32u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B33u; break;
        case 0x1B33u:
            vm->cpu.ip = 0x1B33u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B34u; break;
        case 0x1B34u:
            vm->cpu.ip = 0x1B34u;
            st = pr_vm_call_far(vm, 0x1B39u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B39u:
            vm->cpu.ip = 0x1B39u;
            st = pr_vm_call_far(vm, 0x1B3Eu, 0x00B0u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B3Eu:
            vm->cpu.ip = 0x1B3Eu;
            pc = 0x1B75u; break;
        case 0x1B40u:
            vm->cpu.ip = 0x1B40u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1B42u; break;
        case 0x1B42u:
            vm->cpu.ip = 0x1B42u;
            pc = pr_cc_e(&vm->cpu) ? 0x1B48u : 0x1B44u; break;
        case 0x1B44u:
            vm->cpu.ip = 0x1B44u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1B46u; break;
        case 0x1B46u:
            vm->cpu.ip = 0x1B46u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B75u : 0x1B48u; break;
        case 0x1B48u:
            vm->cpu.ip = 0x1B48u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1B4Bu; break;
        case 0x1B4Bu:
            vm->cpu.ip = 0x1B4Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B4Eu; break;
        case 0x1B4Eu:
            vm->cpu.ip = 0x1B4Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1B50u; break;
        case 0x1B50u:
            vm->cpu.ip = 0x1B50u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B51u; break;
        case 0x1B51u:
            vm->cpu.ip = 0x1B51u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1B53u; break;
        case 0x1B53u:
            vm->cpu.ip = 0x1B53u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B54u; break;
        case 0x1B54u:
            vm->cpu.ip = 0x1B54u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x1B56u; break;
        case 0x1B56u:
            vm->cpu.ip = 0x1B56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B57u; break;
        case 0x1B57u:
            vm->cpu.ip = 0x1B57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B59u; break;
        case 0x1B59u:
            vm->cpu.ip = 0x1B59u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B5Au; break;
        case 0x1B5Au:
            vm->cpu.ip = 0x1B5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B5Cu; break;
        case 0x1B5Cu:
            vm->cpu.ip = 0x1B5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B5Du; break;
        case 0x1B5Du:
            vm->cpu.ip = 0x1B5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x1B60u; break;
        case 0x1B60u:
            vm->cpu.ip = 0x1B60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B61u; break;
        case 0x1B61u:
            vm->cpu.ip = 0x1B61u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE7u));
            pc = 0x1B64u; break;
        case 0x1B64u:
            vm->cpu.ip = 0x1B64u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B65u; break;
        case 0x1B65u:
            vm->cpu.ip = 0x1B65u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B66u; break;
        case 0x1B66u:
            vm->cpu.ip = 0x1B66u;
            vm->cpu.di = (uint16_t)(0x1A96u);
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B6Au; break;
        case 0x1B6Au:
            vm->cpu.ip = 0x1B6Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B6Bu; break;
        case 0x1B6Bu:
            vm->cpu.ip = 0x1B6Bu;
            st = pr_vm_call_far(vm, 0x1B70u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B70u:
            vm->cpu.ip = 0x1B70u;
            st = pr_vm_call_far(vm, 0x1B75u, 0x00B0u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B75u:
            vm->cpu.ip = 0x1B75u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1B7Du; break;
        case 0x1B7Du:
            vm->cpu.ip = 0x1B7Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1B82u; break;
        case 0x1B82u:
            vm->cpu.ip = 0x1B82u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1B85u; break;
        case 0x1B85u:
            vm->cpu.ip = 0x1B85u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B88u; break;
        case 0x1B88u:
            vm->cpu.ip = 0x1B88u;
            pc = 0x1ABDu; break;
        case 0x1B8Bu:
            vm->cpu.ip = 0x1B8Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1B8Du; break;
        case 0x1B8Du:
            vm->cpu.ip = 0x1B8Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1B8Eu; break;
        case 0x1B8Eu:
            vm->cpu.ip = 0x1B8Eu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1aaa(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_1aaa(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
