#include "poolrad/batch16c_vm.h"

/* OVL_0086_0A91: canonical_seg=0x0086 entry=0x0A91 reachable_end=0x0BAE (285 code B, 399 bound B) */
pr_vm_status pr_vm_body_ovl_0086_0a91(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0A91u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0018u));
            pc = 0x0A97u; break;
        case 0x0A97u:
            vm->cpu.ip = 0x0A97u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DB5u)));
            pc = 0x0A9Au; break;
        case 0x0A9Au:
            vm->cpu.ip = 0x0A9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DB7u))));
            pc = 0x0A9Eu; break;
        case 0x0A9Eu:
            vm->cpu.ip = 0x0A9Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AAEu : 0x0AA0u; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0AA7u; break;
        case 0x0AA7u:
            vm->cpu.ip = 0x0AA7u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DB5u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AAAu; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DB7u), (uint16_t)(vm->cpu.dx));
            pc = 0x0AAEu; break;
        case 0x0AAEu:
            vm->cpu.ip = 0x0AAEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0AB5u; break;
        case 0x0AB5u:
            vm->cpu.ip = 0x0AB5u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C95u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C97u), (uint16_t)(vm->cpu.dx));
            pc = 0x0ABCu; break;
        case 0x0ABCu:
            vm->cpu.ip = 0x0ABCu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(0x01u));
            pc = 0x0AC1u; break;
        case 0x0AC1u:
            vm->cpu.ip = 0x0AC1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AC4u; break;
        case 0x0AC4u:
            vm->cpu.ip = 0x0AC4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0AC8u; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0ACBu; break;
        case 0x0ACBu:
            vm->cpu.ip = 0x0ACBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0ACFu; break;
        case 0x0ACFu:
            vm->cpu.ip = 0x0ACFu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0AD1u; break;
        case 0x0AD1u:
            vm->cpu.ip = 0x0AD1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3201u))));
            pc = 0x0AD7u; break;
        case 0x0AD7u:
            vm->cpu.ip = 0x0AD7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0AD9u; break;
        case 0x0AD9u:
            vm->cpu.ip = 0x0AD9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0ADEu : 0x0ADBu; break;
        case 0x0ADBu:
            vm->cpu.ip = 0x0ADBu;
            pc = 0x0BA8u; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0AE0u; break;
        case 0x0AE0u:
            vm->cpu.ip = 0x0AE0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B32u : 0x0AE2u; break;
        case 0x0AE2u:
            vm->cpu.ip = 0x0AE2u;
            st = pr_vm_call_far(vm, 0x0AE7u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AEBu; break;
        case 0x0AEBu:
            vm->cpu.ip = 0x0AEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AECu; break;
        case 0x0AECu:
            vm->cpu.ip = 0x0AECu;
            vm->cpu.di = (uint16_t)(0x0A7Eu);
            pc = 0x0AEFu; break;
        case 0x0AEFu:
            vm->cpu.ip = 0x0AEFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AF0u; break;
        case 0x0AF0u:
            vm->cpu.ip = 0x0AF0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            st = pr_vm_call_far(vm, 0x0AF6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AF6u:
            vm->cpu.ip = 0x0AF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0AF8u; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AF9u; break;
        case 0x0AF9u:
            vm->cpu.ip = 0x0AF9u;
            vm->cpu.di = (uint16_t)(0x6DB5u);
            pc = 0x0AFCu; break;
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0AFDu; break;
        case 0x0AFDu:
            vm->cpu.ip = 0x0AFDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            st = pr_vm_call_far(vm, 0x0B03u, 0x00BAu, 0x2C48u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B03u:
            vm->cpu.ip = 0x0B03u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DB5u)));
            pc = 0x0B06u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DB7u))));
            pc = 0x0B0Au; break;
        case 0x0B0Au:
            vm->cpu.ip = 0x0B0Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B22u : 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C95u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B11u; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C97u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(0x00u));
            pc = 0x0B19u; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B1Cu; break;
        case 0x0B1Cu:
            vm->cpu.ip = 0x0B1Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0B20u; break;
        case 0x0B20u:
            vm->cpu.ip = 0x0B20u;
            pc = 0x0B30u; break;
        case 0x0B22u:
            vm->cpu.ip = 0x0B22u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DB5u)));
            pc = 0x0B25u; break;
        case 0x0B25u:
            vm->cpu.ip = 0x0B25u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DB7u)));
            pc = 0x0B29u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C95u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B2Cu; break;
        case 0x0B2Cu:
            vm->cpu.ip = 0x0B2Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C97u), (uint16_t)(vm->cpu.dx));
            pc = 0x0B30u; break;
        case 0x0B30u:
            vm->cpu.ip = 0x0B30u;
            pc = 0x0BA8u; break;
        case 0x0B32u:
            vm->cpu.ip = 0x0B32u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x0B34u; break;
        case 0x0B34u:
            vm->cpu.ip = 0x0B34u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BA1u : 0x0B36u; break;
        case 0x0B36u:
            vm->cpu.ip = 0x0B36u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0B3Au; break;
        case 0x0B3Au:
            vm->cpu.ip = 0x0B3Au;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0B3Eu; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x0B41u; break;
        case 0x0B41u:
            vm->cpu.ip = 0x0B41u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B43u; break;
        case 0x0B43u:
            vm->cpu.ip = 0x0B43u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B45u; break;
        case 0x0B45u:
            vm->cpu.ip = 0x0B45u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B49u; break;
        case 0x0B49u:
            vm->cpu.ip = 0x0B49u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.cx));
            pc = 0x0B4Du; break;
        case 0x0B4Du:
            vm->cpu.ip = 0x0B4Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.bx));
            pc = 0x0B51u; break;
        case 0x0B51u:
            vm->cpu.ip = 0x0B51u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B56u; break;
        case 0x0B56u:
            vm->cpu.ip = 0x0B56u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B5Au; break;
        case 0x0B5Au:
            vm->cpu.ip = 0x0B5Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B5Cu; break;
        case 0x0B5Cu:
            vm->cpu.ip = 0x0B5Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x0B60u; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0B65u; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u))));
            pc = 0x0B6Au; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0B9Fu : 0x0B6Cu; break;
        case 0x0B6Cu:
            vm->cpu.ip = 0x0B6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x0B6Fu; break;
        case 0x0B6Fu:
            vm->cpu.ip = 0x0B6Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B71u; break;
        case 0x0B71u:
            vm->cpu.ip = 0x0B71u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B75u; break;
        case 0x0B75u:
            vm->cpu.ip = 0x0B75u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B77u; break;
        case 0x0B77u:
            vm->cpu.ip = 0x0B77u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x0B7Bu; break;
        case 0x0B7Bu:
            vm->cpu.ip = 0x0B7Bu;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0B80u; break;
        case 0x0B80u:
            vm->cpu.ip = 0x0B80u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x0B85u; break;
        case 0x0B85u:
            vm->cpu.ip = 0x0B85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0B8Bu; break;
        case 0x0B8Bu:
            vm->cpu.ip = 0x0B8Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B8Du; break;
        case 0x0B8Du:
            vm->cpu.ip = 0x0B8Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B8Fu; break;
        case 0x0B8Fu:
            vm->cpu.ip = 0x0B8Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B91u; break;
        case 0x0B91u:
            vm->cpu.ip = 0x0B91u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.cx));
            pc = 0x0B95u; break;
        case 0x0B95u:
            vm->cpu.ip = 0x0B95u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.bx));
            pc = 0x0B99u; break;
        case 0x0B99u:
            vm->cpu.ip = 0x0B99u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6C94u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0B9Du; break;
        case 0x0B9Du:
            vm->cpu.ip = 0x0B9Du;
            pc = 0x0B51u; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            pc = 0x0BA8u; break;
        case 0x0BA1u:
            vm->cpu.ip = 0x0BA1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0BA8u; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0BAAu; break;
        case 0x0BAAu:
            vm->cpu.ip = 0x0BAAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_0a91(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_0a91(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
