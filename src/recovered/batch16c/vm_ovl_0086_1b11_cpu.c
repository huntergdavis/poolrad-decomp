#include "poolrad/batch16c_vm.h"

/* OVL_0086_1B11: canonical_seg=0x0086 entry=0x1B11 reachable_end=0x1F35 (1060 code B, 1072 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1b11(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1B11u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1B11u:
            vm->cpu.ip = 0x1B11u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1B12u; break;
        case 0x1B12u:
            vm->cpu.ip = 0x1B12u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1B14u; break;
        case 0x1B14u:
            vm->cpu.ip = 0x1B14u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Au));
            pc = 0x1B17u; break;
        case 0x1B17u:
            vm->cpu.ip = 0x1B17u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x1B1Cu; break;
        case 0x1B1Cu:
            vm->cpu.ip = 0x1B1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1B1Fu; break;
        case 0x1B1Fu:
            vm->cpu.ip = 0x1B1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B20u; break;
        case 0x1B20u:
            vm->cpu.ip = 0x1B20u;
            st = pr_vm_call_far(vm, 0x1B25u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B28u; break;
        case 0x1B28u:
            vm->cpu.ip = 0x1B28u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x00u));
            pc = 0x1B2Cu; break;
        case 0x1B2Cu:
            vm->cpu.ip = 0x1B2Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu)));
            pc = 0x1B2Fu; break;
        case 0x1B2Fu:
            vm->cpu.ip = 0x1B2Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu)));
            pc = 0x1B33u; break;
        case 0x1B33u:
            vm->cpu.ip = 0x1B33u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B36u; break;
        case 0x1B36u:
            vm->cpu.ip = 0x1B36u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B39u; break;
        case 0x1B39u:
            vm->cpu.ip = 0x1B39u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu)));
            pc = 0x1B3Cu; break;
        case 0x1B3Cu:
            vm->cpu.ip = 0x1B3Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu))));
            pc = 0x1B40u; break;
        case 0x1B40u:
            vm->cpu.ip = 0x1B40u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B61u : 0x1B42u; break;
        case 0x1B42u:
            vm->cpu.ip = 0x1B42u;
            vm->cpu.ax = (uint16_t)(0x0013u);
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B46u; break;
        case 0x1B46u:
            vm->cpu.ip = 0x1B46u;
            st = pr_vm_call_far(vm, 0x1B4Bu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B4Bu:
            vm->cpu.ip = 0x1B4Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu), (uint16_t)(vm->cpu.ax));
            pc = 0x1B4Eu; break;
        case 0x1B4Eu:
            vm->cpu.ip = 0x1B4Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B52u; break;
        case 0x1B52u:
            vm->cpu.ip = 0x1B52u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu)));
            pc = 0x1B55u; break;
        case 0x1B55u:
            vm->cpu.ip = 0x1B55u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu)));
            pc = 0x1B59u; break;
        case 0x1B59u:
            vm->cpu.ip = 0x1B59u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B5Cu; break;
        case 0x1B5Cu:
            vm->cpu.ip = 0x1B5Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B5Fu; break;
        case 0x1B5Fu:
            vm->cpu.ip = 0x1B5Fu;
            pc = 0x1BBFu; break;
        case 0x1B61u:
            vm->cpu.ip = 0x1B61u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B64u; break;
        case 0x1B64u:
            vm->cpu.ip = 0x1B64u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u))));
            pc = 0x1B6Cu; break;
        case 0x1B6Cu:
            vm->cpu.ip = 0x1B6Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x1B9Au : 0x1B6Eu; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B71u; break;
        case 0x1B71u:
            vm->cpu.ip = 0x1B71u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x1B74u; break;
        case 0x1B74u:
            vm->cpu.ip = 0x1B74u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1B7Cu; break;
        case 0x1B7Cu:
            vm->cpu.ip = 0x1B7Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B87u : 0x1B7Eu; break;
        case 0x1B7Eu:
            vm->cpu.ip = 0x1B7Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1B82u; break;
        case 0x1B82u:
            vm->cpu.ip = 0x1B82u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B87u : 0x1B84u; break;
        case 0x1B84u:
            vm->cpu.ip = 0x1B84u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1B87u; break;
        case 0x1B87u:
            vm->cpu.ip = 0x1B87u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B8Au; break;
        case 0x1B8Au:
            vm->cpu.ip = 0x1B8Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x1B8Eu; break;
        case 0x1B8Eu:
            vm->cpu.ip = 0x1B8Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x1B92u; break;
        case 0x1B92u:
            vm->cpu.ip = 0x1B92u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B95u; break;
        case 0x1B95u:
            vm->cpu.ip = 0x1B95u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B98u; break;
        case 0x1B98u:
            vm->cpu.ip = 0x1B98u;
            pc = 0x1B61u; break;
        case 0x1B9Au:
            vm->cpu.ip = 0x1B9Au;
            vm->cpu.ax = (uint16_t)(0x0013u);
            pc = 0x1B9Du; break;
        case 0x1B9Du:
            vm->cpu.ip = 0x1B9Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B9Eu; break;
        case 0x1B9Eu:
            vm->cpu.ip = 0x1B9Eu;
            st = pr_vm_call_far(vm, 0x1BA3u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BA3u:
            vm->cpu.ip = 0x1BA3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1BA6u; break;
        case 0x1BA6u:
            vm->cpu.ip = 0x1BA6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BAAu; break;
        case 0x1BAAu:
            vm->cpu.ip = 0x1BAAu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint16_t)(vm->cpu.dx));
            pc = 0x1BAEu; break;
        case 0x1BAEu:
            vm->cpu.ip = 0x1BAEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1BB1u; break;
        case 0x1BB1u:
            vm->cpu.ip = 0x1BB1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x1BB5u; break;
        case 0x1BB5u:
            vm->cpu.ip = 0x1BB5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x1BB9u; break;
        case 0x1BB9u:
            vm->cpu.ip = 0x1BB9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BBCu; break;
        case 0x1BBCu:
            vm->cpu.ip = 0x1BBCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1BBFu; break;
        case 0x1BBFu:
            vm->cpu.ip = 0x1BBFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1BC2u; break;
        case 0x1BC2u:
            vm->cpu.ip = 0x1BC2u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1BC3u; break;
        case 0x1BC3u:
            vm->cpu.ip = 0x1BC3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BC4u; break;
        case 0x1BC4u:
            vm->cpu.ip = 0x1BC4u;
            vm->cpu.ax = (uint16_t)(0x0013u);
            pc = 0x1BC7u; break;
        case 0x1BC7u:
            vm->cpu.ip = 0x1BC7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BC8u; break;
        case 0x1BC8u:
            vm->cpu.ip = 0x1BC8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1BCAu; break;
        case 0x1BCAu:
            vm->cpu.ip = 0x1BCAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BCBu; break;
        case 0x1BCBu:
            vm->cpu.ip = 0x1BCBu;
            st = pr_vm_call_far(vm, 0x1BD0u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BD0u:
            vm->cpu.ip = 0x1BD0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1BD4u; break;
        case 0x1BD4u:
            vm->cpu.ip = 0x1BD4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1BD8u; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x28u));
            pc = 0x1BDAu; break;
        case 0x1BDAu:
            vm->cpu.ip = 0x1BDAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BDBu; break;
        case 0x1BDBu:
            vm->cpu.ip = 0x1BDBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x1BDEu; break;
        case 0x1BDEu:
            vm->cpu.ip = 0x1BDEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1BE0u; break;
        case 0x1BE0u:
            vm->cpu.ip = 0x1BE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BE1u; break;
        case 0x1BE1u:
            vm->cpu.ip = 0x1BE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x1BE4u; break;
        case 0x1BE4u:
            vm->cpu.ip = 0x1BE4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1BE6u; break;
        case 0x1BE6u:
            vm->cpu.ip = 0x1BE6u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1BE8u; break;
        case 0x1BE8u:
            vm->cpu.ip = 0x1BE8u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1BEAu; break;
        case 0x1BEAu:
            vm->cpu.ip = 0x1BEAu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1BECu; break;
        case 0x1BECu:
            vm->cpu.ip = 0x1BECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x1BEFu; break;
        case 0x1BEFu:
            vm->cpu.ip = 0x1BEFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1BF1u; break;
        case 0x1BF1u:
            vm->cpu.ip = 0x1BF1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1BF3u; break;
        case 0x1BF3u:
            vm->cpu.ip = 0x1BF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BF4u; break;
        case 0x1BF4u:
            vm->cpu.ip = 0x1BF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1BF6u; break;
        case 0x1BF6u:
            vm->cpu.ip = 0x1BF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BF7u; break;
        case 0x1BF7u:
            vm->cpu.ip = 0x1BF7u;
            st = pr_vm_call_far(vm, 0x1BFCu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BFCu:
            vm->cpu.ip = 0x1BFCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1BFFu; break;
        case 0x1BFFu:
            vm->cpu.ip = 0x1BFFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1C03u; break;
        case 0x1C03u:
            vm->cpu.ip = 0x1C03u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C06u; break;
        case 0x1C06u:
            vm->cpu.ip = 0x1C06u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x1C09u; break;
        case 0x1C09u:
            vm->cpu.ip = 0x1C09u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x1C0Du; break;
        case 0x1C0Du:
            vm->cpu.ip = 0x1C0Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x1C10u; break;
        case 0x1C10u:
            vm->cpu.ip = 0x1C10u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0012u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C17u; break;
        case 0x1C17u:
            vm->cpu.ip = 0x1C17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x1C1Au; break;
        case 0x1C1Au:
            vm->cpu.ip = 0x1C1Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C1Du; break;
        case 0x1C1Du:
            vm->cpu.ip = 0x1C1Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C21u; break;
        case 0x1C21u:
            vm->cpu.ip = 0x1C21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x1C24u; break;
        case 0x1C24u:
            vm->cpu.ip = 0x1C24u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1C27u; break;
        case 0x1C27u:
            vm->cpu.ip = 0x1C27u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C2Bu; break;
        case 0x1C2Bu:
            vm->cpu.ip = 0x1C2Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x01u));
            pc = 0x1C2Fu; break;
        case 0x1C2Fu:
            vm->cpu.ip = 0x1C2Fu;
            pc = 0x1C34u; break;
        case 0x1C31u:
            vm->cpu.ip = 0x1C31u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1C34u; break;
        case 0x1C34u:
            vm->cpu.ip = 0x1C34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1C37u; break;
        case 0x1C37u:
            vm->cpu.ip = 0x1C37u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C3Bu; break;
        case 0x1C3Bu:
            vm->cpu.ip = 0x1C3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x290Du))));
            pc = 0x1C3Fu; break;
        case 0x1C3Fu:
            vm->cpu.ip = 0x1C3Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C42u; break;
        case 0x1C42u:
            vm->cpu.ip = 0x1C42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1C45u; break;
        case 0x1C45u:
            vm->cpu.ip = 0x1C45u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C47u; break;
        case 0x1C47u:
            vm->cpu.ip = 0x1C47u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C49u; break;
        case 0x1C49u:
            vm->cpu.ip = 0x1C49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x1C4Du; break;
        case 0x1C4Du:
            vm->cpu.ip = 0x1C4Du;
            pr_vm_cbw(vm);
            pc = 0x1C4Eu; break;
        case 0x1C4Eu:
            vm->cpu.ip = 0x1C4Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1C50u; break;
        case 0x1C50u:
            vm->cpu.ip = 0x1C50u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x1C53u; break;
        case 0x1C53u:
            vm->cpu.ip = 0x1C53u;
            pr_vm_cbw(vm);
            pc = 0x1C54u; break;
        case 0x1C54u:
            vm->cpu.ip = 0x1C54u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1C56u; break;
        case 0x1C56u:
            vm->cpu.ip = 0x1C56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C57u; break;
        case 0x1C57u:
            vm->cpu.ip = 0x1C57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1C5Au; break;
        case 0x1C5Au:
            vm->cpu.ip = 0x1C5Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C5Cu; break;
        case 0x1C5Cu:
            vm->cpu.ip = 0x1C5Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C5Eu; break;
        case 0x1C5Eu:
            vm->cpu.ip = 0x1C5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x1C62u; break;
        case 0x1C62u:
            vm->cpu.ip = 0x1C62u;
            pr_vm_cbw(vm);
            pc = 0x1C63u; break;
        case 0x1C63u:
            vm->cpu.ip = 0x1C63u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1C65u; break;
        case 0x1C65u:
            vm->cpu.ip = 0x1C65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x1C68u; break;
        case 0x1C68u:
            vm->cpu.ip = 0x1C68u;
            pr_vm_cbw(vm);
            pc = 0x1C69u; break;
        case 0x1C69u:
            vm->cpu.ip = 0x1C69u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1C6Bu; break;
        case 0x1C6Bu:
            vm->cpu.ip = 0x1C6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C6Cu; break;
        case 0x1C6Cu:
            vm->cpu.ip = 0x1C6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1C6Fu; break;
        case 0x1C6Fu:
            vm->cpu.ip = 0x1C6Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C71u; break;
        case 0x1C71u:
            vm->cpu.ip = 0x1C71u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C73u; break;
        case 0x1C73u:
            vm->cpu.ip = 0x1C73u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u));
            pc = 0x1C76u; break;
        case 0x1C76u:
            vm->cpu.ip = 0x1C76u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C77u; break;
        case 0x1C77u:
            vm->cpu.ip = 0x1C77u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C78u; break;
        case 0x1C78u:
            vm->cpu.ip = 0x1C78u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x1C7Bu; break;
        case 0x1C7Bu:
            vm->cpu.ip = 0x1C7Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C7Cu; break;
        case 0x1C7Cu:
            vm->cpu.ip = 0x1C7Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C7Du; break;
        case 0x1C7Du:
            vm->cpu.ip = 0x1C7Du;
            st = pr_vm_call_far(vm, 0x1C82u, 0x03E0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C82u:
            vm->cpu.ip = 0x1C82u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1C86u; break;
        case 0x1C86u:
            vm->cpu.ip = 0x1C86u;
            pc = pr_cc_be(&vm->cpu) ? 0x1CABu : 0x1C88u; break;
        case 0x1C88u:
            vm->cpu.ip = 0x1C88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x1C8Bu; break;
        case 0x1C8Bu:
            vm->cpu.ip = 0x1C8Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C8Du; break;
        case 0x1C8Du:
            vm->cpu.ip = 0x1C8Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C8Fu; break;
        case 0x1C8Fu:
            vm->cpu.ip = 0x1C8Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C91u; break;
        case 0x1C91u:
            vm->cpu.ip = 0x1C91u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C93u; break;
        case 0x1C93u:
            vm->cpu.ip = 0x1C93u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x2744u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x1C98u; break;
        case 0x1C98u:
            vm->cpu.ip = 0x1C98u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1CABu : 0x1C9Au; break;
        case 0x1C9Au:
            vm->cpu.ip = 0x1C9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1C9Du; break;
        case 0x1C9Du:
            vm->cpu.ip = 0x1C9Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C9Fu; break;
        case 0x1C9Fu:
            vm->cpu.ip = 0x1C9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1CA2u; break;
        case 0x1CA2u:
            vm->cpu.ip = 0x1CA2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1CA4u; break;
        case 0x1CA4u:
            vm->cpu.ip = 0x1CA4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Bu), (uint8_t)(0x01u));
            pc = 0x1CA9u; break;
        case 0x1CA9u:
            vm->cpu.ip = 0x1CA9u;
            pc = 0x1CBAu; break;
        case 0x1CABu:
            vm->cpu.ip = 0x1CABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1CAEu; break;
        case 0x1CAEu:
            vm->cpu.ip = 0x1CAEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1CB0u; break;
        case 0x1CB0u:
            vm->cpu.ip = 0x1CB0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1CB3u; break;
        case 0x1CB3u:
            vm->cpu.ip = 0x1CB3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1CB5u; break;
        case 0x1CB5u:
            vm->cpu.ip = 0x1CB5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Bu), (uint8_t)(0x00u));
            pc = 0x1CBAu; break;
        case 0x1CBAu:
            vm->cpu.ip = 0x1CBAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Eu); }
            pc = 0x1CBEu; break;
        case 0x1CBEu:
            vm->cpu.ip = 0x1CBEu;
            pc = pr_cc_e(&vm->cpu) ? 0x1CC3u : 0x1CC0u; break;
        case 0x1CC0u:
            vm->cpu.ip = 0x1CC0u;
            pc = 0x1DC1u; break;
        case 0x1CC3u:
            vm->cpu.ip = 0x1CC3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu)));
            pc = 0x1CC6u; break;
        case 0x1CC6u:
            vm->cpu.ip = 0x1CC6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu)));
            pc = 0x1CCAu; break;
        case 0x1CCAu:
            vm->cpu.ip = 0x1CCAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1CCDu; break;
        case 0x1CCDu:
            vm->cpu.ip = 0x1CCDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1CD0u; break;
        case 0x1CD0u:
            vm->cpu.ip = 0x1CD0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1CD3u; break;
        case 0x1CD3u:
            vm->cpu.ip = 0x1CD3u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1CD6u; break;
        case 0x1CD6u:
            vm->cpu.ip = 0x1CD6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CDBu : 0x1CD8u; break;
        case 0x1CD8u:
            vm->cpu.ip = 0x1CD8u;
            pc = 0x1DBEu; break;
        case 0x1CDBu:
            vm->cpu.ip = 0x1CDBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1CDEu; break;
        case 0x1CDEu:
            vm->cpu.ip = 0x1CDEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1CE1u; break;
        case 0x1CE1u:
            vm->cpu.ip = 0x1CE1u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1CE4u; break;
        case 0x1CE4u:
            vm->cpu.ip = 0x1CE4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CEEu : 0x1CE6u; break;
        case 0x1CE6u:
            vm->cpu.ip = 0x1CE6u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1CE9u; break;
        case 0x1CE9u:
            vm->cpu.ip = 0x1CE9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CEEu : 0x1CEBu; break;
        case 0x1CEBu:
            vm->cpu.ip = 0x1CEBu;
            pc = 0x1DAAu; break;
        case 0x1CEEu:
            vm->cpu.ip = 0x1CEEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x01u));
            pc = 0x1CF2u; break;
        case 0x1CF2u:
            vm->cpu.ip = 0x1CF2u;
            pc = 0x1CF7u; break;
        case 0x1CF4u:
            vm->cpu.ip = 0x1CF4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1CF7u; break;
        case 0x1CF7u:
            vm->cpu.ip = 0x1CF7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1CFAu; break;
        case 0x1CFAu:
            vm->cpu.ip = 0x1CFAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1CFCu; break;
        case 0x1CFCu:
            vm->cpu.ip = 0x1CFCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1CFFu; break;
        case 0x1CFFu:
            vm->cpu.ip = 0x1CFFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1D01u; break;
        case 0x1D01u:
            vm->cpu.ip = 0x1D01u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1D06u; break;
        case 0x1D06u:
            vm->cpu.ip = 0x1D06u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D0Bu : 0x1D08u; break;
        case 0x1D08u:
            vm->cpu.ip = 0x1D08u;
            pc = 0x1DA1u; break;
        case 0x1D0Bu:
            vm->cpu.ip = 0x1D0Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1D0Eu; break;
        case 0x1D0Eu:
            vm->cpu.ip = 0x1D0Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D10u; break;
        case 0x1D10u:
            vm->cpu.ip = 0x1D10u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D12u; break;
        case 0x1D12u:
            vm->cpu.ip = 0x1D12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x1D16u; break;
        case 0x1D16u:
            vm->cpu.ip = 0x1D16u;
            pr_vm_cbw(vm);
            pc = 0x1D17u; break;
        case 0x1D17u:
            vm->cpu.ip = 0x1D17u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D19u; break;
        case 0x1D19u:
            vm->cpu.ip = 0x1D19u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x1D1Cu; break;
        case 0x1D1Cu:
            vm->cpu.ip = 0x1D1Cu;
            pr_vm_cbw(vm);
            pc = 0x1D1Du; break;
        case 0x1D1Du:
            vm->cpu.ip = 0x1D1Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1D1Fu; break;
        case 0x1D1Fu:
            vm->cpu.ip = 0x1D1Fu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D21u; break;
        case 0x1D21u:
            vm->cpu.ip = 0x1D21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1D24u; break;
        case 0x1D24u:
            vm->cpu.ip = 0x1D24u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D26u; break;
        case 0x1D26u:
            vm->cpu.ip = 0x1D26u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D28u; break;
        case 0x1D28u:
            vm->cpu.ip = 0x1D28u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x290Du))));
            pc = 0x1D2Cu; break;
        case 0x1D2Cu:
            vm->cpu.ip = 0x1D2Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D2Eu; break;
        case 0x1D2Eu:
            vm->cpu.ip = 0x1D2Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D30u; break;
        case 0x1D30u:
            vm->cpu.ip = 0x1D30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x1D34u; break;
        case 0x1D34u:
            vm->cpu.ip = 0x1D34u;
            pr_vm_cbw(vm);
            pc = 0x1D35u; break;
        case 0x1D35u:
            vm->cpu.ip = 0x1D35u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D37u; break;
        case 0x1D37u:
            vm->cpu.ip = 0x1D37u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D3Au; break;
        case 0x1D3Au:
            vm->cpu.ip = 0x1D3Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1D3Eu; break;
        case 0x1D3Eu:
            vm->cpu.ip = 0x1D3Eu;
            pr_vm_cbw(vm);
            pc = 0x1D3Fu; break;
        case 0x1D3Fu:
            vm->cpu.ip = 0x1D3Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1D41u; break;
        case 0x1D41u:
            vm->cpu.ip = 0x1D41u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x1D43u; break;
        case 0x1D43u:
            vm->cpu.ip = 0x1D43u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DA1u : 0x1D45u; break;
        case 0x1D45u:
            vm->cpu.ip = 0x1D45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1D48u; break;
        case 0x1D48u:
            vm->cpu.ip = 0x1D48u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D4Au; break;
        case 0x1D4Au:
            vm->cpu.ip = 0x1D4Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D4Cu; break;
        case 0x1D4Cu:
            vm->cpu.ip = 0x1D4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x1D50u; break;
        case 0x1D50u:
            vm->cpu.ip = 0x1D50u;
            pr_vm_cbw(vm);
            pc = 0x1D51u; break;
        case 0x1D51u:
            vm->cpu.ip = 0x1D51u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D53u; break;
        case 0x1D53u:
            vm->cpu.ip = 0x1D53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x1D56u; break;
        case 0x1D56u:
            vm->cpu.ip = 0x1D56u;
            pr_vm_cbw(vm);
            pc = 0x1D57u; break;
        case 0x1D57u:
            vm->cpu.ip = 0x1D57u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1D59u; break;
        case 0x1D59u:
            vm->cpu.ip = 0x1D59u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D5Bu; break;
        case 0x1D5Bu:
            vm->cpu.ip = 0x1D5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1D5Eu; break;
        case 0x1D5Eu:
            vm->cpu.ip = 0x1D5Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D60u; break;
        case 0x1D60u:
            vm->cpu.ip = 0x1D60u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D62u; break;
        case 0x1D62u:
            vm->cpu.ip = 0x1D62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x290Du))));
            pc = 0x1D66u; break;
        case 0x1D66u:
            vm->cpu.ip = 0x1D66u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D68u; break;
        case 0x1D68u:
            vm->cpu.ip = 0x1D68u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1D6Au; break;
        case 0x1D6Au:
            vm->cpu.ip = 0x1D6Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x1D6Eu; break;
        case 0x1D6Eu:
            vm->cpu.ip = 0x1D6Eu;
            pr_vm_cbw(vm);
            pc = 0x1D6Fu; break;
        case 0x1D6Fu:
            vm->cpu.ip = 0x1D6Fu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1D71u; break;
        case 0x1D71u:
            vm->cpu.ip = 0x1D71u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D74u; break;
        case 0x1D74u:
            vm->cpu.ip = 0x1D74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u))));
            pc = 0x1D78u; break;
        case 0x1D78u:
            vm->cpu.ip = 0x1D78u;
            pr_vm_cbw(vm);
            pc = 0x1D79u; break;
        case 0x1D79u:
            vm->cpu.ip = 0x1D79u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1D7Bu; break;
        case 0x1D7Bu:
            vm->cpu.ip = 0x1D7Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x1D7Du; break;
        case 0x1D7Du:
            vm->cpu.ip = 0x1D7Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DA1u : 0x1D7Fu; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1D82u; break;
        case 0x1D82u:
            vm->cpu.ip = 0x1D82u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D84u; break;
        case 0x1D84u:
            vm->cpu.ip = 0x1D84u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D87u; break;
        case 0x1D87u:
            vm->cpu.ip = 0x1D87u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1D89u; break;
        case 0x1D89u:
            vm->cpu.ip = 0x1D89u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0007u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Eu); }
            pc = 0x1D8Eu; break;
        case 0x1D8Eu:
            vm->cpu.ip = 0x1D8Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x1DA1u : 0x1D90u; break;
        case 0x1D90u:
            vm->cpu.ip = 0x1D90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1D93u; break;
        case 0x1D93u:
            vm->cpu.ip = 0x1D93u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D95u; break;
        case 0x1D95u:
            vm->cpu.ip = 0x1D95u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D98u; break;
        case 0x1D98u:
            vm->cpu.ip = 0x1D98u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1D9Au; break;
        case 0x1D9Au:
            vm->cpu.ip = 0x1D9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u))));
            pc = 0x1D9Eu; break;
        case 0x1D9Eu:
            vm->cpu.ip = 0x1D9Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DA1u; break;
        case 0x1DA1u:
            vm->cpu.ip = 0x1DA1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x1DA5u; break;
        case 0x1DA5u:
            vm->cpu.ip = 0x1DA5u;
            pc = pr_cc_e(&vm->cpu) ? 0x1DAAu : 0x1DA7u; break;
        case 0x1DA7u:
            vm->cpu.ip = 0x1DA7u;
            pc = 0x1CF4u; break;
        case 0x1DAAu:
            vm->cpu.ip = 0x1DAAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1DADu; break;
        case 0x1DADu:
            vm->cpu.ip = 0x1DADu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x1DB1u; break;
        case 0x1DB1u:
            vm->cpu.ip = 0x1DB1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x1DB5u; break;
        case 0x1DB5u:
            vm->cpu.ip = 0x1DB5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1DB8u; break;
        case 0x1DB8u:
            vm->cpu.ip = 0x1DB8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1DBBu; break;
        case 0x1DBBu:
            vm->cpu.ip = 0x1DBBu;
            pc = 0x1CD0u; break;
        case 0x1DBEu:
            vm->cpu.ip = 0x1DBEu;
            pc = 0x1E50u; break;
        case 0x1DC1u:
            vm->cpu.ip = 0x1DC1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Fu); }
            pc = 0x1DC5u; break;
        case 0x1DC5u:
            vm->cpu.ip = 0x1DC5u;
            pc = pr_cc_e(&vm->cpu) ? 0x1DCAu : 0x1DC7u; break;
        case 0x1DC7u:
            vm->cpu.ip = 0x1DC7u;
            pc = 0x1E50u; break;
        case 0x1DCAu:
            vm->cpu.ip = 0x1DCAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6715u))));
            pc = 0x1DCDu; break;
        case 0x1DCDu:
            vm->cpu.ip = 0x1DCDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DD0u; break;
        case 0x1DD0u:
            vm->cpu.ip = 0x1DD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1DD2u; break;
        case 0x1DD2u:
            vm->cpu.ip = 0x1DD2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x1DD5u; break;
        case 0x1DD5u:
            vm->cpu.ip = 0x1DD5u;
            pc = pr_cc_a(&vm->cpu) ? 0x1E50u : 0x1DD7u; break;
        case 0x1DD7u:
            vm->cpu.ip = 0x1DD7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DDAu; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            pc = 0x1DDFu; break;
        case 0x1DDCu:
            vm->cpu.ip = 0x1DDCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1DDFu; break;
        case 0x1DDFu:
            vm->cpu.ip = 0x1DDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1DE2u; break;
        case 0x1DE2u:
            vm->cpu.ip = 0x1DE2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DE4u; break;
        case 0x1DE4u:
            vm->cpu.ip = 0x1DE4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1DE6u; break;
        case 0x1DE6u:
            vm->cpu.ip = 0x1DE6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x1DEAu; break;
        case 0x1DEAu:
            vm->cpu.ip = 0x1DEAu;
            pr_vm_cbw(vm);
            pc = 0x1DEBu; break;
        case 0x1DEBu:
            vm->cpu.ip = 0x1DEBu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1DEDu; break;
        case 0x1DEDu:
            vm->cpu.ip = 0x1DEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x1DF0u; break;
        case 0x1DF0u:
            vm->cpu.ip = 0x1DF0u;
            pr_vm_cbw(vm);
            pc = 0x1DF1u; break;
        case 0x1DF1u:
            vm->cpu.ip = 0x1DF1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1DF3u; break;
        case 0x1DF3u:
            vm->cpu.ip = 0x1DF3u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1DF5u; break;
        case 0x1DF5u:
            vm->cpu.ip = 0x1DF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1DF8u; break;
        case 0x1DF8u:
            vm->cpu.ip = 0x1DF8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DFAu; break;
        case 0x1DFAu:
            vm->cpu.ip = 0x1DFAu;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1DFDu; break;
        case 0x1DFDu:
            vm->cpu.ip = 0x1DFDu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1DFFu; break;
        case 0x1DFFu:
            vm->cpu.ip = 0x1DFFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E01u; break;
        case 0x1E01u:
            vm->cpu.ip = 0x1E01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DAu))));
            pc = 0x1E05u; break;
        case 0x1E05u:
            vm->cpu.ip = 0x1E05u;
            pr_vm_cbw(vm);
            pc = 0x1E06u; break;
        case 0x1E06u:
            vm->cpu.ip = 0x1E06u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x1E08u; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E48u : 0x1E0Au; break;
        case 0x1E0Au:
            vm->cpu.ip = 0x1E0Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1E0Du; break;
        case 0x1E0Du:
            vm->cpu.ip = 0x1E0Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E0Fu; break;
        case 0x1E0Fu:
            vm->cpu.ip = 0x1E0Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E11u; break;
        case 0x1E11u:
            vm->cpu.ip = 0x1E11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x1E15u; break;
        case 0x1E15u:
            vm->cpu.ip = 0x1E15u;
            pr_vm_cbw(vm);
            pc = 0x1E16u; break;
        case 0x1E16u:
            vm->cpu.ip = 0x1E16u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1E18u; break;
        case 0x1E18u:
            vm->cpu.ip = 0x1E18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x1E1Bu; break;
        case 0x1E1Bu:
            vm->cpu.ip = 0x1E1Bu;
            pr_vm_cbw(vm);
            pc = 0x1E1Cu; break;
        case 0x1E1Cu:
            vm->cpu.ip = 0x1E1Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1E1Eu; break;
        case 0x1E1Eu:
            vm->cpu.ip = 0x1E1Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1E20u; break;
        case 0x1E20u:
            vm->cpu.ip = 0x1E20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1E23u; break;
        case 0x1E23u:
            vm->cpu.ip = 0x1E23u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E25u; break;
        case 0x1E25u:
            vm->cpu.ip = 0x1E25u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1E28u; break;
        case 0x1E28u:
            vm->cpu.ip = 0x1E28u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1E2Au; break;
        case 0x1E2Au:
            vm->cpu.ip = 0x1E2Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E2Cu; break;
        case 0x1E2Cu:
            vm->cpu.ip = 0x1E2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DBu))));
            pc = 0x1E30u; break;
        case 0x1E30u:
            vm->cpu.ip = 0x1E30u;
            pr_vm_cbw(vm);
            pc = 0x1E31u; break;
        case 0x1E31u:
            vm->cpu.ip = 0x1E31u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x1E33u; break;
        case 0x1E33u:
            vm->cpu.ip = 0x1E33u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E48u : 0x1E35u; break;
        case 0x1E35u:
            vm->cpu.ip = 0x1E35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1E38u; break;
        case 0x1E38u:
            vm->cpu.ip = 0x1E38u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E3Au; break;
        case 0x1E3Au:
            vm->cpu.ip = 0x1E3Au;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x1E3Du; break;
        case 0x1E3Du:
            vm->cpu.ip = 0x1E3Du;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1E3Fu; break;
        case 0x1E3Fu:
            vm->cpu.ip = 0x1E3Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E41u; break;
        case 0x1E41u:
            vm->cpu.ip = 0x1E41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x66DCu))));
            pc = 0x1E45u; break;
        case 0x1E45u:
            vm->cpu.ip = 0x1E45u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1E48u; break;
        case 0x1E48u:
            vm->cpu.ip = 0x1E48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x1E4Bu; break;
        case 0x1E4Bu:
            vm->cpu.ip = 0x1E4Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu)));
            pc = 0x1E4Eu; break;
        case 0x1E4Eu:
            vm->cpu.ip = 0x1E4Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DDCu : 0x1E50u; break;
        case 0x1E50u:
            vm->cpu.ip = 0x1E50u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x1E53u; break;
        case 0x1E53u:
            vm->cpu.ip = 0x1E53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1E56u; break;
        case 0x1E56u:
            vm->cpu.ip = 0x1E56u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E58u; break;
        case 0x1E58u:
            vm->cpu.ip = 0x1E58u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1E5Bu; break;
        case 0x1E5Bu:
            vm->cpu.ip = 0x1E5Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1E5Du; break;
        case 0x1E5Du:
            vm->cpu.ip = 0x1E5Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1E61u; break;
        case 0x1E61u:
            vm->cpu.ip = 0x1E61u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1E64u; break;
        case 0x1E64u:
            vm->cpu.ip = 0x1E64u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E66u; break;
        case 0x1E66u:
            vm->cpu.ip = 0x1E66u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1E69u; break;
        case 0x1E69u:
            vm->cpu.ip = 0x1E69u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1E6Bu; break;
        case 0x1E6Bu:
            vm->cpu.ip = 0x1E6Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1E70u; break;
        case 0x1E70u:
            vm->cpu.ip = 0x1E70u;
            pc = pr_cc_e(&vm->cpu) ? 0x1EAEu : 0x1E72u; break;
        case 0x1E72u:
            vm->cpu.ip = 0x1E72u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1E75u; break;
        case 0x1E75u:
            vm->cpu.ip = 0x1E75u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E77u; break;
        case 0x1E77u:
            vm->cpu.ip = 0x1E77u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E79u; break;
        case 0x1E79u:
            vm->cpu.ip = 0x1E79u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x1E7Du; break;
        case 0x1E7Du:
            vm->cpu.ip = 0x1E7Du;
            pr_vm_cbw(vm);
            pc = 0x1E7Eu; break;
        case 0x1E7Eu:
            vm->cpu.ip = 0x1E7Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1E80u; break;
        case 0x1E80u:
            vm->cpu.ip = 0x1E80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x1E83u; break;
        case 0x1E83u:
            vm->cpu.ip = 0x1E83u;
            pr_vm_cbw(vm);
            pc = 0x1E84u; break;
        case 0x1E84u:
            vm->cpu.ip = 0x1E84u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1E86u; break;
        case 0x1E86u:
            vm->cpu.ip = 0x1E86u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1E88u; break;
        case 0x1E88u:
            vm->cpu.ip = 0x1E88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x1E8Bu; break;
        case 0x1E8Bu:
            vm->cpu.ip = 0x1E8Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1E8Du; break;
        case 0x1E8Du:
            vm->cpu.ip = 0x1E8Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1E8Fu; break;
        case 0x1E8Fu:
            vm->cpu.ip = 0x1E8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x1E93u; break;
        case 0x1E93u:
            vm->cpu.ip = 0x1E93u;
            pr_vm_cbw(vm);
            pc = 0x1E94u; break;
        case 0x1E94u:
            vm->cpu.ip = 0x1E94u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1E96u; break;
        case 0x1E96u:
            vm->cpu.ip = 0x1E96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x1E99u; break;
        case 0x1E99u:
            vm->cpu.ip = 0x1E99u;
            pr_vm_cbw(vm);
            pc = 0x1E9Au; break;
        case 0x1E9Au:
            vm->cpu.ip = 0x1E9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1E9Cu; break;
        case 0x1E9Cu:
            vm->cpu.ip = 0x1E9Cu;
            vm->cpu.dx = (uint16_t)(0x0032u);
            pc = 0x1E9Fu; break;
        case 0x1E9Fu:
            vm->cpu.ip = 0x1E9Fu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1EA1u; break;
        case 0x1EA1u:
            vm->cpu.ip = 0x1EA1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1EA5u; break;
        case 0x1EA5u:
            vm->cpu.ip = 0x1EA5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1EA7u; break;
        case 0x1EA7u:
            vm->cpu.ip = 0x1EA7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x1EA9u; break;
        case 0x1EA9u:
            vm->cpu.ip = 0x1EA9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint8_t)(0x1Eu));
            pc = 0x1EAEu; break;
        case 0x1EAEu:
            vm->cpu.ip = 0x1EAEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x1EB2u; break;
        case 0x1EB2u:
            vm->cpu.ip = 0x1EB2u;
            pc = pr_cc_e(&vm->cpu) ? 0x1EB7u : 0x1EB4u; break;
        case 0x1EB4u:
            vm->cpu.ip = 0x1EB4u;
            pc = 0x1C31u; break;
        case 0x1EB7u:
            vm->cpu.ip = 0x1EB7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1EBBu; break;
        case 0x1EBBu:
            vm->cpu.ip = 0x1EBBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1EBFu; break;
        case 0x1EBFu:
            vm->cpu.ip = 0x1EBFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1EC2u; break;
        case 0x1EC2u:
            vm->cpu.ip = 0x1EC2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1EC3u; break;
        case 0x1EC3u:
            vm->cpu.ip = 0x1EC3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EC4u; break;
        case 0x1EC4u:
            vm->cpu.ip = 0x1EC4u;
            vm->cpu.di = (uint16_t)(0x1AF9u);
            pc = 0x1EC7u; break;
        case 0x1EC7u:
            vm->cpu.ip = 0x1EC7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EC8u; break;
        case 0x1EC8u:
            vm->cpu.ip = 0x1EC8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EC9u; break;
        case 0x1EC9u:
            vm->cpu.ip = 0x1EC9u;
            st = pr_vm_call_far(vm, 0x1ECEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ECEu:
            vm->cpu.ip = 0x1ECEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1ED0u; break;
        case 0x1ED0u:
            vm->cpu.ip = 0x1ED0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1ED1u; break;
        case 0x1ED1u:
            vm->cpu.ip = 0x1ED1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1ED3u; break;
        case 0x1ED3u:
            vm->cpu.ip = 0x1ED3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1ED4u; break;
        case 0x1ED4u:
            vm->cpu.ip = 0x1ED4u;
            st = pr_vm_call_far(vm, 0x1ED9u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ED9u:
            vm->cpu.ip = 0x1ED9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x1EDCu; break;
        case 0x1EDCu:
            vm->cpu.ip = 0x1EDCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EDDu; break;
        case 0x1EDDu:
            vm->cpu.ip = 0x1EDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x1EE0u; break;
        case 0x1EE0u:
            vm->cpu.ip = 0x1EE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EE1u; break;
        case 0x1EE1u:
            vm->cpu.ip = 0x1EE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x1EE3u; break;
        case 0x1EE3u:
            vm->cpu.ip = 0x1EE3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EE4u; break;
        case 0x1EE4u:
            vm->cpu.ip = 0x1EE4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1EE6u; break;
        case 0x1EE6u:
            vm->cpu.ip = 0x1EE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EE7u; break;
        case 0x1EE7u:
            vm->cpu.ip = 0x1EE7u;
            st = pr_vm_call_far(vm, 0x1EECu, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EECu:
            vm->cpu.ip = 0x1EECu;
            st = pr_vm_call_far(vm, 0x1EF1u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EF1u:
            vm->cpu.ip = 0x1EF1u;
            st = pr_vm_call_far(vm, 0x1EF6u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EF6u:
            vm->cpu.ip = 0x1EF6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x01u));
            pc = 0x1EFAu; break;
        case 0x1EFAu:
            vm->cpu.ip = 0x1EFAu;
            pc = 0x1EFFu; break;
        case 0x1EFCu:
            vm->cpu.ip = 0x1EFCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1EFFu; break;
        case 0x1EFFu:
            vm->cpu.ip = 0x1EFFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1F02u; break;
        case 0x1F02u:
            vm->cpu.ip = 0x1F02u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F04u; break;
        case 0x1F04u:
            vm->cpu.ip = 0x1F04u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1F06u; break;
        case 0x1F06u:
            vm->cpu.ip = 0x1F06u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1F0Au; break;
        case 0x1F0Au:
            vm->cpu.ip = 0x1F0Au;
            pc = pr_cc_be(&vm->cpu) ? 0x1F2Bu : 0x1F0Cu; break;
        case 0x1F0Cu:
            vm->cpu.ip = 0x1F0Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x1F0Fu; break;
        case 0x1F0Fu:
            vm->cpu.ip = 0x1F0Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F11u; break;
        case 0x1F11u:
            vm->cpu.ip = 0x1F11u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1F13u; break;
        case 0x1F13u:
            vm->cpu.ip = 0x1F13u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF3u))));
            pc = 0x1F16u; break;
        case 0x1F16u:
            vm->cpu.ip = 0x1F16u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F18u; break;
        case 0x1F18u:
            vm->cpu.ip = 0x1F18u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1F1Au; break;
        case 0x1F1Au:
            vm->cpu.ip = 0x1F1Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1F1Cu; break;
        case 0x1F1Cu:
            vm->cpu.ip = 0x1F1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1F1Eu; break;
        case 0x1F1Eu:
            vm->cpu.ip = 0x1F1Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x1F22u; break;
        case 0x1F22u:
            vm->cpu.ip = 0x1F22u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x1F26u; break;
        case 0x1F26u:
            vm->cpu.ip = 0x1F26u;
            st = pr_vm_call_far(vm, 0x1F2Bu, 0x00B0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F2Bu:
            vm->cpu.ip = 0x1F2Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x1F2Fu; break;
        case 0x1F2Fu:
            vm->cpu.ip = 0x1F2Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1EFCu : 0x1F31u; break;
        case 0x1F31u:
            vm->cpu.ip = 0x1F31u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1F33u; break;
        case 0x1F33u:
            vm->cpu.ip = 0x1F33u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1F34u; break;
        case 0x1F34u:
            vm->cpu.ip = 0x1F34u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1b11(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1b11(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
