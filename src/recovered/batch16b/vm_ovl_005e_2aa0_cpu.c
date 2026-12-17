#include "poolrad/batch16b_vm.h"

/* OVL_005E_2AA0: canonical_seg=0x005E entry=0x2AA0 reachable_end=0x2C3D (413 code B, 413 bound B) */
pr_vm_status pr_vm_body_ovl_005e_2aa0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2AA0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2AA0u:
            vm->cpu.ip = 0x2AA0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2AA1u; break;
        case 0x2AA1u:
            vm->cpu.ip = 0x2AA1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2AA3u; break;
        case 0x2AA3u:
            vm->cpu.ip = 0x2AA3u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0232u));
            pc = 0x2AA7u; break;
        case 0x2AA7u:
            vm->cpu.ip = 0x2AA7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(0x00u));
            pc = 0x2AABu; break;
        case 0x2AABu:
            vm->cpu.ip = 0x2AABu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2AAEu; break;
        case 0x2AAEu:
            vm->cpu.ip = 0x2AAEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2AB1u; break;
        case 0x2AB1u:
            vm->cpu.ip = 0x2AB1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2AB4u; break;
        case 0x2AB4u:
            vm->cpu.ip = 0x2AB4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2AB7u; break;
        case 0x2AB7u:
            vm->cpu.ip = 0x2AB7u;
            st = pr_vm_call_far(vm, 0x2ABCu, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ABCu:
            vm->cpu.ip = 0x2ABCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2ABFu; break;
        case 0x2ABFu:
            vm->cpu.ip = 0x2ABFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2AC2u; break;
        case 0x2AC2u:
            vm->cpu.ip = 0x2AC2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2AC5u; break;
        case 0x2AC5u:
            vm->cpu.ip = 0x2AC5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2AC8u; break;
        case 0x2AC8u:
            vm->cpu.ip = 0x2AC8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2ACBu; break;
        case 0x2ACBu:
            vm->cpu.ip = 0x2ACBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2ACCu; break;
        case 0x2ACCu:
            vm->cpu.ip = 0x2ACCu;
            st = pr_vm_call_near(vm, 0x2ACFu, 0x263Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ACFu:
            vm->cpu.ip = 0x2ACFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2AD2u; break;
        case 0x2AD2u:
            vm->cpu.ip = 0x2AD2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2AD6u; break;
        case 0x2AD6u:
            vm->cpu.ip = 0x2AD6u;
            pc = pr_cc_e(&vm->cpu) ? 0x2B14u : 0x2AD8u; break;
        case 0x2AD8u:
            vm->cpu.ip = 0x2AD8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2ADAu; break;
        case 0x2ADAu:
            vm->cpu.ip = 0x2ADAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2ADBu; break;
        case 0x2ADBu:
            vm->cpu.ip = 0x2ADBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x2ADDu; break;
        case 0x2ADDu:
            vm->cpu.ip = 0x2ADDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2ADEu; break;
        case 0x2ADEu:
            vm->cpu.ip = 0x2ADEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2AE0u; break;
        case 0x2AE0u:
            vm->cpu.ip = 0x2AE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AE1u; break;
        case 0x2AE1u:
            vm->cpu.ip = 0x2AE1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDCFu));
            pc = 0x2AE5u; break;
        case 0x2AE5u:
            vm->cpu.ip = 0x2AE5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2AE6u; break;
        case 0x2AE6u:
            vm->cpu.ip = 0x2AE6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2AE7u; break;
        case 0x2AE7u:
            vm->cpu.ip = 0x2AE7u;
            vm->cpu.di = (uint16_t)(0x2A69u);
            pc = 0x2AEAu; break;
        case 0x2AEAu:
            vm->cpu.ip = 0x2AEAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2AEBu; break;
        case 0x2AEBu:
            vm->cpu.ip = 0x2AEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2AECu; break;
        case 0x2AECu:
            vm->cpu.ip = 0x2AECu;
            st = pr_vm_call_far(vm, 0x2AF1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AF1u:
            vm->cpu.ip = 0x2AF1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECFu));
            pc = 0x2AF5u; break;
        case 0x2AF5u:
            vm->cpu.ip = 0x2AF5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2AF6u; break;
        case 0x2AF6u:
            vm->cpu.ip = 0x2AF6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2AF7u; break;
        case 0x2AF7u:
            vm->cpu.ip = 0x2AF7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x2AFAu; break;
        case 0x2AFAu:
            vm->cpu.ip = 0x2AFAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AFBu; break;
        case 0x2AFBu:
            vm->cpu.ip = 0x2AFBu;
            st = pr_vm_call_far(vm, 0x2B00u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B00u:
            vm->cpu.ip = 0x2B00u;
            st = pr_vm_call_far(vm, 0x2B05u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B05u:
            vm->cpu.ip = 0x2B05u;
            vm->cpu.di = (uint16_t)(0x2A72u);
            pc = 0x2B08u; break;
        case 0x2B08u:
            vm->cpu.ip = 0x2B08u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2B09u; break;
        case 0x2B09u:
            vm->cpu.ip = 0x2B09u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B0Au; break;
        case 0x2B0Au:
            vm->cpu.ip = 0x2B0Au;
            st = pr_vm_call_far(vm, 0x2B0Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B0Fu:
            vm->cpu.ip = 0x2B0Fu;
            st = pr_vm_call_far(vm, 0x2B14u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B14u:
            vm->cpu.ip = 0x2B14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD0u))));
            pc = 0x2B17u; break;
        case 0x2B17u:
            vm->cpu.ip = 0x2B17u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2B1Au; break;
        case 0x2B1Au:
            vm->cpu.ip = 0x2B1Au;
            pc = pr_cc_be(&vm->cpu) ? 0x2B1Fu : 0x2B1Cu; break;
        case 0x2B1Cu:
            vm->cpu.ip = 0x2B1Cu;
            pc = 0x2BB6u; break;
        case 0x2B1Fu:
            vm->cpu.ip = 0x2B1Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2B23u; break;
        case 0x2B23u:
            vm->cpu.ip = 0x2B23u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B3Au : 0x2B25u; break;
        case 0x2B25u:
            vm->cpu.ip = 0x2B25u;
            vm->cpu.di = (uint16_t)(0x2A75u);
            pc = 0x2B28u; break;
        case 0x2B28u:
            vm->cpu.ip = 0x2B28u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2B29u; break;
        case 0x2B29u:
            vm->cpu.ip = 0x2B29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B2Au; break;
        case 0x2B2Au:
            vm->cpu.ip = 0x2B2Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2B2Du; break;
        case 0x2B2Du:
            vm->cpu.ip = 0x2B2Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B2Eu; break;
        case 0x2B2Eu:
            vm->cpu.ip = 0x2B2Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B2Fu; break;
        case 0x2B2Fu:
            vm->cpu.ip = 0x2B2Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2B32u; break;
        case 0x2B32u:
            vm->cpu.ip = 0x2B32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B33u; break;
        case 0x2B33u:
            vm->cpu.ip = 0x2B33u;
            st = pr_vm_call_far(vm, 0x2B38u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B38u:
            vm->cpu.ip = 0x2B38u;
            pc = 0x2BB6u; break;
        case 0x2B3Au:
            vm->cpu.ip = 0x2B3Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2B3Du; break;
        case 0x2B3Du:
            vm->cpu.ip = 0x2B3Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2B40u; break;
        case 0x2B40u:
            vm->cpu.ip = 0x2B40u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2B43u; break;
        case 0x2B43u:
            vm->cpu.ip = 0x2B43u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B4Au : 0x2B45u; break;
        case 0x2B45u:
            vm->cpu.ip = 0x2B45u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2B48u; break;
        case 0x2B48u:
            vm->cpu.ip = 0x2B48u;
            pc = pr_cc_e(&vm->cpu) ? 0x2BB6u : 0x2B4Au; break;
        case 0x2B4Au:
            vm->cpu.ip = 0x2B4Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2B4Du; break;
        case 0x2B4Du:
            vm->cpu.ip = 0x2B4Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2B50u; break;
        case 0x2B50u:
            vm->cpu.ip = 0x2B50u;
            st = pr_vm_call_far(vm, 0x2B55u, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B55u:
            vm->cpu.ip = 0x2B55u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2B57u; break;
        case 0x2B57u:
            vm->cpu.ip = 0x2B57u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2B6Eu : 0x2B59u; break;
        case 0x2B59u:
            vm->cpu.ip = 0x2B59u;
            vm->cpu.di = (uint16_t)(0x2A75u);
            pc = 0x2B5Cu; break;
        case 0x2B5Cu:
            vm->cpu.ip = 0x2B5Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2B5Du; break;
        case 0x2B5Du:
            vm->cpu.ip = 0x2B5Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B5Eu; break;
        case 0x2B5Eu:
            vm->cpu.ip = 0x2B5Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2B61u; break;
        case 0x2B61u:
            vm->cpu.ip = 0x2B61u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B62u; break;
        case 0x2B62u:
            vm->cpu.ip = 0x2B62u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B63u; break;
        case 0x2B63u:
            vm->cpu.ip = 0x2B63u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2B66u; break;
        case 0x2B66u:
            vm->cpu.ip = 0x2B66u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B67u; break;
        case 0x2B67u:
            vm->cpu.ip = 0x2B67u;
            st = pr_vm_call_far(vm, 0x2B6Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B6Cu:
            vm->cpu.ip = 0x2B6Cu;
            pc = 0x2BB6u; break;
        case 0x2B6Eu:
            vm->cpu.ip = 0x2B6Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2B71u; break;
        case 0x2B71u:
            vm->cpu.ip = 0x2B71u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2B74u; break;
        case 0x2B74u:
            vm->cpu.ip = 0x2B74u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD1u));
            pc = 0x2B77u; break;
        case 0x2B77u:
            vm->cpu.ip = 0x2B77u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B78u; break;
        case 0x2B78u:
            vm->cpu.ip = 0x2B78u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B79u; break;
        case 0x2B79u:
            vm->cpu.ip = 0x2B79u;
            st = pr_vm_call_far(vm, 0x2B7Eu, 0x00BAu, 0x2E8Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B7Eu:
            vm->cpu.ip = 0x2B7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2B80u; break;
        case 0x2B80u:
            vm->cpu.ip = 0x2B80u;
            pc = pr_cc_e(&vm->cpu) ? 0x2BB6u : 0x2B82u; break;
        case 0x2B82u:
            vm->cpu.ip = 0x2B82u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2B85u; break;
        case 0x2B85u:
            vm->cpu.ip = 0x2B85u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2B88u; break;
        case 0x2B88u:
            vm->cpu.ip = 0x2B88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2B8Au; break;
        case 0x2B8Au:
            vm->cpu.ip = 0x2B8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B8Bu; break;
        case 0x2B8Bu:
            vm->cpu.ip = 0x2B8Bu;
            st = pr_vm_call_far(vm, 0x2B90u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B90u:
            vm->cpu.ip = 0x2B90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2B92u; break;
        case 0x2B92u:
            vm->cpu.ip = 0x2B92u;
            pc = pr_cc_e(&vm->cpu) ? 0x2BA3u : 0x2B94u; break;
        case 0x2B94u:
            vm->cpu.ip = 0x2B94u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2B97u; break;
        case 0x2B97u:
            vm->cpu.ip = 0x2B97u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2B9Au; break;
        case 0x2B9Au:
            vm->cpu.ip = 0x2B9Au;
            st = pr_vm_call_far(vm, 0x2B9Fu, 0x00BAu, 0x2E46u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B9Fu:
            vm->cpu.ip = 0x2B9Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2BA1u; break;
        case 0x2BA1u:
            vm->cpu.ip = 0x2BA1u;
            pc = pr_cc_e(&vm->cpu) ? 0x2BB6u : 0x2BA3u; break;
        case 0x2BA3u:
            vm->cpu.ip = 0x2BA3u;
            vm->cpu.di = (uint16_t)(0x2A75u);
            pc = 0x2BA6u; break;
        case 0x2BA6u:
            vm->cpu.ip = 0x2BA6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2BA7u; break;
        case 0x2BA7u:
            vm->cpu.ip = 0x2BA7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BA8u; break;
        case 0x2BA8u:
            vm->cpu.ip = 0x2BA8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2BABu; break;
        case 0x2BABu:
            vm->cpu.ip = 0x2BABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2BACu; break;
        case 0x2BACu:
            vm->cpu.ip = 0x2BACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BADu; break;
        case 0x2BADu:
            vm->cpu.ip = 0x2BADu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2BB0u; break;
        case 0x2BB0u:
            vm->cpu.ip = 0x2BB0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BB1u; break;
        case 0x2BB1u:
            vm->cpu.ip = 0x2BB1u;
            st = pr_vm_call_far(vm, 0x2BB6u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BB6u:
            vm->cpu.ip = 0x2BB6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECFu));
            pc = 0x2BBAu; break;
        case 0x2BBAu:
            vm->cpu.ip = 0x2BBAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2BBBu; break;
        case 0x2BBBu:
            vm->cpu.ip = 0x2BBBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BBCu; break;
        case 0x2BBCu:
            vm->cpu.ip = 0x2BBCu;
            vm->cpu.di = (uint16_t)(0x2A7Du);
            pc = 0x2BBFu; break;
        case 0x2BBFu:
            vm->cpu.ip = 0x2BBFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2BC0u; break;
        case 0x2BC0u:
            vm->cpu.ip = 0x2BC0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BC1u; break;
        case 0x2BC1u:
            vm->cpu.ip = 0x2BC1u;
            st = pr_vm_call_far(vm, 0x2BC6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BC6u:
            vm->cpu.ip = 0x2BC6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2BC9u; break;
        case 0x2BC9u:
            vm->cpu.ip = 0x2BC9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2BCAu; break;
        case 0x2BCAu:
            vm->cpu.ip = 0x2BCAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BCBu; break;
        case 0x2BCBu:
            vm->cpu.ip = 0x2BCBu;
            st = pr_vm_call_far(vm, 0x2BD0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BD0u:
            vm->cpu.ip = 0x2BD0u;
            vm->cpu.di = (uint16_t)(0x2A8Fu);
            pc = 0x2BD3u; break;
        case 0x2BD3u:
            vm->cpu.ip = 0x2BD3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2BD4u; break;
        case 0x2BD4u:
            vm->cpu.ip = 0x2BD4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BD5u; break;
        case 0x2BD5u:
            vm->cpu.ip = 0x2BD5u;
            st = pr_vm_call_far(vm, 0x2BDAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BDAu:
            vm->cpu.ip = 0x2BDAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2BDDu; break;
        case 0x2BDDu:
            vm->cpu.ip = 0x2BDDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2BDEu; break;
        case 0x2BDEu:
            vm->cpu.ip = 0x2BDEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BDFu; break;
        case 0x2BDFu:
            vm->cpu.ip = 0x2BDFu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2BE2u; break;
        case 0x2BE2u:
            vm->cpu.ip = 0x2BE2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BE3u; break;
        case 0x2BE3u:
            vm->cpu.ip = 0x2BE3u;
            st = pr_vm_call_far(vm, 0x2BE8u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BE8u:
            vm->cpu.ip = 0x2BE8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2BEBu; break;
        case 0x2BEBu:
            vm->cpu.ip = 0x2BEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2BEEu; break;
        case 0x2BEEu:
            vm->cpu.ip = 0x2BEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x2BF0u; break;
        case 0x2BF0u:
            vm->cpu.ip = 0x2BF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BF1u; break;
        case 0x2BF1u:
            vm->cpu.ip = 0x2BF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2BF3u; break;
        case 0x2BF3u:
            vm->cpu.ip = 0x2BF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BF4u; break;
        case 0x2BF4u:
            vm->cpu.ip = 0x2BF4u;
            st = pr_vm_call_far(vm, 0x2BF9u, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BF9u:
            vm->cpu.ip = 0x2BF9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2BFCu; break;
        case 0x2BFCu:
            vm->cpu.ip = 0x2BFCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2BFFu; break;
        case 0x2BFFu:
            vm->cpu.ip = 0x2BFFu;
            st = pr_vm_call_far(vm, 0x2C04u, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C04u:
            vm->cpu.ip = 0x2C04u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCAu));
            pc = 0x2C07u; break;
        case 0x2C07u:
            vm->cpu.ip = 0x2C07u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2C08u; break;
        case 0x2C08u:
            vm->cpu.ip = 0x2C08u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C09u; break;
        case 0x2C09u:
            vm->cpu.ip = 0x2C09u;
            vm->cpu.di = (uint16_t)(0x2A9Bu);
            pc = 0x2C0Cu; break;
        case 0x2C0Cu:
            vm->cpu.ip = 0x2C0Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2C0Du; break;
        case 0x2C0Du:
            vm->cpu.ip = 0x2C0Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C0Eu; break;
        case 0x2C0Eu:
            vm->cpu.ip = 0x2C0Eu;
            st = pr_vm_call_far(vm, 0x2C13u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C13u:
            vm->cpu.ip = 0x2C13u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2C16u; break;
        case 0x2C16u:
            vm->cpu.ip = 0x2C16u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2C17u; break;
        case 0x2C17u:
            vm->cpu.ip = 0x2C17u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C18u; break;
        case 0x2C18u:
            vm->cpu.ip = 0x2C18u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x2C1Au; break;
        case 0x2C1Au:
            vm->cpu.ip = 0x2C1Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C1Bu; break;
        case 0x2C1Bu:
            vm->cpu.ip = 0x2C1Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2C1Du; break;
        case 0x2C1Du:
            vm->cpu.ip = 0x2C1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C1Eu; break;
        case 0x2C1Eu:
            vm->cpu.ip = 0x2C1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x2C20u; break;
        case 0x2C20u:
            vm->cpu.ip = 0x2C20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C21u; break;
        case 0x2C21u:
            vm->cpu.ip = 0x2C21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2C23u; break;
        case 0x2C23u:
            vm->cpu.ip = 0x2C23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C24u; break;
        case 0x2C24u:
            vm->cpu.ip = 0x2C24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2C26u; break;
        case 0x2C26u:
            vm->cpu.ip = 0x2C26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C27u; break;
        case 0x2C27u:
            vm->cpu.ip = 0x2C27u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x2C2Au; break;
        case 0x2C2Au:
            vm->cpu.ip = 0x2C2Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2C2Bu; break;
        case 0x2C2Bu:
            vm->cpu.ip = 0x2C2Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C2Cu; break;
        case 0x2C2Cu:
            vm->cpu.ip = 0x2C2Cu;
            st = pr_vm_call_far(vm, 0x2C31u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C31u:
            vm->cpu.ip = 0x2C31u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2C34u; break;
        case 0x2C34u:
            vm->cpu.ip = 0x2C34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2C37u; break;
        case 0x2C37u:
            vm->cpu.ip = 0x2C37u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2C39u; break;
        case 0x2C39u:
            vm->cpu.ip = 0x2C39u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2C3Au; break;
        case 0x2C3Au:
            vm->cpu.ip = 0x2C3Au;
            pr_vm_retf(vm, 0x000Eu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_2aa0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_2aa0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
