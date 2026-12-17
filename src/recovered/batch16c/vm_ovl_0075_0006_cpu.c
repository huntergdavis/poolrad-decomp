#include "poolrad/batch16c_vm.h"

/* OVL_0075_0006: canonical_seg=0x0075 entry=0x0006 reachable_end=0x0114 (270 code B, 670 bound B) */
pr_vm_status pr_vm_body_ovl_0075_0006(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0006u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0007u; break;
        case 0x0007u:
            vm->cpu.ip = 0x0007u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0009u; break;
        case 0x0009u:
            vm->cpu.ip = 0x0009u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0052u));
            pc = 0x000Cu; break;
        case 0x000Cu:
            vm->cpu.ip = 0x000Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB5u), (uint8_t)(0x00u));
            pc = 0x0010u; break;
        case 0x0010u:
            vm->cpu.ip = 0x0010u;
            st = pr_vm_call_far(vm, 0x0015u, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0015u:
            vm->cpu.ip = 0x0015u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0018u; break;
        case 0x0018u:
            vm->cpu.ip = 0x0018u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB8u), (uint16_t)(vm->cpu.dx));
            pc = 0x001Bu; break;
        case 0x001Bu:
            vm->cpu.ip = 0x001Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBEu));
            pc = 0x001Eu; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x001Fu; break;
        case 0x001Fu:
            vm->cpu.ip = 0x001Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0020u; break;
        case 0x0020u:
            vm->cpu.ip = 0x0020u;
            vm->cpu.ax = (uint16_t)(0x0042u);
            pc = 0x0023u; break;
        case 0x0023u:
            vm->cpu.ip = 0x0023u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0024u; break;
        case 0x0024u:
            vm->cpu.ip = 0x0024u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0026u; break;
        case 0x0026u:
            vm->cpu.ip = 0x0026u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0027u; break;
        case 0x0027u:
            vm->cpu.ip = 0x0027u;
            st = pr_vm_call_far(vm, 0x002Cu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAFu));
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0030u; break;
        case 0x0030u:
            vm->cpu.ip = 0x0030u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0031u; break;
        case 0x0031u:
            vm->cpu.ip = 0x0031u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x0034u; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0035u; break;
        case 0x0035u:
            vm->cpu.ip = 0x0035u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0036u; break;
        case 0x0036u:
            vm->cpu.ip = 0x0036u;
            st = pr_vm_call_far(vm, 0x003Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x003Fu; break;
        case 0x003Fu:
            vm->cpu.ip = 0x003Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0042u; break;
        case 0x0042u:
            vm->cpu.ip = 0x0042u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBEu));
            pc = 0x0045u; break;
        case 0x0045u:
            vm->cpu.ip = 0x0045u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0046u; break;
        case 0x0046u:
            vm->cpu.ip = 0x0046u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            st = pr_vm_call_far(vm, 0x004Cu, 0x03D0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x004Fu; break;
        case 0x004Fu:
            vm->cpu.ip = 0x004Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0050u; break;
        case 0x0050u:
            vm->cpu.ip = 0x0050u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0056u; break;
        case 0x0056u:
            vm->cpu.ip = 0x0056u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x005Bu; break;
        case 0x005Bu:
            vm->cpu.ip = 0x005Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u)));
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u)));
            pc = 0x0062u; break;
        case 0x0062u:
            vm->cpu.ip = 0x0062u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x006Au; break;
        case 0x006Au:
            vm->cpu.ip = 0x006Au;
            st = pr_vm_call_far(vm, 0x006Fu, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            st = pr_vm_call_far(vm, 0x0074u, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0077u; break;
        case 0x0077u:
            vm->cpu.ip = 0x0077u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x007Au; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x007Du; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBFu))));
            pc = 0x0080u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0086u; break;
        case 0x0086u:
            vm->cpu.ip = 0x0086u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0088u; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFBEu)));
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFBCu)));
            pc = 0x008Eu; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            st = pr_vm_call_far(vm, 0x0093u, 0x03D0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            st = pr_vm_call_far(vm, 0x0098u, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0098u:
            vm->cpu.ip = 0x0098u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBAu), (uint16_t)(vm->cpu.ax));
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBCu), (uint16_t)(vm->cpu.dx));
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49E2u))));
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00A3u; break;
        case 0x00A3u:
            vm->cpu.ip = 0x00A3u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            pr_vm_cwd(vm);
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x00A8u; break;
        case 0x00A8u:
            vm->cpu.ip = 0x00A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBFu))));
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00AEu; break;
        case 0x00AEu:
            vm->cpu.ip = 0x00AEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00B0u; break;
        case 0x00B0u:
            vm->cpu.ip = 0x00B0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x00B4u; break;
        case 0x00B4u:
            vm->cpu.ip = 0x00B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFB8u)));
            pc = 0x00B7u; break;
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFBAu)));
            pc = 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x00BBu; break;
        case 0x00BBu:
            vm->cpu.ip = 0x00BBu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x00BCu; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            st = pr_vm_call_far(vm, 0x00C1u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x00C3u; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x00C5u; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBAu)));
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBCu)));
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB6u))));
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB8u))));
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pc = pr_cc_g(&vm->cpu) ? 0x00DBu : 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            pc = pr_cc_l(&vm->cpu) ? 0x00F9u : 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x00D9u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            pc = pr_cc_be(&vm->cpu) ? 0x00F9u : 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFBFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x00DEu; break;
        case 0x00DEu:
            vm->cpu.ip = 0x00DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBFu))));
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBEu)));
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            pc = pr_cc_be(&vm->cpu) ? 0x00EDu : 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBFu), (uint8_t)(0x01u));
            pc = 0x00EAu; break;
        case 0x00EAu:
            vm->cpu.ip = 0x00EAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFB5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x00EDu; break;
        case 0x00EDu:
            vm->cpu.ip = 0x00EDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBAu)));
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBCu)));
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB6u), (uint16_t)(vm->cpu.ax));
            pc = 0x00F6u; break;
        case 0x00F6u:
            vm->cpu.ip = 0x00F6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB8u), (uint16_t)(vm->cpu.dx));
            pc = 0x00F9u; break;
        case 0x00F9u:
            vm->cpu.ip = 0x00F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFB5u))));
            pc = 0x00FCu; break;
        case 0x00FCu:
            vm->cpu.ip = 0x00FCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00FFu; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            pc = pr_cc_e(&vm->cpu) ? 0x0104u : 0x0101u; break;
        case 0x0101u:
            vm->cpu.ip = 0x0101u;
            pc = 0x0074u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBEu));
            pc = 0x0107u; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0108u; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            st = pr_vm_call_far(vm, 0x010Eu, 0x03D0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0075_0006(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0075u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0075_0006(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
