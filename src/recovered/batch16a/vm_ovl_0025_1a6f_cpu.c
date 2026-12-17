#include "poolrad/batch16a_vm.h"

/* OVL_0025_1A6F: canonical_seg=0x0025 entry=0x1A6F reachable_end=0x1CC3 (596 code B, 596 bound B) */
pr_vm_status pr_vm_body_ovl_0025_1a6f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A6Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A6Fu:
            vm->cpu.ip = 0x1A6Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A70u; break;
        case 0x1A70u:
            vm->cpu.ip = 0x1A70u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A72u; break;
        case 0x1A72u:
            vm->cpu.ip = 0x1A72u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Eu));
            pc = 0x1A75u; break;
        case 0x1A75u:
            vm->cpu.ip = 0x1A75u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84D4u), (uint8_t)(0x01u));
            pc = 0x1A7Au; break;
        case 0x1A7Au:
            vm->cpu.ip = 0x1A7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1A7Du; break;
        case 0x1A7Du:
            vm->cpu.ip = 0x1A7Du;
            pr_vm_cbw(vm);
            pc = 0x1A7Eu; break;
        case 0x1A7Eu:
            vm->cpu.ip = 0x1A7Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1A82u; break;
        case 0x1A82u:
            vm->cpu.ip = 0x1A82u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05CCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1A87u; break;
        case 0x1A87u:
            vm->cpu.ip = 0x1A87u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1A8Au; break;
        case 0x1A8Au:
            vm->cpu.ip = 0x1A8Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1A8Eu; break;
        case 0x1A8Eu:
            vm->cpu.ip = 0x1A8Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A91u; break;
        case 0x1A91u:
            vm->cpu.ip = 0x1A91u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x1A94u; break;
        case 0x1A94u:
            vm->cpu.ip = 0x1A94u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1A97u; break;
        case 0x1A97u:
            vm->cpu.ip = 0x1A97u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1A9Bu; break;
        case 0x1A9Bu:
            vm->cpu.ip = 0x1A9Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1A9Eu; break;
        case 0x1A9Eu:
            vm->cpu.ip = 0x1A9Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1AA1u; break;
        case 0x1AA1u:
            vm->cpu.ip = 0x1AA1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1AA4u; break;
        case 0x1AA4u:
            vm->cpu.ip = 0x1AA4u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1AA7u; break;
        case 0x1AA7u:
            vm->cpu.ip = 0x1AA7u;
            pc = pr_cc_e(&vm->cpu) ? 0x1AD8u : 0x1AA9u; break;
        case 0x1AA9u:
            vm->cpu.ip = 0x1AA9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1AACu; break;
        case 0x1AACu:
            vm->cpu.ip = 0x1AACu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1AADu; break;
        case 0x1AADu:
            vm->cpu.ip = 0x1AADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AAEu; break;
        case 0x1AAEu:
            vm->cpu.ip = 0x1AAEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1AB1u; break;
        case 0x1AB1u:
            vm->cpu.ip = 0x1AB1u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1AB2u; break;
        case 0x1AB2u:
            vm->cpu.ip = 0x1AB2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AB3u; break;
        case 0x1AB3u:
            vm->cpu.ip = 0x1AB3u;
            st = pr_vm_call_far(vm, 0x1AB8u, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AB8u:
            vm->cpu.ip = 0x1AB8u;
            pc = pr_cc_e(&vm->cpu) ? 0x1AC3u : 0x1ABAu; break;
        case 0x1ABAu:
            vm->cpu.ip = 0x1ABAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1ABDu; break;
        case 0x1ABDu:
            vm->cpu.ip = 0x1ABDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x00u));
            pc = 0x1AC3u; break;
        case 0x1AC3u:
            vm->cpu.ip = 0x1AC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1AC6u; break;
        case 0x1AC6u:
            vm->cpu.ip = 0x1AC6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1ACBu; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1AD0u; break;
        case 0x1AD0u:
            vm->cpu.ip = 0x1AD0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1AD3u; break;
        case 0x1AD3u:
            vm->cpu.ip = 0x1AD3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1AD6u; break;
        case 0x1AD6u:
            vm->cpu.ip = 0x1AD6u;
            pc = 0x1AA1u; break;
        case 0x1AD8u:
            vm->cpu.ip = 0x1AD8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1ADCu; break;
        case 0x1ADCu:
            vm->cpu.ip = 0x1ADCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1AE1u : 0x1ADEu; break;
        case 0x1ADEu:
            vm->cpu.ip = 0x1ADEu;
            pc = 0x1CBDu; break;
        case 0x1AE1u:
            vm->cpu.ip = 0x1AE1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE3u));
            pc = 0x1AE4u; break;
        case 0x1AE4u:
            vm->cpu.ip = 0x1AE4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AE6u; break;
        case 0x1AE6u:
            vm->cpu.ip = 0x1AE6u;
            vm->cpu.di = (uint16_t)(0x1A65u);
            pc = 0x1AE9u; break;
        case 0x1AE9u:
            vm->cpu.ip = 0x1AE9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AEAu; break;
        case 0x1AEAu:
            vm->cpu.ip = 0x1AEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AEBu; break;
        case 0x1AEBu:
            vm->cpu.ip = 0x1AEBu;
            st = pr_vm_call_far(vm, 0x1AF0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AF0u:
            vm->cpu.ip = 0x1AF0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x1AF2u; break;
        case 0x1AF2u:
            vm->cpu.ip = 0x1AF2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AF3u; break;
        case 0x1AF3u:
            vm->cpu.ip = 0x1AF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F83u))));
            pc = 0x1AF6u; break;
        case 0x1AF6u:
            vm->cpu.ip = 0x1AF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AF7u; break;
        case 0x1AF7u:
            vm->cpu.ip = 0x1AF7u;
            st = pr_vm_call_far(vm, 0x1AFCu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AFCu:
            vm->cpu.ip = 0x1AFCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1AFFu; break;
        case 0x1AFFu:
            vm->cpu.ip = 0x1AFFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1B03u; break;
        case 0x1B03u:
            vm->cpu.ip = 0x1B03u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1B06u; break;
        case 0x1B06u:
            vm->cpu.ip = 0x1B06u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B09u; break;
        case 0x1B09u:
            vm->cpu.ip = 0x1B09u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B0Cu; break;
        case 0x1B0Cu:
            vm->cpu.ip = 0x1B0Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1B11u; break;
        case 0x1B11u:
            vm->cpu.ip = 0x1B11u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u))));
            pc = 0x1B16u; break;
        case 0x1B16u:
            vm->cpu.ip = 0x1B16u;
            pc = pr_cc_e(&vm->cpu) ? 0x1B2Du : 0x1B18u; break;
        case 0x1B18u:
            vm->cpu.ip = 0x1B18u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1B1Bu; break;
        case 0x1B1Bu:
            vm->cpu.ip = 0x1B1Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1B20u; break;
        case 0x1B20u:
            vm->cpu.ip = 0x1B20u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1B25u; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1B28u; break;
        case 0x1B28u:
            vm->cpu.ip = 0x1B28u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B2Bu; break;
        case 0x1B2Bu:
            vm->cpu.ip = 0x1B2Bu;
            pc = 0x1B09u; break;
        case 0x1B2Du:
            vm->cpu.ip = 0x1B2Du;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x1B30u; break;
        case 0x1B30u:
            vm->cpu.ip = 0x1B30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B31u; break;
        case 0x1B31u:
            vm->cpu.ip = 0x1B31u;
            st = pr_vm_call_far(vm, 0x1B36u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B36u:
            vm->cpu.ip = 0x1B36u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B39u; break;
        case 0x1B39u:
            vm->cpu.ip = 0x1B39u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B3Cu; break;
        case 0x1B3Cu:
            vm->cpu.ip = 0x1B3Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1B3Fu; break;
        case 0x1B3Fu:
            vm->cpu.ip = 0x1B3Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1B40u; break;
        case 0x1B40u:
            vm->cpu.ip = 0x1B40u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B41u; break;
        case 0x1B41u:
            vm->cpu.ip = 0x1B41u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B44u; break;
        case 0x1B44u:
            vm->cpu.ip = 0x1B44u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B46u; break;
        case 0x1B46u:
            vm->cpu.ip = 0x1B46u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x1B49u; break;
        case 0x1B49u:
            vm->cpu.ip = 0x1B49u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B4Au; break;
        case 0x1B4Au:
            vm->cpu.ip = 0x1B4Au;
            st = pr_vm_call_far(vm, 0x1B4Fu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B52u; break;
        case 0x1B52u:
            vm->cpu.ip = 0x1B52u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x1B58u; break;
        case 0x1B58u:
            vm->cpu.ip = 0x1B58u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1B5Du; break;
        case 0x1B5Du:
            vm->cpu.ip = 0x1B5Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B62u; break;
        case 0x1B62u:
            vm->cpu.ip = 0x1B62u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B67u; break;
        case 0x1B67u:
            vm->cpu.ip = 0x1B67u;
            vm->cpu.di = (uint16_t)(0x1A6Au);
            pc = 0x1B6Au; break;
        case 0x1B6Au:
            vm->cpu.ip = 0x1B6Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B6Bu; break;
        case 0x1B6Bu:
            vm->cpu.ip = 0x1B6Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B6Cu; break;
        case 0x1B6Cu:
            vm->cpu.ip = 0x1B6Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B6Fu; break;
        case 0x1B6Fu:
            vm->cpu.ip = 0x1B6Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1B70u; break;
        case 0x1B70u:
            vm->cpu.ip = 0x1B70u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B71u; break;
        case 0x1B71u:
            vm->cpu.ip = 0x1B71u;
            vm->cpu.ax = (uint16_t)(0x000Fu);
            pc = 0x1B74u; break;
        case 0x1B74u:
            vm->cpu.ip = 0x1B74u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B75u; break;
        case 0x1B75u:
            vm->cpu.ip = 0x1B75u;
            st = pr_vm_call_far(vm, 0x1B7Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B7Au:
            vm->cpu.ip = 0x1B7Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B7Du; break;
        case 0x1B7Du:
            vm->cpu.ip = 0x1B7Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Fu), (uint8_t)(0x01u));
            pc = 0x1B83u; break;
        case 0x1B83u:
            vm->cpu.ip = 0x1B83u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B86u; break;
        case 0x1B86u:
            vm->cpu.ip = 0x1B86u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu), (uint8_t)(0x01u));
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B8Fu; break;
        case 0x1B8Fu:
            vm->cpu.ip = 0x1B8Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0084u), (uint8_t)(0xB2u));
            pc = 0x1B95u; break;
        case 0x1B95u:
            vm->cpu.ip = 0x1B95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F83u))));
            pc = 0x1B98u; break;
        case 0x1B98u:
            vm->cpu.ip = 0x1B98u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1B9Bu; break;
        case 0x1B9Bu:
            vm->cpu.ip = 0x1B9Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BA0u; break;
        case 0x1BA0u:
            vm->cpu.ip = 0x1BA0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1BA3u; break;
        case 0x1BA3u:
            vm->cpu.ip = 0x1BA3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1BA5u; break;
        case 0x1BA5u:
            vm->cpu.ip = 0x1BA5u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x1BA9u; break;
        case 0x1BA9u:
            vm->cpu.ip = 0x1BA9u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BAEu; break;
        case 0x1BAEu:
            vm->cpu.ip = 0x1BAEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1BB1u; break;
        case 0x1BB1u:
            vm->cpu.ip = 0x1BB1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1BB3u; break;
        case 0x1BB3u:
            vm->cpu.ip = 0x1BB3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BB8u; break;
        case 0x1BB8u:
            vm->cpu.ip = 0x1BB8u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1BBDu; break;
        case 0x1BBDu:
            vm->cpu.ip = 0x1BBDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1BC0u; break;
        case 0x1BC0u:
            vm->cpu.ip = 0x1BC0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1BC3u; break;
        case 0x1BC3u:
            vm->cpu.ip = 0x1BC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1BC6u; break;
        case 0x1BC6u:
            vm->cpu.ip = 0x1BC6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BCBu; break;
        case 0x1BCBu:
            vm->cpu.ip = 0x1BCBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u), (uint16_t)(vm->cpu.dx));
            pc = 0x1BD0u; break;
        case 0x1BD0u:
            vm->cpu.ip = 0x1BD0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1BD3u; break;
        case 0x1BD3u:
            vm->cpu.ip = 0x1BD3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1BD8u; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1BDDu; break;
        case 0x1BDDu:
            vm->cpu.ip = 0x1BDDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1BE0u; break;
        case 0x1BE0u:
            vm->cpu.ip = 0x1BE0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1BE3u; break;
        case 0x1BE3u:
            vm->cpu.ip = 0x1BE3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1BE6u; break;
        case 0x1BE6u:
            vm->cpu.ip = 0x1BE6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1BEBu; break;
        case 0x1BEBu:
            vm->cpu.ip = 0x1BEBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x1BF0u; break;
        case 0x1BF0u:
            vm->cpu.ip = 0x1BF0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BF3u; break;
        case 0x1BF3u:
            vm->cpu.ip = 0x1BF3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x1BF6u; break;
        case 0x1BF6u:
            vm->cpu.ip = 0x1BF6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1BF9u; break;
        case 0x1BF9u:
            vm->cpu.ip = 0x1BF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x1BFCu; break;
        case 0x1BFCu:
            vm->cpu.ip = 0x1BFCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C01u : 0x1BFEu; break;
        case 0x1BFEu:
            vm->cpu.ip = 0x1BFEu;
            pc = 0x1CBDu; break;
        case 0x1C01u:
            vm->cpu.ip = 0x1C01u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C04u; break;
        case 0x1C04u:
            vm->cpu.ip = 0x1C04u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1C09u; break;
        case 0x1C09u:
            vm->cpu.ip = 0x1C09u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu))));
            pc = 0x1C0Eu; break;
        case 0x1C0Eu:
            vm->cpu.ip = 0x1C0Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C52u : 0x1C10u; break;
        case 0x1C10u:
            vm->cpu.ip = 0x1C10u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C14u; break;
        case 0x1C14u:
            vm->cpu.ip = 0x1C14u;
            st = pr_vm_call_far(vm, 0x1C19u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C19u:
            vm->cpu.ip = 0x1C19u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C1Cu; break;
        case 0x1C1Cu:
            vm->cpu.ip = 0x1C1Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1C21u; break;
        case 0x1C21u:
            vm->cpu.ip = 0x1C21u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1C26u; break;
        case 0x1C26u:
            vm->cpu.ip = 0x1C26u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1C29u; break;
        case 0x1C29u:
            vm->cpu.ip = 0x1C29u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1C2Au; break;
        case 0x1C2Au:
            vm->cpu.ip = 0x1C2Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C2Bu; break;
        case 0x1C2Bu:
            vm->cpu.ip = 0x1C2Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C2Eu; break;
        case 0x1C2Eu:
            vm->cpu.ip = 0x1C2Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1C33u; break;
        case 0x1C33u:
            vm->cpu.ip = 0x1C33u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1C34u; break;
        case 0x1C34u:
            vm->cpu.ip = 0x1C34u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C35u; break;
        case 0x1C35u:
            vm->cpu.ip = 0x1C35u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1C38u; break;
        case 0x1C38u:
            vm->cpu.ip = 0x1C38u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            st = pr_vm_call_far(vm, 0x1C3Eu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C3Eu:
            vm->cpu.ip = 0x1C3Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C41u; break;
        case 0x1C41u:
            vm->cpu.ip = 0x1C41u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1C46u; break;
        case 0x1C46u:
            vm->cpu.ip = 0x1C46u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1C48u; break;
        case 0x1C48u:
            vm->cpu.ip = 0x1C48u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1C4Cu; break;
        case 0x1C4Cu:
            vm->cpu.ip = 0x1C4Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C50u; break;
        case 0x1C50u:
            vm->cpu.ip = 0x1C50u;
            pc = 0x1CA9u; break;
        case 0x1C52u:
            vm->cpu.ip = 0x1C52u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C55u; break;
        case 0x1C55u:
            vm->cpu.ip = 0x1C55u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1C5Au; break;
        case 0x1C5Au:
            vm->cpu.ip = 0x1C5Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x1C5Fu; break;
        case 0x1C5Fu:
            vm->cpu.ip = 0x1C5Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C62u; break;
        case 0x1C62u:
            vm->cpu.ip = 0x1C62u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1C65u; break;
        case 0x1C65u:
            vm->cpu.ip = 0x1C65u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1C68u; break;
        case 0x1C68u:
            vm->cpu.ip = 0x1C68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C69u; break;
        case 0x1C69u:
            vm->cpu.ip = 0x1C69u;
            st = pr_vm_call_far(vm, 0x1C6Eu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C6Eu:
            vm->cpu.ip = 0x1C6Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C71u; break;
        case 0x1C71u:
            vm->cpu.ip = 0x1C71u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1C76u; break;
        case 0x1C76u:
            vm->cpu.ip = 0x1C76u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1C7Bu; break;
        case 0x1C7Bu:
            vm->cpu.ip = 0x1C7Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1C7Eu; break;
        case 0x1C7Eu:
            vm->cpu.ip = 0x1C7Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1C7Fu; break;
        case 0x1C7Fu:
            vm->cpu.ip = 0x1C7Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C80u; break;
        case 0x1C80u:
            vm->cpu.ip = 0x1C80u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C83u; break;
        case 0x1C83u:
            vm->cpu.ip = 0x1C83u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1C88u; break;
        case 0x1C88u:
            vm->cpu.ip = 0x1C88u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1C89u; break;
        case 0x1C89u:
            vm->cpu.ip = 0x1C89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C8Au; break;
        case 0x1C8Au:
            vm->cpu.ip = 0x1C8Au;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1C8Du; break;
        case 0x1C8Du:
            vm->cpu.ip = 0x1C8Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C8Eu; break;
        case 0x1C8Eu:
            vm->cpu.ip = 0x1C8Eu;
            st = pr_vm_call_far(vm, 0x1C93u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C93u:
            vm->cpu.ip = 0x1C93u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x1C96u; break;
        case 0x1C96u:
            vm->cpu.ip = 0x1C96u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1C99u; break;
        case 0x1C99u:
            vm->cpu.ip = 0x1C99u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C9Cu; break;
        case 0x1C9Cu:
            vm->cpu.ip = 0x1C9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1CA1u; break;
        case 0x1CA1u:
            vm->cpu.ip = 0x1CA1u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1CA5u; break;
        case 0x1CA5u:
            vm->cpu.ip = 0x1CA5u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1CA9u; break;
        case 0x1CA9u:
            vm->cpu.ip = 0x1CA9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1CACu; break;
        case 0x1CACu:
            vm->cpu.ip = 0x1CACu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x1CB0u; break;
        case 0x1CB0u:
            vm->cpu.ip = 0x1CB0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x1CB4u; break;
        case 0x1CB4u:
            vm->cpu.ip = 0x1CB4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1CB7u; break;
        case 0x1CB7u:
            vm->cpu.ip = 0x1CB7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x1CBAu; break;
        case 0x1CBAu:
            vm->cpu.ip = 0x1CBAu;
            pc = 0x1BF6u; break;
        case 0x1CBDu:
            vm->cpu.ip = 0x1CBDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1CBFu; break;
        case 0x1CBFu:
            vm->cpu.ip = 0x1CBFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1CC0u; break;
        case 0x1CC0u:
            vm->cpu.ip = 0x1CC0u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_1a6f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_1a6f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
