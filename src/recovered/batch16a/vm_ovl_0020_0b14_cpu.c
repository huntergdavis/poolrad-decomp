#include "poolrad/batch16a_vm.h"

/* OVL_0020_0B14: canonical_seg=0x0020 entry=0x0B14 reachable_end=0x0C06 (242 code B, 242 bound B) */
pr_vm_status pr_vm_body_ovl_0020_0b14(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B14u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0B15u; break;
        case 0x0B15u:
            vm->cpu.ip = 0x0B15u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Au));
            pc = 0x0B1Au; break;
        case 0x0B1Au:
            vm->cpu.ip = 0x0B1Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(0x01u));
            pc = 0x0B1Eu; break;
        case 0x0B1Eu:
            vm->cpu.ip = 0x0B1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0B20u; break;
        case 0x0B20u:
            vm->cpu.ip = 0x0B20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B21u; break;
        case 0x0B21u:
            vm->cpu.ip = 0x0B21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0B23u; break;
        case 0x0B23u:
            vm->cpu.ip = 0x0B23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B24u; break;
        case 0x0B24u:
            vm->cpu.ip = 0x0B24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0B26u; break;
        case 0x0B26u:
            vm->cpu.ip = 0x0B26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0B29u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B2Au; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B2Cu; break;
        case 0x0B2Cu:
            vm->cpu.ip = 0x0B2Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0B2Fu; break;
        case 0x0B2Fu:
            vm->cpu.ip = 0x0B2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B30u; break;
        case 0x0B30u:
            vm->cpu.ip = 0x0B30u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDFu));
            pc = 0x0B33u; break;
        case 0x0B33u:
            vm->cpu.ip = 0x0B33u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B34u; break;
        case 0x0B34u:
            vm->cpu.ip = 0x0B34u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B35u; break;
        case 0x0B35u:
            vm->cpu.ip = 0x0B35u;
            vm->cpu.di = (uint16_t)(0x0B02u);
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B3Au; break;
        case 0x0B3Au:
            vm->cpu.ip = 0x0B3Au;
            st = pr_vm_call_far(vm, 0x0B3Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B3Fu:
            vm->cpu.ip = 0x0B3Fu;
            st = pr_vm_call_far(vm, 0x0B44u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B44u:
            vm->cpu.ip = 0x0B44u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x0B4Bu; break;
        case 0x0B4Bu:
            vm->cpu.ip = 0x0B4Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B4Eu; break;
        case 0x0B4Eu:
            vm->cpu.ip = 0x0B4Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0B51u; break;
        case 0x0B51u:
            vm->cpu.ip = 0x0B51u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u)));
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x0B57u; break;
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B89u : 0x0B59u; break;
        case 0x0B59u:
            vm->cpu.ip = 0x0B59u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0B5Bu; break;
        case 0x0B5Bu:
            vm->cpu.ip = 0x0B5Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0B5Du; break;
        case 0x0B5Du:
            vm->cpu.ip = 0x0B5Du;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0B5Eu; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B5Fu; break;
        case 0x0B5Fu:
            vm->cpu.ip = 0x0B5Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u)));
            pc = 0x0B62u; break;
        case 0x0B62u:
            vm->cpu.ip = 0x0B62u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u)));
            pc = 0x0B65u; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B67u; break;
        case 0x0B67u:
            vm->cpu.ip = 0x0B67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B68u; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B6Au; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B6Bu; break;
        case 0x0B6Bu:
            vm->cpu.ip = 0x0B6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B6Du; break;
        case 0x0B6Du:
            vm->cpu.ip = 0x0B6Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B70u; break;
        case 0x0B70u:
            vm->cpu.ip = 0x0B70u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B71u; break;
        case 0x0B71u:
            vm->cpu.ip = 0x0B71u;
            st = pr_vm_call_far(vm, 0x0B76u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u)));
            pc = 0x0B79u; break;
        case 0x0B79u:
            vm->cpu.ip = 0x0B79u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0B81u; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B84u; break;
        case 0x0B84u:
            vm->cpu.ip = 0x0B84u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0B87u; break;
        case 0x0B87u:
            vm->cpu.ip = 0x0B87u;
            pc = 0x0B51u; break;
        case 0x0B89u:
            vm->cpu.ip = 0x0B89u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x0B90u; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0B93u; break;
        case 0x0B93u:
            vm->cpu.ip = 0x0B93u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0B96u; break;
        case 0x0B96u:
            vm->cpu.ip = 0x0B96u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDCu));
            pc = 0x0B99u; break;
        case 0x0B99u:
            vm->cpu.ip = 0x0B99u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B9Au; break;
        case 0x0B9Au:
            vm->cpu.ip = 0x0B9Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B9Bu; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            vm->cpu.di = (uint16_t)(0x0B07u);
            pc = 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B9Fu; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BA0u; break;
        case 0x0BA0u:
            vm->cpu.ip = 0x0BA0u;
            st = pr_vm_call_far(vm, 0x0BA5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BA5u:
            vm->cpu.ip = 0x0BA5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0BA8u; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BA9u; break;
        case 0x0BA9u:
            vm->cpu.ip = 0x0BA9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BAAu; break;
        case 0x0BAAu:
            vm->cpu.ip = 0x0BAAu;
            vm->cpu.di = (uint16_t)(0x0B0Fu);
            pc = 0x0BADu; break;
        case 0x0BADu:
            vm->cpu.ip = 0x0BADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BAFu; break;
        case 0x0BAFu:
            vm->cpu.ip = 0x0BAFu;
            st = pr_vm_call_far(vm, 0x0BB4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BB4u:
            vm->cpu.ip = 0x0BB4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BB7u; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0BB9u; break;
        case 0x0BB9u:
            vm->cpu.ip = 0x0BB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BBAu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0BBCu; break;
        case 0x0BBCu:
            vm->cpu.ip = 0x0BBCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BBDu; break;
        case 0x0BBDu:
            vm->cpu.ip = 0x0BBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0BBFu; break;
        case 0x0BBFu:
            vm->cpu.ip = 0x0BBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0BC2u; break;
        case 0x0BC2u:
            vm->cpu.ip = 0x0BC2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC3u; break;
        case 0x0BC3u:
            vm->cpu.ip = 0x0BC3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0BC5u; break;
        case 0x0BC5u:
            vm->cpu.ip = 0x0BC5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC6u; break;
        case 0x0BC6u:
            vm->cpu.ip = 0x0BC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0BC8u; break;
        case 0x0BC8u:
            vm->cpu.ip = 0x0BC8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC9u; break;
        case 0x0BC9u:
            vm->cpu.ip = 0x0BC9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0BCCu; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0BCFu; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0BD1u; break;
        case 0x0BD1u:
            vm->cpu.ip = 0x0BD1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BD2u; break;
        case 0x0BD2u:
            vm->cpu.ip = 0x0BD2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x0BD5u; break;
        case 0x0BD5u:
            vm->cpu.ip = 0x0BD5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BD7u; break;
        case 0x0BD7u:
            vm->cpu.ip = 0x0BD7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BDAu; break;
        case 0x0BDAu:
            vm->cpu.ip = 0x0BDAu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BDCu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0BDFu; break;
        case 0x0BDFu:
            vm->cpu.ip = 0x0BDFu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0BE0u; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BE1u; break;
        case 0x0BE1u:
            vm->cpu.ip = 0x0BE1u;
            st = pr_vm_call_far(vm, 0x0BE6u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BE6u:
            vm->cpu.ip = 0x0BE6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0BE9u; break;
        case 0x0BE9u:
            vm->cpu.ip = 0x0BE9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BECu; break;
        case 0x0BECu:
            vm->cpu.ip = 0x0BECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0BEFu; break;
        case 0x0BEFu:
            vm->cpu.ip = 0x0BEFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0BF2u; break;
        case 0x0BF2u:
            vm->cpu.ip = 0x0BF2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x0BFCu; break;
        case 0x0BFCu:
            vm->cpu.ip = 0x0BFCu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x0C00u; break;
        case 0x0C00u:
            vm->cpu.ip = 0x0C00u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0C02u; break;
        case 0x0C02u:
            vm->cpu.ip = 0x0C02u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0C03u; break;
        case 0x0C03u:
            vm->cpu.ip = 0x0C03u;
            pr_vm_retf(vm, 0x0010u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_0b14(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0020u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0020_0b14(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
