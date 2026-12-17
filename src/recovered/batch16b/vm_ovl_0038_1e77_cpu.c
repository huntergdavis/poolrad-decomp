#include "poolrad/batch16b_vm.h"

/* OVL_0038_1E77: canonical_seg=0x0038 entry=0x1E77 reachable_end=0x2002 (395 code B, 395 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1e77(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1E77u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1E77u:
            vm->cpu.ip = 0x1E77u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1E78u; break;
        case 0x1E78u:
            vm->cpu.ip = 0x1E78u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1E7Au; break;
        case 0x1E7Au:
            vm->cpu.ip = 0x1E7Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x1E7Du; break;
        case 0x1E7Du:
            vm->cpu.ip = 0x1E7Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1E80u; break;
        case 0x1E80u:
            vm->cpu.ip = 0x1E80u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1E85u; break;
        case 0x1E85u:
            vm->cpu.ip = 0x1E85u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1E89u; break;
        case 0x1E89u:
            vm->cpu.ip = 0x1E89u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x1E8Du; break;
        case 0x1E8Du:
            vm->cpu.ip = 0x1E8Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E90u; break;
        case 0x1E90u:
            vm->cpu.ip = 0x1E90u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E94u; break;
        case 0x1E94u:
            vm->cpu.ip = 0x1E94u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1E98u; break;
        case 0x1E98u:
            vm->cpu.ip = 0x1E98u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1E9Cu; break;
        case 0x1E9Cu:
            vm->cpu.ip = 0x1E9Cu;
            st = pr_vm_call_far(vm, 0x1EA1u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EA1u:
            vm->cpu.ip = 0x1EA1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1EA4u; break;
        case 0x1EA4u:
            vm->cpu.ip = 0x1EA4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1EA8u; break;
        case 0x1EA8u:
            vm->cpu.ip = 0x1EA8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1EACu; break;
        case 0x1EACu:
            vm->cpu.ip = 0x1EACu;
            st = pr_vm_call_far(vm, 0x1EB1u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EB1u:
            vm->cpu.ip = 0x1EB1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1EB4u; break;
        case 0x1EB4u:
            vm->cpu.ip = 0x1EB4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1EB7u; break;
        case 0x1EB7u:
            vm->cpu.ip = 0x1EB7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1EBAu; break;
        case 0x1EBAu:
            vm->cpu.ip = 0x1EBAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1EBEu; break;
        case 0x1EBEu:
            vm->cpu.ip = 0x1EBEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1EC2u; break;
        case 0x1EC2u:
            vm->cpu.ip = 0x1EC2u;
            st = pr_vm_call_far(vm, 0x1EC7u, 0x0068u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EC7u:
            vm->cpu.ip = 0x1EC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1EC9u; break;
        case 0x1EC9u:
            vm->cpu.ip = 0x1EC9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1ECEu : 0x1ECBu; break;
        case 0x1ECBu:
            vm->cpu.ip = 0x1ECBu;
            pc = 0x1FFCu; break;
        case 0x1ECEu:
            vm->cpu.ip = 0x1ECEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1ED1u; break;
        case 0x1ED1u:
            vm->cpu.ip = 0x1ED1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1ED4u; break;
        case 0x1ED4u:
            vm->cpu.ip = 0x1ED4u;
            st = pr_vm_call_far(vm, 0x1ED9u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ED9u:
            vm->cpu.ip = 0x1ED9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EDAu; break;
        case 0x1EDAu:
            vm->cpu.ip = 0x1EDAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1EDDu; break;
        case 0x1EDDu:
            vm->cpu.ip = 0x1EDDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1EE0u; break;
        case 0x1EE0u:
            vm->cpu.ip = 0x1EE0u;
            st = pr_vm_call_far(vm, 0x1EE5u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EE5u:
            vm->cpu.ip = 0x1EE5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EE6u; break;
        case 0x1EE6u:
            vm->cpu.ip = 0x1EE6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x1EE9u; break;
        case 0x1EE9u:
            vm->cpu.ip = 0x1EE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1EEAu; break;
        case 0x1EEAu:
            vm->cpu.ip = 0x1EEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EEBu; break;
        case 0x1EEBu:
            vm->cpu.ip = 0x1EEBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x1EEEu; break;
        case 0x1EEEu:
            vm->cpu.ip = 0x1EEEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1EEFu; break;
        case 0x1EEFu:
            vm->cpu.ip = 0x1EEFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EF0u; break;
        case 0x1EF0u:
            vm->cpu.ip = 0x1EF0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x1EF3u; break;
        case 0x1EF3u:
            vm->cpu.ip = 0x1EF3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1EF4u; break;
        case 0x1EF4u:
            vm->cpu.ip = 0x1EF4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EF5u; break;
        case 0x1EF5u:
            vm->cpu.ip = 0x1EF5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x1EF9u; break;
        case 0x1EF9u:
            vm->cpu.ip = 0x1EF9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x1EFDu; break;
        case 0x1EFDu:
            vm->cpu.ip = 0x1EFDu;
            st = pr_vm_call_far(vm, 0x1F02u, 0x03DBu, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F02u:
            vm->cpu.ip = 0x1F02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1F04u; break;
        case 0x1F04u:
            vm->cpu.ip = 0x1F04u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F09u : 0x1F06u; break;
        case 0x1F06u:
            vm->cpu.ip = 0x1F06u;
            pc = 0x1FFCu; break;
        case 0x1F09u:
            vm->cpu.ip = 0x1F09u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1F0Cu; break;
        case 0x1F0Cu:
            vm->cpu.ip = 0x1F0Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1F0Fu; break;
        case 0x1F0Fu:
            vm->cpu.ip = 0x1F0Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x1F12u; break;
        case 0x1F12u:
            vm->cpu.ip = 0x1F12u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F13u; break;
        case 0x1F13u:
            vm->cpu.ip = 0x1F13u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F14u; break;
        case 0x1F14u:
            vm->cpu.ip = 0x1F14u;
            vm->cpu.di = (uint16_t)(0x1E63u);
            pc = 0x1F17u; break;
        case 0x1F17u:
            vm->cpu.ip = 0x1F17u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F18u; break;
        case 0x1F18u:
            vm->cpu.ip = 0x1F18u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F19u; break;
        case 0x1F19u:
            vm->cpu.ip = 0x1F19u;
            st = pr_vm_call_far(vm, 0x1F1Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F1Eu:
            vm->cpu.ip = 0x1F1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1F20u; break;
        case 0x1F20u:
            vm->cpu.ip = 0x1F20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F21u; break;
        case 0x1F21u:
            vm->cpu.ip = 0x1F21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1F23u; break;
        case 0x1F23u:
            vm->cpu.ip = 0x1F23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F24u; break;
        case 0x1F24u:
            vm->cpu.ip = 0x1F24u;
            st = pr_vm_call_far(vm, 0x1F29u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F29u:
            vm->cpu.ip = 0x1F29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x1F2Bu; break;
        case 0x1F2Bu:
            vm->cpu.ip = 0x1F2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F2Cu; break;
        case 0x1F2Cu:
            vm->cpu.ip = 0x1F2Cu;
            st = pr_vm_call_far(vm, 0x1F31u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F31u:
            vm->cpu.ip = 0x1F31u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1F34u; break;
        case 0x1F34u:
            vm->cpu.ip = 0x1F34u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1F37u; break;
        case 0x1F37u:
            vm->cpu.ip = 0x1F37u;
            st = pr_vm_call_far(vm, 0x1F3Cu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F3Cu:
            vm->cpu.ip = 0x1F3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F3Du; break;
        case 0x1F3Du:
            vm->cpu.ip = 0x1F3Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1F40u; break;
        case 0x1F40u:
            vm->cpu.ip = 0x1F40u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1F43u; break;
        case 0x1F43u:
            vm->cpu.ip = 0x1F43u;
            st = pr_vm_call_far(vm, 0x1F48u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F48u:
            vm->cpu.ip = 0x1F48u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F49u; break;
        case 0x1F49u:
            vm->cpu.ip = 0x1F49u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1F4Du; break;
        case 0x1F4Du:
            vm->cpu.ip = 0x1F4Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1F51u; break;
        case 0x1F51u:
            vm->cpu.ip = 0x1F51u;
            st = pr_vm_call_far(vm, 0x1F56u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F56u:
            vm->cpu.ip = 0x1F56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F57u; break;
        case 0x1F57u:
            vm->cpu.ip = 0x1F57u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1F5Bu; break;
        case 0x1F5Bu:
            vm->cpu.ip = 0x1F5Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1F5Fu; break;
        case 0x1F5Fu:
            vm->cpu.ip = 0x1F5Fu;
            st = pr_vm_call_far(vm, 0x1F64u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F64u:
            vm->cpu.ip = 0x1F64u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F65u; break;
        case 0x1F65u:
            vm->cpu.ip = 0x1F65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1F67u; break;
        case 0x1F67u:
            vm->cpu.ip = 0x1F67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F68u; break;
        case 0x1F68u:
            vm->cpu.ip = 0x1F68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Du));
            pc = 0x1F6Au; break;
        case 0x1F6Au:
            vm->cpu.ip = 0x1F6Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F6Bu; break;
        case 0x1F6Bu:
            vm->cpu.ip = 0x1F6Bu;
            st = pr_vm_call_far(vm, 0x1F70u, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F70u:
            vm->cpu.ip = 0x1F70u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Bu), (uint8_t)(0x0Au));
            pc = 0x1F75u; break;
        case 0x1F75u:
            vm->cpu.ip = 0x1F75u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1F79u; break;
        case 0x1F79u:
            vm->cpu.ip = 0x1F79u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1F7Du; break;
        case 0x1F7Du:
            vm->cpu.ip = 0x1F7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x1F7Fu; break;
        case 0x1F7Fu:
            vm->cpu.ip = 0x1F7Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F80u; break;
        case 0x1F80u:
            vm->cpu.ip = 0x1F80u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1F82u; break;
        case 0x1F82u:
            vm->cpu.ip = 0x1F82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F83u; break;
        case 0x1F83u:
            vm->cpu.ip = 0x1F83u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1F86u; break;
        case 0x1F86u:
            vm->cpu.ip = 0x1F86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x1F8Bu; break;
        case 0x1F8Bu:
            vm->cpu.ip = 0x1F8Bu;
            pr_vm_cbw(vm);
            pc = 0x1F8Cu; break;
        case 0x1F8Cu:
            vm->cpu.ip = 0x1F8Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x1F8Eu; break;
        case 0x1F8Eu:
            vm->cpu.ip = 0x1F8Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1F90u; break;
        case 0x1F90u:
            vm->cpu.ip = 0x1F90u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Cu));
            pc = 0x1F93u; break;
        case 0x1F93u:
            vm->cpu.ip = 0x1F93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F94u; break;
        case 0x1F94u:
            vm->cpu.ip = 0x1F94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F96u; break;
        case 0x1F96u:
            vm->cpu.ip = 0x1F96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F97u; break;
        case 0x1F97u:
            vm->cpu.ip = 0x1F97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F99u; break;
        case 0x1F99u:
            vm->cpu.ip = 0x1F99u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F9Au; break;
        case 0x1F9Au:
            vm->cpu.ip = 0x1F9Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1F9Du; break;
        case 0x1F9Du:
            vm->cpu.ip = 0x1F9Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1FA2u; break;
        case 0x1FA2u:
            vm->cpu.ip = 0x1FA2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x1FA6u; break;
        case 0x1FA6u:
            vm->cpu.ip = 0x1FA6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1FAAu; break;
        case 0x1FAAu:
            vm->cpu.ip = 0x1FAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1FACu; break;
        case 0x1FACu:
            vm->cpu.ip = 0x1FACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FADu; break;
        case 0x1FADu:
            vm->cpu.ip = 0x1FADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFEu));
            pc = 0x1FAFu; break;
        case 0x1FAFu:
            vm->cpu.ip = 0x1FAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FB0u; break;
        case 0x1FB0u:
            vm->cpu.ip = 0x1FB0u;
            st = pr_vm_call_far(vm, 0x1FB5u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FB5u:
            vm->cpu.ip = 0x1FB5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FB6u; break;
        case 0x1FB6u:
            vm->cpu.ip = 0x1FB6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x1FB9u; break;
        case 0x1FB9u:
            vm->cpu.ip = 0x1FB9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FBAu; break;
        case 0x1FBAu:
            vm->cpu.ip = 0x1FBAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FBBu; break;
        case 0x1FBBu:
            vm->cpu.ip = 0x1FBBu;
            vm->cpu.di = (uint16_t)(0x1E6Cu);
            pc = 0x1FBEu; break;
        case 0x1FBEu:
            vm->cpu.ip = 0x1FBEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FBFu; break;
        case 0x1FBFu:
            vm->cpu.ip = 0x1FBFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FC0u; break;
        case 0x1FC0u:
            vm->cpu.ip = 0x1FC0u;
            st = pr_vm_call_far(vm, 0x1FC5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FC5u:
            vm->cpu.ip = 0x1FC5u;
            st = pr_vm_call_far(vm, 0x1FCAu, 0x00B0u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FCAu:
            vm->cpu.ip = 0x1FCAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1FCEu; break;
        case 0x1FCEu:
            vm->cpu.ip = 0x1FCEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1FD2u; break;
        case 0x1FD2u:
            vm->cpu.ip = 0x1FD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x1FD4u; break;
        case 0x1FD4u:
            vm->cpu.ip = 0x1FD4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FD5u; break;
        case 0x1FD5u:
            vm->cpu.ip = 0x1FD5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x1FD8u; break;
        case 0x1FD8u:
            vm->cpu.ip = 0x1FD8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FD9u; break;
        case 0x1FD9u:
            vm->cpu.ip = 0x1FD9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FDAu; break;
        case 0x1FDAu:
            vm->cpu.ip = 0x1FDAu;
            st = pr_vm_call_far(vm, 0x1FDFu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FDFu:
            vm->cpu.ip = 0x1FDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1FE1u; break;
        case 0x1FE1u:
            vm->cpu.ip = 0x1FE1u;
            pc = pr_cc_e(&vm->cpu) ? 0x1FFCu : 0x1FE3u; break;
        case 0x1FE3u:
            vm->cpu.ip = 0x1FE3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x1FE5u; break;
        case 0x1FE5u:
            vm->cpu.ip = 0x1FE5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FE6u; break;
        case 0x1FE6u:
            vm->cpu.ip = 0x1FE6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1FEAu; break;
        case 0x1FEAu:
            vm->cpu.ip = 0x1FEAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1FEEu; break;
        case 0x1FEEu:
            vm->cpu.ip = 0x1FEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1FF1u; break;
        case 0x1FF1u:
            vm->cpu.ip = 0x1FF1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1FF4u; break;
        case 0x1FF4u:
            vm->cpu.ip = 0x1FF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1FF6u; break;
        case 0x1FF6u:
            vm->cpu.ip = 0x1FF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FF7u; break;
        case 0x1FF7u:
            vm->cpu.ip = 0x1FF7u;
            st = pr_vm_call_far(vm, 0x1FFCu, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FFCu:
            vm->cpu.ip = 0x1FFCu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1FFEu; break;
        case 0x1FFEu:
            vm->cpu.ip = 0x1FFEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1FFFu; break;
        case 0x1FFFu:
            vm->cpu.ip = 0x1FFFu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1e77(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1e77(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
