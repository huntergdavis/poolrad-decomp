#include "poolrad/batch16c_vm.h"

/* OVL_0077_1F52: canonical_seg=0x0077 entry=0x1F52 reachable_end=0x211A (456 code B, 516 bound B) */
pr_vm_status pr_vm_body_ovl_0077_1f52(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1F52u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1F52u:
            vm->cpu.ip = 0x1F52u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1F53u; break;
        case 0x1F53u:
            vm->cpu.ip = 0x1F53u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1F55u; break;
        case 0x1F55u:
            vm->cpu.ip = 0x1F55u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x010Au));
            pc = 0x1F59u; break;
        case 0x1F59u:
            vm->cpu.ip = 0x1F59u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x00u));
            pc = 0x1F5Du; break;
        case 0x1F5Du:
            vm->cpu.ip = 0x1F5Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4718u)));
            pc = 0x1F61u; break;
        case 0x1F61u:
            vm->cpu.ip = 0x1F61u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x1F65u; break;
        case 0x1F65u:
            vm->cpu.ip = 0x1F65u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1F68u; break;
        case 0x1F68u:
            vm->cpu.ip = 0x1F68u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1F6Bu; break;
        case 0x1F6Bu:
            vm->cpu.ip = 0x1F6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1F6Du; break;
        case 0x1F6Du:
            vm->cpu.ip = 0x1F6Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F6Eu; break;
        case 0x1F6Eu:
            vm->cpu.ip = 0x1F6Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1F70u; break;
        case 0x1F70u:
            vm->cpu.ip = 0x1F70u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F71u; break;
        case 0x1F71u:
            vm->cpu.ip = 0x1F71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1F73u; break;
        case 0x1F73u:
            vm->cpu.ip = 0x1F73u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F74u; break;
        case 0x1F74u:
            vm->cpu.ip = 0x1F74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1F76u; break;
        case 0x1F76u:
            vm->cpu.ip = 0x1F76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F77u; break;
        case 0x1F77u:
            vm->cpu.ip = 0x1F77u;
            st = pr_vm_call_far(vm, 0x1F7Cu, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F7Cu:
            vm->cpu.ip = 0x1F7Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F7Eu; break;
        case 0x1F7Eu:
            vm->cpu.ip = 0x1F7Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F7Fu; break;
        case 0x1F7Fu:
            vm->cpu.ip = 0x1F7Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x1F81u; break;
        case 0x1F81u:
            vm->cpu.ip = 0x1F81u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F82u; break;
        case 0x1F82u:
            vm->cpu.ip = 0x1F82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1F84u; break;
        case 0x1F84u:
            vm->cpu.ip = 0x1F84u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F85u; break;
        case 0x1F85u:
            vm->cpu.ip = 0x1F85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1F87u; break;
        case 0x1F87u:
            vm->cpu.ip = 0x1F87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F88u; break;
        case 0x1F88u:
            vm->cpu.ip = 0x1F88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1F8Au; break;
        case 0x1F8Au:
            vm->cpu.ip = 0x1F8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F8Bu; break;
        case 0x1F8Bu:
            vm->cpu.ip = 0x1F8Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F8Du; break;
        case 0x1F8Du:
            vm->cpu.ip = 0x1F8Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F8Eu; break;
        case 0x1F8Eu:
            vm->cpu.ip = 0x1F8Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF7u));
            pc = 0x1F92u; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F93u; break;
        case 0x1F93u:
            vm->cpu.ip = 0x1F93u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F94u; break;
        case 0x1F94u:
            vm->cpu.ip = 0x1F94u;
            vm->cpu.di = (uint16_t)(0x1EC8u);
            pc = 0x1F97u; break;
        case 0x1F97u:
            vm->cpu.ip = 0x1F97u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F98u; break;
        case 0x1F98u:
            vm->cpu.ip = 0x1F98u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F99u; break;
        case 0x1F99u:
            vm->cpu.ip = 0x1F99u;
            st = pr_vm_call_far(vm, 0x1F9Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F9Eu:
            vm->cpu.ip = 0x1F9Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1FA1u; break;
        case 0x1FA1u:
            vm->cpu.ip = 0x1FA1u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1FA2u; break;
        case 0x1FA2u:
            vm->cpu.ip = 0x1FA2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FA3u; break;
        case 0x1FA3u:
            vm->cpu.ip = 0x1FA3u;
            st = pr_vm_call_far(vm, 0x1FA8u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FA8u:
            vm->cpu.ip = 0x1FA8u;
            st = pr_vm_call_far(vm, 0x1FADu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FADu:
            vm->cpu.ip = 0x1FADu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x1FB0u; break;
        case 0x1FB0u:
            vm->cpu.ip = 0x1FB0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FB1u; break;
        case 0x1FB1u:
            vm->cpu.ip = 0x1FB1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FB2u; break;
        case 0x1FB2u:
            vm->cpu.ip = 0x1FB2u;
            vm->cpu.di = (uint16_t)(0x1EF0u);
            pc = 0x1FB5u; break;
        case 0x1FB5u:
            vm->cpu.ip = 0x1FB5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FB6u; break;
        case 0x1FB6u:
            vm->cpu.ip = 0x1FB6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FB7u; break;
        case 0x1FB7u:
            vm->cpu.ip = 0x1FB7u;
            st = pr_vm_call_far(vm, 0x1FBCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FBCu:
            vm->cpu.ip = 0x1FBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1FBEu; break;
        case 0x1FBEu:
            vm->cpu.ip = 0x1FBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FBFu; break;
        case 0x1FBFu:
            vm->cpu.ip = 0x1FBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1FC1u; break;
        case 0x1FC1u:
            vm->cpu.ip = 0x1FC1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FC2u; break;
        case 0x1FC2u:
            vm->cpu.ip = 0x1FC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1FC4u; break;
        case 0x1FC4u:
            vm->cpu.ip = 0x1FC4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FC5u; break;
        case 0x1FC5u:
            vm->cpu.ip = 0x1FC5u;
            st = pr_vm_call_far(vm, 0x1FCAu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FCAu:
            vm->cpu.ip = 0x1FCAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x1FCCu; break;
        case 0x1FCCu:
            vm->cpu.ip = 0x1FCCu;
            pc = pr_cc_e(&vm->cpu) ? 0x1FD1u : 0x1FCEu; break;
        case 0x1FCEu:
            vm->cpu.ip = 0x1FCEu;
            pc = 0x2053u; break;
        case 0x1FD1u:
            vm->cpu.ip = 0x1FD1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1FD5u; break;
        case 0x1FD5u:
            vm->cpu.ip = 0x1FD5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1FD9u; break;
        case 0x1FD9u:
            vm->cpu.ip = 0x1FD9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FDAu; break;
        case 0x1FDAu:
            vm->cpu.ip = 0x1FDAu;
            st = pr_vm_call_near(vm, 0x1FDDu, 0x28BEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FDDu:
            vm->cpu.ip = 0x1FDDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1FE0u; break;
        case 0x1FE0u:
            vm->cpu.ip = 0x1FE0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1FE3u; break;
        case 0x1FE3u:
            vm->cpu.ip = 0x1FE3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1FE7u; break;
        case 0x1FE7u:
            vm->cpu.ip = 0x1FE7u;
            pc = pr_cc_g(&vm->cpu) ? 0x1FF2u : 0x1FE9u; break;
        case 0x1FE9u:
            vm->cpu.ip = 0x1FE9u;
            pc = pr_cc_l(&vm->cpu) ? 0x2009u : 0x1FEBu; break;
        case 0x1FEBu:
            vm->cpu.ip = 0x1FEBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00C8u); }
            pc = 0x1FF0u; break;
        case 0x1FF0u:
            vm->cpu.ip = 0x1FF0u;
            pc = pr_cc_b(&vm->cpu) ? 0x2009u : 0x1FF2u; break;
        case 0x1FF2u:
            vm->cpu.ip = 0x1FF2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x01u));
            pc = 0x1FF6u; break;
        case 0x1FF6u:
            vm->cpu.ip = 0x1FF6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x00C8u))); }
            pc = 0x1FFBu; break;
        case 0x1FFBu:
            vm->cpu.ip = 0x1FFBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sbb16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u))); }
            pc = 0x1FFFu; break;
        case 0x1FFFu:
            vm->cpu.ip = 0x1FFFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2002u; break;
        case 0x2002u:
            vm->cpu.ip = 0x2002u;
            st = pr_vm_call_far(vm, 0x2007u, 0x008Fu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2007u:
            vm->cpu.ip = 0x2007u;
            pc = 0x2053u; break;
        case 0x2009u:
            vm->cpu.ip = 0x2009u;
            vm->cpu.di = (uint16_t)(0x67F4u);
            pc = 0x200Cu; break;
        case 0x200Cu:
            vm->cpu.ip = 0x200Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x200Du; break;
        case 0x200Du:
            vm->cpu.ip = 0x200Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x200Eu; break;
        case 0x200Eu:
            vm->cpu.ip = 0x200Eu;
            st = pr_vm_call_far(vm, 0x2013u, 0x008Fu, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2013u:
            vm->cpu.ip = 0x2013u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x2016u; break;
        case 0x2016u:
            vm->cpu.ip = 0x2016u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x2019u; break;
        case 0x2019u:
            vm->cpu.ip = 0x2019u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x201Du; break;
        case 0x201Du:
            vm->cpu.ip = 0x201Du;
            pc = pr_cc_g(&vm->cpu) ? 0x2028u : 0x201Fu; break;
        case 0x201Fu:
            vm->cpu.ip = 0x201Fu;
            pc = pr_cc_l(&vm->cpu) ? 0x203Fu : 0x2021u; break;
        case 0x2021u:
            vm->cpu.ip = 0x2021u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00C8u); }
            pc = 0x2026u; break;
        case 0x2026u:
            vm->cpu.ip = 0x2026u;
            pc = pr_cc_b(&vm->cpu) ? 0x203Fu : 0x2028u; break;
        case 0x2028u:
            vm->cpu.ip = 0x2028u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x01u));
            pc = 0x202Cu; break;
        case 0x202Cu:
            vm->cpu.ip = 0x202Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), 0x00C8u))); }
            pc = 0x2031u; break;
        case 0x2031u:
            vm->cpu.ip = 0x2031u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sbb16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u))); }
            pc = 0x2035u; break;
        case 0x2035u:
            vm->cpu.ip = 0x2035u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x2038u; break;
        case 0x2038u:
            vm->cpu.ip = 0x2038u;
            st = pr_vm_call_far(vm, 0x203Du, 0x008Fu, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x203Du:
            vm->cpu.ip = 0x203Du;
            pc = 0x2053u; break;
        case 0x203Fu:
            vm->cpu.ip = 0x203Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x2042u; break;
        case 0x2042u:
            vm->cpu.ip = 0x2042u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2043u; break;
        case 0x2043u:
            vm->cpu.ip = 0x2043u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2044u; break;
        case 0x2044u:
            vm->cpu.ip = 0x2044u;
            vm->cpu.di = (uint16_t)(0x1EFFu);
            pc = 0x2047u; break;
        case 0x2047u:
            vm->cpu.ip = 0x2047u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2048u; break;
        case 0x2048u:
            vm->cpu.ip = 0x2048u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2049u; break;
        case 0x2049u:
            vm->cpu.ip = 0x2049u;
            st = pr_vm_call_far(vm, 0x204Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x204Eu:
            vm->cpu.ip = 0x204Eu;
            st = pr_vm_call_far(vm, 0x2053u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2053u:
            vm->cpu.ip = 0x2053u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2057u; break;
        case 0x2057u:
            vm->cpu.ip = 0x2057u;
            pc = pr_cc_ne(&vm->cpu) ? 0x205Cu : 0x2059u; break;
        case 0x2059u:
            vm->cpu.ip = 0x2059u;
            pc = 0x20F8u; break;
        case 0x205Cu:
            vm->cpu.ip = 0x205Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x205Fu; break;
        case 0x205Fu:
            vm->cpu.ip = 0x205Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0035u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2064u; break;
        case 0x2064u:
            vm->cpu.ip = 0x2064u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2099u : 0x2066u; break;
        case 0x2066u:
            vm->cpu.ip = 0x2066u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2068u; break;
        case 0x2068u:
            vm->cpu.ip = 0x2068u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2069u; break;
        case 0x2069u:
            vm->cpu.ip = 0x2069u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x206Bu; break;
        case 0x206Bu:
            vm->cpu.ip = 0x206Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x206Cu; break;
        case 0x206Cu:
            vm->cpu.ip = 0x206Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x206Eu; break;
        case 0x206Eu:
            vm->cpu.ip = 0x206Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x206Fu; break;
        case 0x206Fu:
            vm->cpu.ip = 0x206Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2071u; break;
        case 0x2071u:
            vm->cpu.ip = 0x2071u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2072u; break;
        case 0x2072u:
            vm->cpu.ip = 0x2072u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x2074u; break;
        case 0x2074u:
            vm->cpu.ip = 0x2074u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2075u; break;
        case 0x2075u:
            vm->cpu.ip = 0x2075u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2077u; break;
        case 0x2077u:
            vm->cpu.ip = 0x2077u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2078u; break;
        case 0x2078u:
            vm->cpu.ip = 0x2078u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF7u));
            pc = 0x207Cu; break;
        case 0x207Cu:
            vm->cpu.ip = 0x207Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x207Du; break;
        case 0x207Du:
            vm->cpu.ip = 0x207Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x207Eu; break;
        case 0x207Eu:
            vm->cpu.ip = 0x207Eu;
            vm->cpu.di = (uint16_t)(0x1F10u);
            pc = 0x2081u; break;
        case 0x2081u:
            vm->cpu.ip = 0x2081u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2082u; break;
        case 0x2082u:
            vm->cpu.ip = 0x2082u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2083u; break;
        case 0x2083u:
            vm->cpu.ip = 0x2083u;
            st = pr_vm_call_far(vm, 0x2088u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2088u:
            vm->cpu.ip = 0x2088u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x208Bu; break;
        case 0x208Bu:
            vm->cpu.ip = 0x208Bu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x208Cu; break;
        case 0x208Cu:
            vm->cpu.ip = 0x208Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x208Du; break;
        case 0x208Du:
            vm->cpu.ip = 0x208Du;
            st = pr_vm_call_far(vm, 0x2092u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2092u:
            vm->cpu.ip = 0x2092u;
            st = pr_vm_call_far(vm, 0x2097u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2097u:
            vm->cpu.ip = 0x2097u;
            pc = 0x20F8u; break;
        case 0x2099u:
            vm->cpu.ip = 0x2099u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x209Cu; break;
        case 0x209Cu:
            vm->cpu.ip = 0x209Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0035u), (uint8_t)(0x00u));
            pc = 0x20A1u; break;
        case 0x20A1u:
            vm->cpu.ip = 0x20A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4718u)));
            pc = 0x20A5u; break;
        case 0x20A5u:
            vm->cpu.ip = 0x20A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x20A9u; break;
        case 0x20A9u:
            vm->cpu.ip = 0x20A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x20ACu; break;
        case 0x20ACu:
            vm->cpu.ip = 0x20ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x20AFu; break;
        case 0x20AFu:
            vm->cpu.ip = 0x20AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x20B1u; break;
        case 0x20B1u:
            vm->cpu.ip = 0x20B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20B2u; break;
        case 0x20B2u:
            vm->cpu.ip = 0x20B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x20B4u; break;
        case 0x20B4u:
            vm->cpu.ip = 0x20B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20B5u; break;
        case 0x20B5u:
            vm->cpu.ip = 0x20B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x20B7u; break;
        case 0x20B7u:
            vm->cpu.ip = 0x20B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20B8u; break;
        case 0x20B8u:
            vm->cpu.ip = 0x20B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x20BAu; break;
        case 0x20BAu:
            vm->cpu.ip = 0x20BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20BBu; break;
        case 0x20BBu:
            vm->cpu.ip = 0x20BBu;
            st = pr_vm_call_far(vm, 0x20C0u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20C0u:
            vm->cpu.ip = 0x20C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x20C2u; break;
        case 0x20C2u:
            vm->cpu.ip = 0x20C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20C3u; break;
        case 0x20C3u:
            vm->cpu.ip = 0x20C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x20C5u; break;
        case 0x20C5u:
            vm->cpu.ip = 0x20C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20C6u; break;
        case 0x20C6u:
            vm->cpu.ip = 0x20C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x20C8u; break;
        case 0x20C8u:
            vm->cpu.ip = 0x20C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20C9u; break;
        case 0x20C9u:
            vm->cpu.ip = 0x20C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x20CBu; break;
        case 0x20CBu:
            vm->cpu.ip = 0x20CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20CCu; break;
        case 0x20CCu:
            vm->cpu.ip = 0x20CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x20CEu; break;
        case 0x20CEu:
            vm->cpu.ip = 0x20CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20CFu; break;
        case 0x20CFu:
            vm->cpu.ip = 0x20CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x20D1u; break;
        case 0x20D1u:
            vm->cpu.ip = 0x20D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20D2u; break;
        case 0x20D2u:
            vm->cpu.ip = 0x20D2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF7u));
            pc = 0x20D6u; break;
        case 0x20D6u:
            vm->cpu.ip = 0x20D6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20D7u; break;
        case 0x20D7u:
            vm->cpu.ip = 0x20D7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20D8u; break;
        case 0x20D8u:
            vm->cpu.ip = 0x20D8u;
            vm->cpu.di = (uint16_t)(0x1F36u);
            pc = 0x20DBu; break;
        case 0x20DBu:
            vm->cpu.ip = 0x20DBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x20DCu; break;
        case 0x20DCu:
            vm->cpu.ip = 0x20DCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20DDu; break;
        case 0x20DDu:
            vm->cpu.ip = 0x20DDu;
            st = pr_vm_call_far(vm, 0x20E2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20E2u:
            vm->cpu.ip = 0x20E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x20E5u; break;
        case 0x20E5u:
            vm->cpu.ip = 0x20E5u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x20E6u; break;
        case 0x20E6u:
            vm->cpu.ip = 0x20E6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20E7u; break;
        case 0x20E7u:
            vm->cpu.ip = 0x20E7u;
            st = pr_vm_call_far(vm, 0x20ECu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20ECu:
            vm->cpu.ip = 0x20ECu;
            st = pr_vm_call_far(vm, 0x20F1u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20F1u:
            vm->cpu.ip = 0x20F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x20F4u; break;
        case 0x20F4u:
            vm->cpu.ip = 0x20F4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x20F8u; break;
        case 0x20F8u:
            vm->cpu.ip = 0x20F8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x20FCu; break;
        case 0x20FCu:
            vm->cpu.ip = 0x20FCu;
            pc = pr_cc_e(&vm->cpu) ? 0x2103u : 0x20FEu; break;
        case 0x20FEu:
            vm->cpu.ip = 0x20FEu;
            st = pr_vm_call_far(vm, 0x2103u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2103u:
            vm->cpu.ip = 0x2103u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2105u; break;
        case 0x2105u:
            vm->cpu.ip = 0x2105u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2106u; break;
        case 0x2106u:
            vm->cpu.ip = 0x2106u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x2108u; break;
        case 0x2108u:
            vm->cpu.ip = 0x2108u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2109u; break;
        case 0x2109u:
            vm->cpu.ip = 0x2109u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x210Bu; break;
        case 0x210Bu:
            vm->cpu.ip = 0x210Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x210Cu; break;
        case 0x210Cu:
            vm->cpu.ip = 0x210Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x210Eu; break;
        case 0x210Eu:
            vm->cpu.ip = 0x210Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x210Fu; break;
        case 0x210Fu:
            vm->cpu.ip = 0x210Fu;
            st = pr_vm_call_far(vm, 0x2114u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2114u:
            vm->cpu.ip = 0x2114u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2116u; break;
        case 0x2116u:
            vm->cpu.ip = 0x2116u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2117u; break;
        case 0x2117u:
            vm->cpu.ip = 0x2117u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_1f52(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0077_1f52(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
