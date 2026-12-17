#include "poolrad/batch16c_vm.h"

/* OVL_0077_004A: canonical_seg=0x0077 entry=0x004A reachable_end=0x050D (1219 code B, 1219 bound B) */
pr_vm_status pr_vm_body_ovl_0077_004a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x004Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x004Au:
            vm->cpu.ip = 0x004Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x004Bu; break;
        case 0x004Bu:
            vm->cpu.ip = 0x004Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0308u));
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4716u), (uint16_t)(vm->cpu.ax));
            pc = 0x005Bu; break;
        case 0x005Bu:
            vm->cpu.ip = 0x005Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4718u), (uint16_t)(vm->cpu.dx));
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            st = pr_vm_call_far(vm, 0x0064u, 0x0709u, 0x0CABu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0064u:
            vm->cpu.ip = 0x0064u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0067u; break;
        case 0x0067u:
            vm->cpu.ip = 0x0067u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0069u; break;
        case 0x0069u:
            vm->cpu.ip = 0x0069u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x006Au; break;
        case 0x006Au:
            vm->cpu.ip = 0x006Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x006Cu; break;
        case 0x006Cu:
            vm->cpu.ip = 0x006Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x006Du; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x006Fu; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0072u; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            st = pr_vm_call_far(vm, 0x0078u, 0x03F1u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4718u)));
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0080u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0086u; break;
        case 0x0086u:
            vm->cpu.ip = 0x0086u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0088u; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0089u; break;
        case 0x0089u:
            vm->cpu.ip = 0x0089u;
            st = pr_vm_call_far(vm, 0x008Eu, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0098u; break;
        case 0x0098u:
            vm->cpu.ip = 0x0098u;
            pc = pr_cc_be(&vm->cpu) ? 0x00C2u : 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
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
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00AAu; break;
        case 0x00AAu:
            vm->cpu.ip = 0x00AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00ADu; break;
        case 0x00ADu:
            vm->cpu.ip = 0x00ADu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF3u));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00B2u; break;
        case 0x00B2u:
            vm->cpu.ip = 0x00B2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x00B6u; break;
        case 0x00B6u:
            vm->cpu.ip = 0x00B6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00B7u; break;
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00B8u; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            st = pr_vm_call_far(vm, 0x00BDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            st = pr_vm_call_far(vm, 0x00C2u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x00CFu; break;
        case 0x00CFu:
            vm->cpu.ip = 0x00CFu;
            pr_vm_cbw(vm);
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            vm->cpu.dx = (uint16_t)(0x0007u);
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0FECu));
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x00DCu; break;
        case 0x00DCu:
            vm->cpu.ip = 0x00DCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00DDu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00E3u; break;
        case 0x00E3u:
            vm->cpu.ip = 0x00E3u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00E7u; break;
        case 0x00E7u:
            vm->cpu.ip = 0x00E7u;
            st = pr_vm_call_far(vm, 0x00ECu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x00F2u; break;
        case 0x00F2u:
            vm->cpu.ip = 0x00F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x00F5u; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00F6u; break;
        case 0x00F6u:
            vm->cpu.ip = 0x00F6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x00FAu; break;
        case 0x00FAu:
            vm->cpu.ip = 0x00FAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00FCu; break;
        case 0x00FCu:
            vm->cpu.ip = 0x00FCu;
            st = pr_vm_call_far(vm, 0x0101u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0101u:
            vm->cpu.ip = 0x0101u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu))));
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0107u; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x010Cu; break;
        case 0x010Cu:
            vm->cpu.ip = 0x010Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x010Eu; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0114u; break;
        case 0x0114u:
            vm->cpu.ip = 0x0114u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            pr_vm_cbw(vm);
            pc = 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0122u; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0124u; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0F03u));
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0129u; break;
        case 0x0129u:
            vm->cpu.ip = 0x0129u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x012Au; break;
        case 0x012Au:
            vm->cpu.ip = 0x012Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x012Fu; break;
        case 0x012Fu:
            vm->cpu.ip = 0x012Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0130u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0133u; break;
        case 0x0133u:
            vm->cpu.ip = 0x0133u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0134u; break;
        case 0x0134u:
            vm->cpu.ip = 0x0134u;
            st = pr_vm_call_far(vm, 0x0139u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0139u:
            vm->cpu.ip = 0x0139u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x013Cu; break;
        case 0x013Cu:
            vm->cpu.ip = 0x013Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x013Du; break;
        case 0x013Du:
            vm->cpu.ip = 0x013Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x013Fu; break;
        case 0x013Fu:
            vm->cpu.ip = 0x013Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0140u; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0142u; break;
        case 0x0142u:
            vm->cpu.ip = 0x0142u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0143u; break;
        case 0x0143u:
            vm->cpu.ip = 0x0143u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0147u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0148u; break;
        case 0x0148u:
            vm->cpu.ip = 0x0148u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            st = pr_vm_call_far(vm, 0x014Eu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x014Eu:
            vm->cpu.ip = 0x014Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu))));
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0154u; break;
        case 0x0154u:
            vm->cpu.ip = 0x0154u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0159u; break;
        case 0x0159u:
            vm->cpu.ip = 0x0159u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x015Bu; break;
        case 0x015Bu:
            vm->cpu.ip = 0x015Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x015Du; break;
        case 0x015Du:
            vm->cpu.ip = 0x015Du;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x015Eu; break;
        case 0x015Eu:
            vm->cpu.ip = 0x015Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0161u; break;
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0165u; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0167u; break;
        case 0x0167u:
            vm->cpu.ip = 0x0167u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x016Au; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x016Bu; break;
        case 0x016Bu:
            vm->cpu.ip = 0x016Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCF9u));
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0170u; break;
        case 0x0170u:
            vm->cpu.ip = 0x0170u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0171u; break;
        case 0x0171u:
            vm->cpu.ip = 0x0171u;
            vm->cpu.di = (uint16_t)(0x0006u);
            pc = 0x0174u; break;
        case 0x0174u:
            vm->cpu.ip = 0x0174u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0175u; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0176u; break;
        case 0x0176u:
            vm->cpu.ip = 0x0176u;
            st = pr_vm_call_far(vm, 0x017Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x017Bu:
            vm->cpu.ip = 0x017Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF9u));
            pc = 0x017Fu; break;
        case 0x017Fu:
            vm->cpu.ip = 0x017Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0180u; break;
        case 0x0180u:
            vm->cpu.ip = 0x0180u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0185u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u)));
            pc = 0x0189u; break;
        case 0x0189u:
            vm->cpu.ip = 0x0189u;
            st = pr_vm_call_far(vm, 0x018Eu, 0x00BAu, 0x1073u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            st = pr_vm_call_far(vm, 0x0193u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0193u:
            vm->cpu.ip = 0x0193u;
            st = pr_vm_call_far(vm, 0x0198u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0198u:
            vm->cpu.ip = 0x0198u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x019Cu; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A0u))));
            pc = 0x01A1u; break;
        case 0x01A1u:
            vm->cpu.ip = 0x01A1u;
            pr_vm_cbw(vm);
            pc = 0x01A2u; break;
        case 0x01A2u:
            vm->cpu.ip = 0x01A2u;
            vm->cpu.dx = (uint16_t)(0x0011u);
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x01A7u; break;
        case 0x01A7u:
            vm->cpu.ip = 0x01A7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01A9u; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0F53u));
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01AFu; break;
        case 0x01AFu:
            vm->cpu.ip = 0x01AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x01B3u; break;
        case 0x01B3u:
            vm->cpu.ip = 0x01B3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x01B8u; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B9u; break;
        case 0x01B9u:
            vm->cpu.ip = 0x01B9u;
            st = pr_vm_call_far(vm, 0x01BEu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C1u; break;
        case 0x01C1u:
            vm->cpu.ip = 0x01C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x01C3u; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C4u; break;
        case 0x01C4u:
            vm->cpu.ip = 0x01C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x01C6u; break;
        case 0x01C6u:
            vm->cpu.ip = 0x01C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x01CBu; break;
        case 0x01CBu:
            vm->cpu.ip = 0x01CBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01CDu; break;
        case 0x01CDu:
            vm->cpu.ip = 0x01CDu;
            st = pr_vm_call_far(vm, 0x01D2u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x01D6u; break;
        case 0x01D6u:
            vm->cpu.ip = 0x01D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu))));
            pc = 0x01DAu; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            pr_vm_cbw(vm);
            pc = 0x01DBu; break;
        case 0x01DBu:
            vm->cpu.ip = 0x01DBu;
            vm->cpu.dx = (uint16_t)(0x001Bu);
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x01E0u; break;
        case 0x01E0u:
            vm->cpu.ip = 0x01E0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0D38u));
            pc = 0x01E6u; break;
        case 0x01E6u:
            vm->cpu.ip = 0x01E6u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x01E7u; break;
        case 0x01E7u:
            vm->cpu.ip = 0x01E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01E8u; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x01ECu; break;
        case 0x01ECu:
            vm->cpu.ip = 0x01ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01EEu; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F2u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            st = pr_vm_call_far(vm, 0x01F7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01F9u; break;
        case 0x01F9u:
            vm->cpu.ip = 0x01F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0200u; break;
        case 0x0200u:
            vm->cpu.ip = 0x0200u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0204u; break;
        case 0x0204u:
            vm->cpu.ip = 0x0204u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0205u; break;
        case 0x0205u:
            vm->cpu.ip = 0x0205u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            st = pr_vm_call_far(vm, 0x020Bu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            pc = 0x0214u; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0219u; break;
        case 0x0219u:
            vm->cpu.ip = 0x0219u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0232u : 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            vm->cpu.di = (uint16_t)(0x000Bu);
            pc = 0x021Eu; break;
        case 0x021Eu:
            vm->cpu.ip = 0x021Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x021Fu; break;
        case 0x021Fu:
            vm->cpu.ip = 0x021Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0224u; break;
        case 0x0224u:
            vm->cpu.ip = 0x0224u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x022Au; break;
        case 0x022Au:
            vm->cpu.ip = 0x022Au;
            st = pr_vm_call_far(vm, 0x022Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Fu:
            vm->cpu.ip = 0x022Fu;
            pc = 0x02B2u; break;
        case 0x0232u:
            vm->cpu.ip = 0x0232u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            pc = pr_cc_ne(&vm->cpu) ? 0x024Cu : 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            vm->cpu.di = (uint16_t)(0x0010u);
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x023Au; break;
        case 0x023Au:
            vm->cpu.ip = 0x023Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x023Fu; break;
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0241u; break;
        case 0x0241u:
            vm->cpu.ip = 0x0241u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0244u; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            st = pr_vm_call_far(vm, 0x024Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            pc = 0x02B2u; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0266u : 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            vm->cpu.di = (uint16_t)(0x0015u);
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0255u; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0259u; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x025Bu; break;
        case 0x025Bu:
            vm->cpu.ip = 0x025Bu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x025Fu; break;
        case 0x025Fu:
            vm->cpu.ip = 0x025Fu;
            st = pr_vm_call_far(vm, 0x0264u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            pc = 0x02B2u; break;
        case 0x0266u:
            vm->cpu.ip = 0x0266u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0280u : 0x026Au; break;
        case 0x026Au:
            vm->cpu.ip = 0x026Au;
            vm->cpu.di = (uint16_t)(0x001Au);
            pc = 0x026Du; break;
        case 0x026Du:
            vm->cpu.ip = 0x026Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x026Eu; break;
        case 0x026Eu:
            vm->cpu.ip = 0x026Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x026Fu; break;
        case 0x026Fu:
            vm->cpu.ip = 0x026Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0274u; break;
        case 0x0274u:
            vm->cpu.ip = 0x0274u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0275u; break;
        case 0x0275u:
            vm->cpu.ip = 0x0275u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0279u; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            st = pr_vm_call_far(vm, 0x027Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x027Eu:
            vm->cpu.ip = 0x027Eu;
            pc = 0x02B2u; break;
        case 0x0280u:
            vm->cpu.ip = 0x0280u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x0282u; break;
        case 0x0282u:
            vm->cpu.ip = 0x0282u;
            pc = pr_cc_ne(&vm->cpu) ? 0x029Au : 0x0284u; break;
        case 0x0284u:
            vm->cpu.ip = 0x0284u;
            vm->cpu.di = (uint16_t)(0x001Fu);
            pc = 0x0287u; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0288u; break;
        case 0x0288u:
            vm->cpu.ip = 0x0288u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0289u; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x028Du; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x028Eu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x028Fu; break;
        case 0x028Fu:
            vm->cpu.ip = 0x028Fu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0292u; break;
        case 0x0292u:
            vm->cpu.ip = 0x0292u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0293u; break;
        case 0x0293u:
            vm->cpu.ip = 0x0293u;
            st = pr_vm_call_far(vm, 0x0298u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            pc = 0x02B2u; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x029Cu; break;
        case 0x029Cu:
            vm->cpu.ip = 0x029Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x02B2u : 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            vm->cpu.di = (uint16_t)(0x0024u);
            pc = 0x02A1u; break;
        case 0x02A1u:
            vm->cpu.ip = 0x02A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02A2u; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02A3u; break;
        case 0x02A3u:
            vm->cpu.ip = 0x02A3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02A8u; break;
        case 0x02A8u:
            vm->cpu.ip = 0x02A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02A9u; break;
        case 0x02A9u:
            vm->cpu.ip = 0x02A9u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02ADu; break;
        case 0x02ADu:
            vm->cpu.ip = 0x02ADu;
            st = pr_vm_call_far(vm, 0x02B2u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x02B8u; break;
        case 0x02B8u:
            vm->cpu.ip = 0x02B8u;
            pr_vm_cbw(vm);
            pc = 0x02B9u; break;
        case 0x02B9u:
            vm->cpu.ip = 0x02B9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0007u));
            pc = 0x02BCu; break;
        case 0x02BCu:
            vm->cpu.ip = 0x02BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x02BFu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C0u; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x02C4u; break;
        case 0x02C4u:
            vm->cpu.ip = 0x02C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02C5u; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02C6u; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            st = pr_vm_call_far(vm, 0x02CBu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02D1u; break;
        case 0x02D1u:
            vm->cpu.ip = 0x02D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02D3u; break;
        case 0x02D3u:
            vm->cpu.ip = 0x02D3u;
            st = pr_vm_call_near(vm, 0x02D6u, 0x0901u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D6u:
            vm->cpu.ip = 0x02D6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            pc = pr_cc_e(&vm->cpu) ? 0x02DFu : 0x02DCu; break;
        case 0x02DCu:
            vm->cpu.ip = 0x02DCu;
            pc = 0x0211u; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02E0u; break;
        case 0x02E0u:
            vm->cpu.ip = 0x02E0u;
            st = pr_vm_call_near(vm, 0x02E3u, 0x050Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02E3u:
            vm->cpu.ip = 0x02E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02E5u; break;
        case 0x02E5u:
            vm->cpu.ip = 0x02E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02E6u; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x02E8u; break;
        case 0x02E8u:
            vm->cpu.ip = 0x02E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF3u));
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            vm->cpu.di = (uint16_t)(0x0029u);
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            st = pr_vm_call_far(vm, 0x02FCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            st = pr_vm_call_far(vm, 0x0301u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0301u:
            vm->cpu.ip = 0x0301u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u), (uint8_t)(0x00u));
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x00u));
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            pc = 0x0314u; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0317u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            pr_vm_cbw(vm);
            pc = 0x0318u; break;
        case 0x0318u:
            vm->cpu.ip = 0x0318u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x031Cu; break;
        case 0x031Cu:
            vm->cpu.ip = 0x031Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x031Eu; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0324u; break;
        case 0x0324u:
            vm->cpu.ip = 0x0324u;
            pc = pr_cc_le(&vm->cpu) ? 0x039Cu : 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0357u : 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF9u));
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0332u; break;
        case 0x0332u:
            vm->cpu.ip = 0x0332u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0333u; break;
        case 0x0333u:
            vm->cpu.ip = 0x0333u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0337u; break;
        case 0x0337u:
            vm->cpu.ip = 0x0337u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0339u; break;
        case 0x0339u:
            vm->cpu.ip = 0x0339u;
            st = pr_vm_call_far(vm, 0x033Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x033Eu:
            vm->cpu.ip = 0x033Eu;
            vm->cpu.di = (uint16_t)(0x002Fu);
            pc = 0x0341u; break;
        case 0x0341u:
            vm->cpu.ip = 0x0341u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0342u; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0343u; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            st = pr_vm_call_far(vm, 0x0348u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x034Eu; break;
        case 0x034Eu:
            vm->cpu.ip = 0x034Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0352u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            st = pr_vm_call_far(vm, 0x0357u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0357u:
            vm->cpu.ip = 0x0357u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCF9u));
            pc = 0x035Bu; break;
        case 0x035Bu:
            vm->cpu.ip = 0x035Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x035Cu; break;
        case 0x035Cu:
            vm->cpu.ip = 0x035Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0362u; break;
        case 0x0362u:
            vm->cpu.ip = 0x0362u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            st = pr_vm_call_far(vm, 0x0368u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF9u));
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0371u; break;
        case 0x0371u:
            vm->cpu.ip = 0x0371u;
            pr_vm_cbw(vm);
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x037Eu; break;
        case 0x037Eu:
            vm->cpu.ip = 0x037Eu;
            st = pr_vm_call_far(vm, 0x0383u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            st = pr_vm_call_far(vm, 0x0388u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0388u:
            vm->cpu.ip = 0x0388u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x038Cu; break;
        case 0x038Cu:
            vm->cpu.ip = 0x038Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0392u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            st = pr_vm_call_far(vm, 0x0397u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u), (uint8_t)(0x01u));
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x03A0u; break;
        case 0x03A0u:
            vm->cpu.ip = 0x03A0u;
            pc = pr_cc_e(&vm->cpu) ? 0x03A5u : 0x03A2u; break;
        case 0x03A2u:
            vm->cpu.ip = 0x03A2u;
            pc = 0x0311u; break;
        case 0x03A5u:
            vm->cpu.ip = 0x03A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x03A7u; break;
        case 0x03A7u:
            vm->cpu.ip = 0x03A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03ABu; break;
        case 0x03ABu:
            vm->cpu.ip = 0x03ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03AEu; break;
        case 0x03AEu:
            vm->cpu.ip = 0x03AEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x03B2u; break;
        case 0x03B2u:
            vm->cpu.ip = 0x03B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03B3u; break;
        case 0x03B3u:
            vm->cpu.ip = 0x03B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03B4u; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            st = pr_vm_call_far(vm, 0x03B9u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03B9u:
            vm->cpu.ip = 0x03B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x03BBu; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03BCu; break;
        case 0x03BCu:
            vm->cpu.ip = 0x03BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03BFu; break;
        case 0x03BFu:
            vm->cpu.ip = 0x03BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCF9u));
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            vm->cpu.di = (uint16_t)(0x0031u);
            pc = 0x03CBu; break;
        case 0x03CBu:
            vm->cpu.ip = 0x03CBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03CCu; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            st = pr_vm_call_far(vm, 0x03D2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF9u));
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03D7u; break;
        case 0x03D7u:
            vm->cpu.ip = 0x03D7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03D8u; break;
        case 0x03D8u:
            vm->cpu.ip = 0x03D8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x03DCu; break;
        case 0x03DCu:
            vm->cpu.ip = 0x03DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00AEu)));
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ACu)));
            pc = 0x03E6u; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            st = pr_vm_call_far(vm, 0x03EBu, 0x00BAu, 0x10ADu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            st = pr_vm_call_far(vm, 0x03F0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            st = pr_vm_call_far(vm, 0x03F5u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03F6u; break;
        case 0x03F6u:
            vm->cpu.ip = 0x03F6u;
            st = pr_vm_call_near(vm, 0x03F9u, 0x0608u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x14u));
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0401u; break;
        case 0x0401u:
            vm->cpu.ip = 0x0401u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x0406u; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0454u : 0x040Du; break;
        case 0x040Du:
            vm->cpu.ip = 0x040Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x040Fu; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0414u; break;
        case 0x0414u:
            vm->cpu.ip = 0x0414u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF2u));
            pc = 0x041Bu; break;
        case 0x041Bu:
            vm->cpu.ip = 0x041Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            vm->cpu.di = (uint16_t)(0x0036u);
            pc = 0x0420u; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            st = pr_vm_call_far(vm, 0x0427u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0427u:
            vm->cpu.ip = 0x0427u;
            st = pr_vm_call_far(vm, 0x042Cu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4718u)));
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0434u; break;
        case 0x0434u:
            vm->cpu.ip = 0x0434u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0438u; break;
        case 0x0438u:
            vm->cpu.ip = 0x0438u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu)));
            pc = 0x043Du; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x0442u; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0448u; break;
        case 0x0448u:
            vm->cpu.ip = 0x0448u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x044Eu; break;
        case 0x044Eu:
            vm->cpu.ip = 0x044Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Fu; break;
        case 0x044Fu:
            vm->cpu.ip = 0x044Fu;
            st = pr_vm_call_far(vm, 0x0454u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0454u:
            vm->cpu.ip = 0x0454u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D4u)));
            pc = 0x0460u; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D6u))));
            pc = 0x0465u; break;
        case 0x0465u:
            vm->cpu.ip = 0x0465u;
            pc = pr_cc_e(&vm->cpu) ? 0x04AEu : 0x0467u; break;
        case 0x0467u:
            vm->cpu.ip = 0x0467u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Au; break;
        case 0x046Au:
            vm->cpu.ip = 0x046Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF3u));
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0476u; break;
        case 0x0476u:
            vm->cpu.ip = 0x0476u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            vm->cpu.di = (uint16_t)(0x003Du);
            pc = 0x047Au; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x047Bu; break;
        case 0x047Bu:
            vm->cpu.ip = 0x047Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x047Cu; break;
        case 0x047Cu:
            vm->cpu.ip = 0x047Cu;
            st = pr_vm_call_far(vm, 0x0481u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0481u:
            vm->cpu.ip = 0x0481u;
            st = pr_vm_call_far(vm, 0x0486u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0486u:
            vm->cpu.ip = 0x0486u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4718u)));
            pc = 0x048Au; break;
        case 0x048Au:
            vm->cpu.ip = 0x048Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x048Eu; break;
        case 0x048Eu:
            vm->cpu.ip = 0x048Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x0492u; break;
        case 0x0492u:
            vm->cpu.ip = 0x0492u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D6u)));
            pc = 0x0497u; break;
        case 0x0497u:
            vm->cpu.ip = 0x0497u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D4u)));
            pc = 0x049Cu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A3u; break;
        case 0x04A3u:
            vm->cpu.ip = 0x04A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A6u; break;
        case 0x04A6u:
            vm->cpu.ip = 0x04A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A9u; break;
        case 0x04A9u:
            vm->cpu.ip = 0x04A9u;
            st = pr_vm_call_far(vm, 0x04AEu, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04AEu:
            vm->cpu.ip = 0x04AEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04B3u; break;
        case 0x04B3u:
            vm->cpu.ip = 0x04B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B4u; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x04B7u; break;
        case 0x04B7u:
            vm->cpu.ip = 0x04B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B8u; break;
        case 0x04B8u:
            vm->cpu.ip = 0x04B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x04BAu; break;
        case 0x04BAu:
            vm->cpu.ip = 0x04BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF2u));
            pc = 0x04BFu; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04C0u; break;
        case 0x04C0u:
            vm->cpu.ip = 0x04C0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            vm->cpu.di = (uint16_t)(0x0043u);
            pc = 0x04C4u; break;
        case 0x04C4u:
            vm->cpu.ip = 0x04C4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C6u; break;
        case 0x04C6u:
            vm->cpu.ip = 0x04C6u;
            st = pr_vm_call_far(vm, 0x04CBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            st = pr_vm_call_far(vm, 0x04D0u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04D0u:
            vm->cpu.ip = 0x04D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x04D2u; break;
        case 0x04D2u:
            vm->cpu.ip = 0x04D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D7u; break;
        case 0x04D7u:
            vm->cpu.ip = 0x04D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04DAu; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x04DEu; break;
        case 0x04DEu:
            vm->cpu.ip = 0x04DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu))));
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pr_vm_cbw(vm);
            pc = 0x04E4u; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            vm->cpu.dx = (uint16_t)(0x000Du);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04EBu; break;
        case 0x04EBu:
            vm->cpu.ip = 0x04EBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x1047u));
            pc = 0x04EFu; break;
        case 0x04EFu:
            vm->cpu.ip = 0x04EFu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04F1u; break;
        case 0x04F1u:
            vm->cpu.ip = 0x04F1u;
            st = pr_vm_call_far(vm, 0x04F6u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            pc = pr_cc_e(&vm->cpu) ? 0x0509u : 0x04FDu; break;
        case 0x04FDu:
            vm->cpu.ip = 0x04FDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x5376u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0502u; break;
        case 0x0502u:
            vm->cpu.ip = 0x0502u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0509u : 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            st = pr_vm_call_far(vm, 0x0509u, 0x03D0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x050Bu; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x050Cu; break;
        case 0x050Cu:
            vm->cpu.ip = 0x050Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_004a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0077_004a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
