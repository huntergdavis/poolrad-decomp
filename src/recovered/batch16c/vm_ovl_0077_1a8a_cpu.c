#include "poolrad/batch16c_vm.h"

/* OVL_0077_1A8A: canonical_seg=0x0077 entry=0x1A8A reachable_end=0x1C8B (513 code B, 612 bound B) */
pr_vm_status pr_vm_body_ovl_0077_1a8a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A8Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A8Au:
            vm->cpu.ip = 0x1A8Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A8Bu; break;
        case 0x1A8Bu:
            vm->cpu.ip = 0x1A8Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A8Du; break;
        case 0x1A8Du:
            vm->cpu.ip = 0x1A8Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x1A90u; break;
        case 0x1A90u:
            vm->cpu.ip = 0x1A90u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(0xFFFFu));
            pc = 0x1A95u; break;
        case 0x1A95u:
            vm->cpu.ip = 0x1A95u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBFu), (uint8_t)(0x00u));
            pc = 0x1A9Au; break;
        case 0x1A9Au:
            vm->cpu.ip = 0x1A9Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x1A9Eu; break;
        case 0x1A9Eu:
            vm->cpu.ip = 0x1A9Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1AA1u; break;
        case 0x1AA1u:
            vm->cpu.ip = 0x1AA1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1AA4u; break;
        case 0x1AA4u:
            vm->cpu.ip = 0x1AA4u;
            st = pr_vm_call_far(vm, 0x1AA9u, 0x0096u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AA9u:
            vm->cpu.ip = 0x1AA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1AABu; break;
        case 0x1AABu:
            vm->cpu.ip = 0x1AABu;
            pc = pr_cc_e(&vm->cpu) ? 0x1AD3u : 0x1AADu; break;
        case 0x1AADu:
            vm->cpu.ip = 0x1AADu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1AB0u; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1AB3u; break;
        case 0x1AB3u:
            vm->cpu.ip = 0x1AB3u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B80u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AB6u; break;
        case 0x1AB6u:
            vm->cpu.ip = 0x1AB6u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B82u), (uint16_t)(vm->cpu.dx));
            pc = 0x1ABAu; break;
        case 0x1ABAu:
            vm->cpu.ip = 0x1ABAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1ABCu; break;
        case 0x1ABCu:
            vm->cpu.ip = 0x1ABCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1ABDu; break;
        case 0x1ABDu:
            vm->cpu.ip = 0x1ABDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1ABFu; break;
        case 0x1ABFu:
            vm->cpu.ip = 0x1ABFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AC0u; break;
        case 0x1AC0u:
            vm->cpu.ip = 0x1AC0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x1AC3u; break;
        case 0x1AC3u:
            vm->cpu.ip = 0x1AC3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AC4u; break;
        case 0x1AC4u:
            vm->cpu.ip = 0x1AC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AC5u; break;
        case 0x1AC5u:
            vm->cpu.ip = 0x1AC5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x1AC8u; break;
        case 0x1AC8u:
            vm->cpu.ip = 0x1AC8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AC9u; break;
        case 0x1AC9u:
            vm->cpu.ip = 0x1AC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1ACAu; break;
        case 0x1ACAu:
            vm->cpu.ip = 0x1ACAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1ACBu; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            st = pr_vm_call_near(vm, 0x1ACEu, 0x299Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ACEu:
            vm->cpu.ip = 0x1ACEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1AD1u; break;
        case 0x1AD1u:
            vm->cpu.ip = 0x1AD1u;
            pc = 0x1AF6u; break;
        case 0x1AD3u:
            vm->cpu.ip = 0x1AD3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1AD6u; break;
        case 0x1AD6u:
            vm->cpu.ip = 0x1AD6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1ADBu; break;
        case 0x1ADBu:
            vm->cpu.ip = 0x1ADBu;
            pc = pr_cc_be(&vm->cpu) ? 0x1AF6u : 0x1ADDu; break;
        case 0x1ADDu:
            vm->cpu.ip = 0x1ADDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1AE0u; break;
        case 0x1AE0u:
            vm->cpu.ip = 0x1AE0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1AF6u : 0x1AE7u; break;
        case 0x1AE7u:
            vm->cpu.ip = 0x1AE7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBFu), (uint8_t)(0x01u));
            pc = 0x1AECu; break;
        case 0x1AECu:
            vm->cpu.ip = 0x1AECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1AEFu; break;
        case 0x1AEFu:
            vm->cpu.ip = 0x1AEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du))));
            pc = 0x1AF3u; break;
        case 0x1AF3u:
            vm->cpu.ip = 0x1AF3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1AF6u; break;
        case 0x1AF6u:
            vm->cpu.ip = 0x1AF6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1AFAu; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B06u : 0x1AFCu; break;
        case 0x1AFCu:
            vm->cpu.ip = 0x1AFCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1AFFu; break;
        case 0x1AFFu:
            vm->cpu.ip = 0x1AFFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x1B03u; break;
        case 0x1B03u:
            vm->cpu.ip = 0x1B03u;
            pc = 0x1C13u; break;
        case 0x1B06u:
            vm->cpu.ip = 0x1B06u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1B0Bu; break;
        case 0x1B0Bu:
            vm->cpu.ip = 0x1B0Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B1Eu : 0x1B0Du; break;
        case 0x1B0Du:
            vm->cpu.ip = 0x1B0Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1B11u; break;
        case 0x1B11u:
            vm->cpu.ip = 0x1B11u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1B17u; break;
        case 0x1B17u:
            vm->cpu.ip = 0x1B17u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B1Eu : 0x1B19u; break;
        case 0x1B19u:
            vm->cpu.ip = 0x1B19u;
            st = pr_vm_call_far(vm, 0x1B1Eu, 0x00BAu, 0x2B88u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B1Eu:
            vm->cpu.ip = 0x1B1Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DBFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1B23u; break;
        case 0x1B23u:
            vm->cpu.ip = 0x1B23u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B28u : 0x1B25u; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            pc = 0x1BC2u; break;
        case 0x1B28u:
            vm->cpu.ip = 0x1B28u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x38u); }
            pc = 0x1B2Cu; break;
        case 0x1B2Cu:
            vm->cpu.ip = 0x1B2Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x1B32u : 0x1B2Eu; break;
        case 0x1B2Eu:
            vm->cpu.ip = 0x1B2Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x17u))); }
            pc = 0x1B32u; break;
        case 0x1B32u:
            vm->cpu.ip = 0x1B32u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1B36u; break;
        case 0x1B36u:
            vm->cpu.ip = 0x1B36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1B3Au; break;
        case 0x1B3Au:
            vm->cpu.ip = 0x1B3Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x1B3Du; break;
        case 0x1B3Du:
            vm->cpu.ip = 0x1B3Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B3Eu; break;
        case 0x1B3Eu:
            vm->cpu.ip = 0x1B3Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B3Fu; break;
        case 0x1B3Fu:
            vm->cpu.ip = 0x1B3Fu;
            vm->cpu.di = (uint16_t)(0x1A77u);
            pc = 0x1B42u; break;
        case 0x1B42u:
            vm->cpu.ip = 0x1B42u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B43u; break;
        case 0x1B43u:
            vm->cpu.ip = 0x1B43u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B44u; break;
        case 0x1B44u:
            vm->cpu.ip = 0x1B44u;
            st = pr_vm_call_far(vm, 0x1B49u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B49u:
            vm->cpu.ip = 0x1B49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1B4Bu; break;
        case 0x1B4Bu:
            vm->cpu.ip = 0x1B4Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B4Cu; break;
        case 0x1B4Cu:
            vm->cpu.ip = 0x1B4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B4Eu; break;
        case 0x1B4Eu:
            vm->cpu.ip = 0x1B4Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B4Fu; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            st = pr_vm_call_far(vm, 0x1B54u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B54u:
            vm->cpu.ip = 0x1B54u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1B59u; break;
        case 0x1B59u:
            vm->cpu.ip = 0x1B59u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B99u : 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B5Du; break;
        case 0x1B5Du:
            vm->cpu.ip = 0x1B5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B5Eu; break;
        case 0x1B5Eu:
            vm->cpu.ip = 0x1B5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x1B60u; break;
        case 0x1B60u:
            vm->cpu.ip = 0x1B60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B61u; break;
        case 0x1B61u:
            vm->cpu.ip = 0x1B61u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1B63u; break;
        case 0x1B63u:
            vm->cpu.ip = 0x1B63u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B64u; break;
        case 0x1B64u:
            vm->cpu.ip = 0x1B64u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x1B67u; break;
        case 0x1B67u:
            vm->cpu.ip = 0x1B67u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            vm->cpu.di = (uint16_t)(0x1A84u);
            pc = 0x1B6Cu; break;
        case 0x1B6Cu:
            vm->cpu.ip = 0x1B6Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B6Du; break;
        case 0x1B6Du:
            vm->cpu.ip = 0x1B6Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B6Eu; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            st = pr_vm_call_far(vm, 0x1B73u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B73u:
            vm->cpu.ip = 0x1B73u;
            st = pr_vm_call_far(vm, 0x1B78u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1B7Cu; break;
        case 0x1B7Cu:
            vm->cpu.ip = 0x1B7Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1B80u; break;
        case 0x1B80u:
            vm->cpu.ip = 0x1B80u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1B83u; break;
        case 0x1B83u:
            vm->cpu.ip = 0x1B83u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1B86u; break;
        case 0x1B86u:
            vm->cpu.ip = 0x1B86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1B88u; break;
        case 0x1B88u:
            vm->cpu.ip = 0x1B88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B89u; break;
        case 0x1B89u:
            vm->cpu.ip = 0x1B89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x1B8Bu; break;
        case 0x1B8Bu:
            vm->cpu.ip = 0x1B8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B8Eu; break;
        case 0x1B8Eu:
            vm->cpu.ip = 0x1B8Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B8Fu; break;
        case 0x1B8Fu:
            vm->cpu.ip = 0x1B8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B91u; break;
        case 0x1B91u:
            vm->cpu.ip = 0x1B91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B92u; break;
        case 0x1B92u:
            vm->cpu.ip = 0x1B92u;
            st = pr_vm_call_far(vm, 0x1B97u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B97u:
            vm->cpu.ip = 0x1B97u;
            pc = 0x1BB8u; break;
        case 0x1B99u:
            vm->cpu.ip = 0x1B99u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1B9Du; break;
        case 0x1B9Du:
            vm->cpu.ip = 0x1B9Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1BA1u; break;
        case 0x1BA1u:
            vm->cpu.ip = 0x1BA1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1BA4u; break;
        case 0x1BA4u:
            vm->cpu.ip = 0x1BA4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1BA7u; break;
        case 0x1BA7u:
            vm->cpu.ip = 0x1BA7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1BA9u; break;
        case 0x1BA9u:
            vm->cpu.ip = 0x1BA9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BAAu; break;
        case 0x1BAAu:
            vm->cpu.ip = 0x1BAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1BACu; break;
        case 0x1BACu:
            vm->cpu.ip = 0x1BACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BADu; break;
        case 0x1BADu:
            vm->cpu.ip = 0x1BADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1BAFu; break;
        case 0x1BAFu:
            vm->cpu.ip = 0x1BAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BB0u; break;
        case 0x1BB0u:
            vm->cpu.ip = 0x1BB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1BB2u; break;
        case 0x1BB2u:
            vm->cpu.ip = 0x1BB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BB3u; break;
        case 0x1BB3u:
            vm->cpu.ip = 0x1BB3u;
            st = pr_vm_call_far(vm, 0x1BB8u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BB8u:
            vm->cpu.ip = 0x1BB8u;
            st = pr_vm_call_far(vm, 0x1BBDu, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BBDu:
            vm->cpu.ip = 0x1BBDu;
            st = pr_vm_call_far(vm, 0x1BC2u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BC2u:
            vm->cpu.ip = 0x1BC2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBFu), (uint8_t)(0x01u));
            pc = 0x1BC7u; break;
        case 0x1BC7u:
            vm->cpu.ip = 0x1BC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1BCAu; break;
        case 0x1BCAu:
            vm->cpu.ip = 0x1BCAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BCBu; break;
        case 0x1BCBu:
            vm->cpu.ip = 0x1BCBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1BCFu; break;
        case 0x1BCFu:
            vm->cpu.ip = 0x1BCFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Fu))));
            pc = 0x1BD4u; break;
        case 0x1BD4u:
            vm->cpu.ip = 0x1BD4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BD5u; break;
        case 0x1BD5u:
            vm->cpu.ip = 0x1BD5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1BD7u; break;
        case 0x1BD7u:
            vm->cpu.ip = 0x1BD7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BD8u; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1BDBu; break;
        case 0x1BDBu:
            vm->cpu.ip = 0x1BDBu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1BDCu; break;
        case 0x1BDCu:
            vm->cpu.ip = 0x1BDCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BDDu; break;
        case 0x1BDDu:
            vm->cpu.ip = 0x1BDDu;
            st = pr_vm_call_far(vm, 0x1BE2u, 0x0096u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BE2u:
            vm->cpu.ip = 0x1BE2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DBFu), (uint8_t)(0x00u));
            pc = 0x1BE7u; break;
        case 0x1BE7u:
            vm->cpu.ip = 0x1BE7u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1BECu; break;
        case 0x1BECu:
            vm->cpu.ip = 0x1BECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C13u : 0x1BEEu; break;
        case 0x1BEEu:
            vm->cpu.ip = 0x1BEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1BF1u; break;
        case 0x1BF1u:
            vm->cpu.ip = 0x1BF1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1BF3u; break;
        case 0x1BF3u:
            vm->cpu.ip = 0x1BF3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1BF5u; break;
        case 0x1BF5u:
            vm->cpu.ip = 0x1BF5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1BF7u; break;
        case 0x1BF7u:
            vm->cpu.ip = 0x1BF7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1BF9u; break;
        case 0x1BF9u:
            vm->cpu.ip = 0x1BF9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x3205u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1BFEu; break;
        case 0x1BFEu:
            vm->cpu.ip = 0x1BFEu;
            pc = pr_cc_e(&vm->cpu) ? 0x1C13u : 0x1C00u; break;
        case 0x1C00u:
            vm->cpu.ip = 0x1C00u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1C04u; break;
        case 0x1C04u:
            vm->cpu.ip = 0x1C04u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1C08u; break;
        case 0x1C08u:
            vm->cpu.ip = 0x1C08u;
            st = pr_vm_call_far(vm, 0x1C0Du, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C0Du:
            vm->cpu.ip = 0x1C0Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1C10u; break;
        case 0x1C10u:
            vm->cpu.ip = 0x1C10u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1C16u; break;
        case 0x1C16u:
            vm->cpu.ip = 0x1C16u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1C1Au; break;
        case 0x1C1Au:
            vm->cpu.ip = 0x1C1Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1C85u : 0x1C1Cu; break;
        case 0x1C1Cu:
            vm->cpu.ip = 0x1C1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1C1Fu; break;
        case 0x1C1Fu:
            vm->cpu.ip = 0x1C1Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C22u; break;
        case 0x1C22u:
            vm->cpu.ip = 0x1C22u;
            st = pr_vm_call_far(vm, 0x1C27u, 0x0096u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C27u:
            vm->cpu.ip = 0x1C27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1C29u; break;
        case 0x1C29u:
            vm->cpu.ip = 0x1C29u;
            pc = pr_cc_e(&vm->cpu) ? 0x1C44u : 0x1C2Bu; break;
        case 0x1C2Bu:
            vm->cpu.ip = 0x1C2Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1C2Fu; break;
        case 0x1C2Fu:
            vm->cpu.ip = 0x1C2Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1C33u; break;
        case 0x1C33u:
            vm->cpu.ip = 0x1C33u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1C36u; break;
        case 0x1C36u:
            vm->cpu.ip = 0x1C36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1C3Cu; break;
        case 0x1C3Cu:
            vm->cpu.ip = 0x1C3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C3Du; break;
        case 0x1C3Du:
            vm->cpu.ip = 0x1C3Du;
            st = pr_vm_call_far(vm, 0x1C42u, 0x0096u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C42u:
            vm->cpu.ip = 0x1C42u;
            pc = 0x1C85u; break;
        case 0x1C44u:
            vm->cpu.ip = 0x1C44u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C47u; break;
        case 0x1C47u:
            vm->cpu.ip = 0x1C47u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1C4Cu; break;
        case 0x1C4Cu:
            vm->cpu.ip = 0x1C4Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x1C85u : 0x1C4Eu; break;
        case 0x1C4Eu:
            vm->cpu.ip = 0x1C4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C51u; break;
        case 0x1C51u:
            vm->cpu.ip = 0x1C51u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1C56u; break;
        case 0x1C56u:
            vm->cpu.ip = 0x1C56u;
            pc = pr_cc_be(&vm->cpu) ? 0x1C61u : 0x1C58u; break;
        case 0x1C58u:
            vm->cpu.ip = 0x1C58u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C5Bu; break;
        case 0x1C5Bu:
            vm->cpu.ip = 0x1C5Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1C5Fu; break;
        case 0x1C5Fu:
            vm->cpu.ip = 0x1C5Fu;
            pc = 0x1C85u; break;
        case 0x1C61u:
            vm->cpu.ip = 0x1C61u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C64u; break;
        case 0x1C64u:
            vm->cpu.ip = 0x1C64u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Cu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1C68u; break;
        case 0x1C68u:
            vm->cpu.ip = 0x1C68u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C6Bu; break;
        case 0x1C6Bu:
            vm->cpu.ip = 0x1C6Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1C70u; break;
        case 0x1C70u:
            vm->cpu.ip = 0x1C70u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C85u : 0x1C72u; break;
        case 0x1C72u:
            vm->cpu.ip = 0x1C72u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1C76u; break;
        case 0x1C76u:
            vm->cpu.ip = 0x1C76u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1C7Au; break;
        case 0x1C7Au:
            vm->cpu.ip = 0x1C7Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1C7Du; break;
        case 0x1C7Du:
            vm->cpu.ip = 0x1C7Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1C80u; break;
        case 0x1C80u:
            vm->cpu.ip = 0x1C80u;
            st = pr_vm_call_far(vm, 0x1C85u, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C85u:
            vm->cpu.ip = 0x1C85u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1C87u; break;
        case 0x1C87u:
            vm->cpu.ip = 0x1C87u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1C88u; break;
        case 0x1C88u:
            vm->cpu.ip = 0x1C88u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_1a8a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_1a8a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
