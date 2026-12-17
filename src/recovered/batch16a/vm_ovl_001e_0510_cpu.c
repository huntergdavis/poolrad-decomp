#include "poolrad/batch16a_vm.h"

/* OVL_001E_0510: canonical_seg=0x001E entry=0x0510 reachable_end=0x072E (542 code B, 577 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0510(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0510u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0513u; break;
        case 0x0513u:
            vm->cpu.ip = 0x0513u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x011Au));
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x051Eu; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF5u), (uint16_t)(vm->cpu.dx));
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x00u));
            pc = 0x052Bu; break;
        case 0x052Bu:
            vm->cpu.ip = 0x052Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint8_t)(0x00u));
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x59u));
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x054Du : 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0545u; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0552u : 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x01u));
            pc = 0x0552u; break;
        case 0x0552u:
            vm->cpu.ip = 0x0552u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0571u : 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE6u));
            pc = 0x055Du; break;
        case 0x055Du:
            vm->cpu.ip = 0x055Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x055Eu; break;
        case 0x055Eu:
            vm->cpu.ip = 0x055Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x055Fu; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            vm->cpu.di = (uint16_t)(0x04F8u);
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0563u; break;
        case 0x0563u:
            vm->cpu.ip = 0x0563u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0564u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            st = pr_vm_call_far(vm, 0x0569u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            st = pr_vm_call_near(vm, 0x056Du, 0x0013u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pc = pr_cc_e(&vm->cpu) ? 0x057Bu : 0x0578u; break;
        case 0x0578u:
            vm->cpu.ip = 0x0578u;
            pc = 0x072Au; break;
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE8u));
            pc = 0x057Fu; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0580u; break;
        case 0x0580u:
            vm->cpu.ip = 0x0580u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            vm->cpu.di = (uint16_t)(0x0505u);
            pc = 0x0584u; break;
        case 0x0584u:
            vm->cpu.ip = 0x0584u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            st = pr_vm_call_far(vm, 0x058Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            vm->cpu.ax = (uint16_t)(0x157Cu);
            pc = 0x058Eu; break;
        case 0x058Eu:
            vm->cpu.ip = 0x058Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0590u; break;
        case 0x0590u:
            vm->cpu.ip = 0x0590u;
            st = pr_vm_call_near(vm, 0x0593u, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x059Cu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x05A1u : 0x059Eu; break;
        case 0x059Eu:
            vm->cpu.ip = 0x059Eu;
            pc = 0x072Au; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05A6u; break;
        case 0x05A6u:
            vm->cpu.ip = 0x05A6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05ABu : 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pc = 0x072Au; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x01u));
            pc = 0x05B0u; break;
        case 0x05B0u:
            vm->cpu.ip = 0x05B0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF5u)));
            pc = 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x05B8u; break;
        case 0x05B8u:
            vm->cpu.ip = 0x05B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x20u));
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x05BFu; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            st = pr_vm_call_far(vm, 0x05C6u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF5u)));
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x05CEu; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x37u));
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x05D3u; break;
        case 0x05D3u:
            vm->cpu.ip = 0x05D3u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x05D5u; break;
        case 0x05D5u:
            vm->cpu.ip = 0x05D5u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x05D6u; break;
        case 0x05D6u:
            vm->cpu.ip = 0x05D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05D7u; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            st = pr_vm_call_far(vm, 0x05DCu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x00u));
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x05E5u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(0x01u));
            pc = 0x05EBu; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x05EFu; break;
        case 0x05EFu:
            vm->cpu.ip = 0x05EFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x00u));
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x05F9u; break;
        case 0x05F9u:
            vm->cpu.ip = 0x05F9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x05FFu; break;
        case 0x05FFu:
            vm->cpu.ip = 0x05FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pc = pr_cc_be(&vm->cpu) ? 0x0612u : 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0612u; break;
        case 0x0612u:
            vm->cpu.ip = 0x0612u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x061Eu; break;
        case 0x061Eu:
            vm->cpu.ip = 0x061Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B1u)));
            pc = 0x0623u; break;
        case 0x0623u:
            vm->cpu.ip = 0x0623u;
            pc = pr_cc_be(&vm->cpu) ? 0x0644u : 0x0625u; break;
        case 0x0625u:
            vm->cpu.ip = 0x0625u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0629u; break;
        case 0x0629u:
            vm->cpu.ip = 0x0629u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B1u))));
            pc = 0x062Eu; break;
        case 0x062Eu:
            vm->cpu.ip = 0x062Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0630u; break;
        case 0x0630u:
            vm->cpu.ip = 0x0630u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x063Cu; break;
        case 0x063Cu:
            vm->cpu.ip = 0x063Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            pc = 0x0649u; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u), (uint8_t)(0x00u));
            pc = 0x0649u; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u), (uint8_t)(0x00u));
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Eu); }
            pc = 0x0657u; break;
        case 0x0657u:
            vm->cpu.ip = 0x0657u;
            pc = pr_cc_ae(&vm->cpu) ? 0x065Cu : 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            pc = 0x072Au; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF7u), (uint8_t)(0x00u));
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pc = 0x0667u; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF7u))));
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_vm_cbw(vm);
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0678u; break;
        case 0x0678u:
            vm->cpu.ip = 0x0678u;
            pc = pr_cc_le(&vm->cpu) ? 0x06E1u : 0x067Au; break;
        case 0x067Au:
            vm->cpu.ip = 0x067Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06A9u : 0x0681u; break;
        case 0x0681u:
            vm->cpu.ip = 0x0681u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF7u))));
            pc = 0x0685u; break;
        case 0x0685u:
            vm->cpu.ip = 0x0685u;
            pr_vm_cbw(vm);
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x068Au; break;
        case 0x068Au:
            vm->cpu.ip = 0x068Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            pr_vm_cbw(vm);
            pc = 0x0692u; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0014u))));
            pc = 0x069Cu; break;
        case 0x069Cu:
            vm->cpu.ip = 0x069Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x000Eu));
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF8u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x06A7u; break;
        case 0x06A7u:
            vm->cpu.ip = 0x06A7u;
            pc = 0x06E1u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x06ADu; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            pc = pr_cc_be(&vm->cpu) ? 0x06CDu : 0x06B4u; break;
        case 0x06B4u:
            vm->cpu.ip = 0x06B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF7u))));
            pc = 0x06B8u; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            pr_vm_cbw(vm);
            pc = 0x06B9u; break;
        case 0x06B9u:
            vm->cpu.ip = 0x06B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x06C4u; break;
        case 0x06C4u:
            vm->cpu.ip = 0x06C4u;
            pr_vm_cbw(vm);
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x06C7u; break;
        case 0x06C7u:
            vm->cpu.ip = 0x06C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF8u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x06CBu; break;
        case 0x06CBu:
            vm->cpu.ip = 0x06CBu;
            pc = 0x06E1u; break;
        case 0x06CDu:
            vm->cpu.ip = 0x06CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF7u))));
            pc = 0x06D1u; break;
        case 0x06D1u:
            vm->cpu.ip = 0x06D1u;
            pr_vm_cbw(vm);
            pc = 0x06D2u; break;
        case 0x06D2u:
            vm->cpu.ip = 0x06D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF8u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x06E1u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pc = pr_cc_e(&vm->cpu) ? 0x06EBu : 0x06E8u; break;
        case 0x06E8u:
            vm->cpu.ip = 0x06E8u;
            pc = 0x0663u; break;
        case 0x06EBu:
            vm->cpu.ip = 0x06EBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06F0u; break;
        case 0x06F0u:
            vm->cpu.ip = 0x06F0u;
            pc = pr_cc_be(&vm->cpu) ? 0x0707u : 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u))));
            pc = 0x06F6u; break;
        case 0x06F6u:
            vm->cpu.ip = 0x06F6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06F8u; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x06FAu; break;
        case 0x06FAu:
            vm->cpu.ip = 0x06FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u))));
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0700u; break;
        case 0x0700u:
            vm->cpu.ip = 0x0700u;
            pr_vm_cwd(vm);
            pc = 0x0701u; break;
        case 0x0701u:
            vm->cpu.ip = 0x0701u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x11u); }
            pc = 0x0710u; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            pc = pr_cc_b(&vm->cpu) ? 0x071Eu : 0x0712u; break;
        case 0x0712u:
            vm->cpu.ip = 0x0712u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0716u; break;
        case 0x0716u:
            vm->cpu.ip = 0x0716u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0098u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            pc = pr_cc_le(&vm->cpu) ? 0x072Au : 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u))));
            pc = 0x0722u; break;
        case 0x0722u:
            vm->cpu.ip = 0x0722u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF3u)));
            pc = 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x072Au; break;
        case 0x072Au:
            vm->cpu.ip = 0x072Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x072Cu; break;
        case 0x072Cu:
            vm->cpu.ip = 0x072Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0510(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_0510(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
