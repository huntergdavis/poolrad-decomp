#include "poolrad/batch16b_vm.h"

/* OVL_005E_1884: canonical_seg=0x005E entry=0x1884 reachable_end=0x1B1E (666 code B, 666 bound B) */
pr_vm_status pr_vm_body_ovl_005e_1884(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1884u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1884u:
            vm->cpu.ip = 0x1884u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1885u; break;
        case 0x1885u:
            vm->cpu.ip = 0x1885u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1887u; break;
        case 0x1887u:
            vm->cpu.ip = 0x1887u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x188Au; break;
        case 0x188Au:
            vm->cpu.ip = 0x188Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x188Du; break;
        case 0x188Du:
            vm->cpu.ip = 0x188Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1892u; break;
        case 0x1892u:
            vm->cpu.ip = 0x1892u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x1897u; break;
        case 0x1897u:
            vm->cpu.ip = 0x1897u;
            pc = pr_cc_ae(&vm->cpu) ? 0x18EAu : 0x1899u; break;
        case 0x1899u:
            vm->cpu.ip = 0x1899u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x189Du; break;
        case 0x189Du:
            vm->cpu.ip = 0x189Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x18EAu : 0x189Fu; break;
        case 0x189Fu:
            vm->cpu.ip = 0x189Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x18A2u; break;
        case 0x18A2u:
            vm->cpu.ip = 0x18A2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x18A5u; break;
        case 0x18A5u:
            vm->cpu.ip = 0x18A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x18A8u; break;
        case 0x18A8u:
            vm->cpu.ip = 0x18A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x18ABu; break;
        case 0x18ABu:
            vm->cpu.ip = 0x18ABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x18ACu; break;
        case 0x18ACu:
            vm->cpu.ip = 0x18ACu;
            st = pr_vm_call_near(vm, 0x18AFu, 0x263Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18AFu:
            vm->cpu.ip = 0x18AFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x18B2u; break;
        case 0x18B2u:
            vm->cpu.ip = 0x18B2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x18B5u; break;
        case 0x18B5u:
            vm->cpu.ip = 0x18B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x18B8u; break;
        case 0x18B8u:
            vm->cpu.ip = 0x18B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x18BAu; break;
        case 0x18BAu:
            vm->cpu.ip = 0x18BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18BBu; break;
        case 0x18BBu:
            vm->cpu.ip = 0x18BBu;
            st = pr_vm_call_far(vm, 0x18C0u, 0x03E0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18C0u:
            vm->cpu.ip = 0x18C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x18C2u; break;
        case 0x18C2u:
            vm->cpu.ip = 0x18C2u;
            pc = pr_cc_e(&vm->cpu) ? 0x18DBu : 0x18C4u; break;
        case 0x18C4u:
            vm->cpu.ip = 0x18C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x18C7u; break;
        case 0x18C7u:
            vm->cpu.ip = 0x18C7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x18CAu; break;
        case 0x18CAu:
            vm->cpu.ip = 0x18CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x18CDu; break;
        case 0x18CDu:
            vm->cpu.ip = 0x18CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18CEu; break;
        case 0x18CEu:
            vm->cpu.ip = 0x18CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x18D0u; break;
        case 0x18D0u:
            vm->cpu.ip = 0x18D0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18D1u; break;
        case 0x18D1u:
            vm->cpu.ip = 0x18D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x18D3u; break;
        case 0x18D3u:
            vm->cpu.ip = 0x18D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18D4u; break;
        case 0x18D4u:
            vm->cpu.ip = 0x18D4u;
            st = pr_vm_call_far(vm, 0x18D9u, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18D9u:
            vm->cpu.ip = 0x18D9u;
            pc = 0x18EAu; break;
        case 0x18DBu:
            vm->cpu.ip = 0x18DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x18DEu; break;
        case 0x18DEu:
            vm->cpu.ip = 0x18DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x18E1u; break;
        case 0x18E1u:
            vm->cpu.ip = 0x18E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x18E6u; break;
        case 0x18E6u:
            vm->cpu.ip = 0x18E6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x18EAu; break;
        case 0x18EAu:
            vm->cpu.ip = 0x18EAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x18EDu; break;
        case 0x18EDu:
            vm->cpu.ip = 0x18EDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x18F0u; break;
        case 0x18F0u:
            vm->cpu.ip = 0x18F0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x18F3u; break;
        case 0x18F3u:
            vm->cpu.ip = 0x18F3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x18F6u; break;
        case 0x18F6u:
            vm->cpu.ip = 0x18F6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x18F7u; break;
        case 0x18F7u:
            vm->cpu.ip = 0x18F7u;
            st = pr_vm_call_near(vm, 0x18FAu, 0x263Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18FAu:
            vm->cpu.ip = 0x18FAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x18FDu; break;
        case 0x18FDu:
            vm->cpu.ip = 0x18FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1900u; break;
        case 0x1900u:
            vm->cpu.ip = 0x1900u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1903u; break;
        case 0x1903u:
            vm->cpu.ip = 0x1903u;
            st = pr_vm_call_far(vm, 0x1908u, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1908u:
            vm->cpu.ip = 0x1908u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x190Bu; break;
        case 0x190Bu:
            vm->cpu.ip = 0x190Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x190Eu; break;
        case 0x190Eu:
            vm->cpu.ip = 0x190Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x1911u; break;
        case 0x1911u:
            vm->cpu.ip = 0x1911u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1912u; break;
        case 0x1912u:
            vm->cpu.ip = 0x1912u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1914u; break;
        case 0x1914u:
            vm->cpu.ip = 0x1914u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1915u; break;
        case 0x1915u:
            vm->cpu.ip = 0x1915u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1917u; break;
        case 0x1917u:
            vm->cpu.ip = 0x1917u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1918u; break;
        case 0x1918u:
            vm->cpu.ip = 0x1918u;
            st = pr_vm_call_far(vm, 0x191Du, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x191Du:
            vm->cpu.ip = 0x191Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1920u; break;
        case 0x1920u:
            vm->cpu.ip = 0x1920u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x1923u; break;
        case 0x1923u:
            vm->cpu.ip = 0x1923u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1926u; break;
        case 0x1926u:
            vm->cpu.ip = 0x1926u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x192Bu; break;
        case 0x192Bu:
            vm->cpu.ip = 0x192Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x192Fu; break;
        case 0x192Fu:
            vm->cpu.ip = 0x192Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1933u; break;
        case 0x1933u:
            vm->cpu.ip = 0x1933u;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x1936u; break;
        case 0x1936u:
            vm->cpu.ip = 0x1936u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1937u; break;
        case 0x1937u:
            vm->cpu.ip = 0x1937u;
            st = pr_vm_call_far(vm, 0x193Cu, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x193Cu:
            vm->cpu.ip = 0x193Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x193Fu; break;
        case 0x193Fu:
            vm->cpu.ip = 0x193Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x1942u; break;
        case 0x1942u:
            vm->cpu.ip = 0x1942u;
            pc = pr_cc_e(&vm->cpu) ? 0x195Au : 0x1944u; break;
        case 0x1944u:
            vm->cpu.ip = 0x1944u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1947u; break;
        case 0x1947u:
            vm->cpu.ip = 0x1947u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x194Au; break;
        case 0x194Au:
            vm->cpu.ip = 0x194Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x194Du; break;
        case 0x194Du:
            vm->cpu.ip = 0x194Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1950u; break;
        case 0x1950u:
            vm->cpu.ip = 0x1950u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1953u; break;
        case 0x1953u:
            vm->cpu.ip = 0x1953u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1956u; break;
        case 0x1956u:
            vm->cpu.ip = 0x1956u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1957u; break;
        case 0x1957u:
            vm->cpu.ip = 0x1957u;
            st = pr_vm_call_near(vm, 0x195Au, 0x26B0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x195Au:
            vm->cpu.ip = 0x195Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x195Du; break;
        case 0x195Du:
            vm->cpu.ip = 0x195Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x1962u; break;
        case 0x1962u:
            vm->cpu.ip = 0x1962u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Fu); }
            pc = 0x1967u; break;
        case 0x1967u:
            vm->cpu.ip = 0x1967u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1986u : 0x1969u; break;
        case 0x1969u:
            vm->cpu.ip = 0x1969u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x196Cu; break;
        case 0x196Cu:
            vm->cpu.ip = 0x196Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x196Fu; break;
        case 0x196Fu:
            vm->cpu.ip = 0x196Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x1972u; break;
        case 0x1972u:
            vm->cpu.ip = 0x1972u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1975u; break;
        case 0x1975u:
            vm->cpu.ip = 0x1975u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1978u; break;
        case 0x1978u:
            vm->cpu.ip = 0x1978u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu)));
            pc = 0x197Du; break;
        case 0x197Du:
            vm->cpu.ip = 0x197Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x1982u; break;
        case 0x1982u:
            vm->cpu.ip = 0x1982u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1983u; break;
        case 0x1983u:
            vm->cpu.ip = 0x1983u;
            st = pr_vm_call_near(vm, 0x1986u, 0x26B0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1986u:
            vm->cpu.ip = 0x1986u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1989u; break;
        case 0x1989u:
            vm->cpu.ip = 0x1989u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x198Du; break;
        case 0x198Du:
            vm->cpu.ip = 0x198Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1990u; break;
        case 0x1990u:
            vm->cpu.ip = 0x1990u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0113u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1996u; break;
        case 0x1996u:
            vm->cpu.ip = 0x1996u;
            pc = pr_cc_a(&vm->cpu) ? 0x19A6u : 0x1998u; break;
        case 0x1998u:
            vm->cpu.ip = 0x1998u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x199Bu; break;
        case 0x199Bu:
            vm->cpu.ip = 0x199Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0114u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x19A1u; break;
        case 0x19A1u:
            vm->cpu.ip = 0x19A1u;
            pc = pr_cc_a(&vm->cpu) ? 0x19A6u : 0x19A3u; break;
        case 0x19A3u:
            vm->cpu.ip = 0x19A3u;
            pc = 0x1AB0u; break;
        case 0x19A6u:
            vm->cpu.ip = 0x19A6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x19A9u; break;
        case 0x19A9u:
            vm->cpu.ip = 0x19A9u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x19ADu; break;
        case 0x19ADu:
            vm->cpu.ip = 0x19ADu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x19B0u; break;
        case 0x19B0u:
            vm->cpu.ip = 0x19B0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x19B3u; break;
        case 0x19B3u:
            vm->cpu.ip = 0x19B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x19B6u; break;
        case 0x19B6u:
            vm->cpu.ip = 0x19B6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x19B9u; break;
        case 0x19B9u:
            vm->cpu.ip = 0x19B9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x19BCu; break;
        case 0x19BCu:
            vm->cpu.ip = 0x19BCu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x19C0u; break;
        case 0x19C0u:
            vm->cpu.ip = 0x19C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x19C3u; break;
        case 0x19C3u:
            vm->cpu.ip = 0x19C3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x19C6u; break;
        case 0x19C6u:
            vm->cpu.ip = 0x19C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x19C9u; break;
        case 0x19C9u:
            vm->cpu.ip = 0x19C9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x19CCu; break;
        case 0x19CCu:
            vm->cpu.ip = 0x19CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x19CFu; break;
        case 0x19CFu:
            vm->cpu.ip = 0x19CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D0u; break;
        case 0x19D0u:
            vm->cpu.ip = 0x19D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x19D3u; break;
        case 0x19D3u:
            vm->cpu.ip = 0x19D3u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x19D4u; break;
        case 0x19D4u:
            vm->cpu.ip = 0x19D4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19D5u; break;
        case 0x19D5u:
            vm->cpu.ip = 0x19D5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            st = pr_vm_call_near(vm, 0x19D9u, 0x1406u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19D9u:
            vm->cpu.ip = 0x19D9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x19DCu; break;
        case 0x19DCu:
            vm->cpu.ip = 0x19DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x19DFu; break;
        case 0x19DFu:
            vm->cpu.ip = 0x19DFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x19E4u : 0x19E1u; break;
        case 0x19E1u:
            vm->cpu.ip = 0x19E1u;
            pc = 0x1A98u; break;
        case 0x19E4u:
            vm->cpu.ip = 0x19E4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x19E7u; break;
        case 0x19E7u:
            vm->cpu.ip = 0x19E7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x19ECu; break;
        case 0x19ECu:
            vm->cpu.ip = 0x19ECu;
            pc = pr_cc_be(&vm->cpu) ? 0x19F8u : 0x19EEu; break;
        case 0x19EEu:
            vm->cpu.ip = 0x19EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6E2Du))));
            pc = 0x19F1u; break;
        case 0x19F1u:
            vm->cpu.ip = 0x19F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x19F4u; break;
        case 0x19F4u:
            vm->cpu.ip = 0x19F4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x19F8u; break;
        case 0x19F8u:
            vm->cpu.ip = 0x19F8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x19FBu; break;
        case 0x19FBu:
            vm->cpu.ip = 0x19FBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1A00u; break;
        case 0x1A00u:
            vm->cpu.ip = 0x1A00u;
            pc = pr_cc_e(&vm->cpu) ? 0x1A05u : 0x1A02u; break;
        case 0x1A02u:
            vm->cpu.ip = 0x1A02u;
            pc = 0x1A98u; break;
        case 0x1A05u:
            vm->cpu.ip = 0x1A05u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1A08u; break;
        case 0x1A08u:
            vm->cpu.ip = 0x1A08u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1A0Bu; break;
        case 0x1A0Bu:
            vm->cpu.ip = 0x1A0Bu;
            st = pr_vm_call_far(vm, 0x1A10u, 0x00BAu, 0x2E46u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A10u:
            vm->cpu.ip = 0x1A10u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1A12u; break;
        case 0x1A12u:
            vm->cpu.ip = 0x1A12u;
            pc = pr_cc_e(&vm->cpu) ? 0x1A87u : 0x1A14u; break;
        case 0x1A14u:
            vm->cpu.ip = 0x1A14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1A17u; break;
        case 0x1A17u:
            vm->cpu.ip = 0x1A17u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x89u); }
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x1A87u : 0x1A1Eu; break;
        case 0x1A1Eu:
            vm->cpu.ip = 0x1A1Eu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1A21u; break;
        case 0x1A21u:
            vm->cpu.ip = 0x1A21u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A22u; break;
        case 0x1A22u:
            vm->cpu.ip = 0x1A22u;
            st = pr_vm_call_far(vm, 0x1A27u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A27u:
            vm->cpu.ip = 0x1A27u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1A2Au; break;
        case 0x1A2Au:
            vm->cpu.ip = 0x1A2Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1A2Du; break;
        case 0x1A2Du:
            vm->cpu.ip = 0x1A2Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1A30u; break;
        case 0x1A30u:
            vm->cpu.ip = 0x1A30u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1A31u; break;
        case 0x1A31u:
            vm->cpu.ip = 0x1A31u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A32u; break;
        case 0x1A32u:
            vm->cpu.ip = 0x1A32u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1A35u; break;
        case 0x1A35u:
            vm->cpu.ip = 0x1A35u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1A36u; break;
        case 0x1A36u:
            vm->cpu.ip = 0x1A36u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A37u; break;
        case 0x1A37u:
            vm->cpu.ip = 0x1A37u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1A3Au; break;
        case 0x1A3Au:
            vm->cpu.ip = 0x1A3Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A3Bu; break;
        case 0x1A3Bu:
            vm->cpu.ip = 0x1A3Bu;
            st = pr_vm_call_far(vm, 0x1A40u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A40u:
            vm->cpu.ip = 0x1A40u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1A43u; break;
        case 0x1A43u:
            vm->cpu.ip = 0x1A43u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x1A47u; break;
        case 0x1A47u:
            vm->cpu.ip = 0x1A47u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1A4Au; break;
        case 0x1A4Au:
            vm->cpu.ip = 0x1A4Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1A4Eu; break;
        case 0x1A4Eu:
            vm->cpu.ip = 0x1A4Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1A52u; break;
        case 0x1A52u:
            vm->cpu.ip = 0x1A52u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1A55u; break;
        case 0x1A55u:
            vm->cpu.ip = 0x1A55u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1A58u; break;
        case 0x1A58u:
            vm->cpu.ip = 0x1A58u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A5Bu; break;
        case 0x1A5Bu:
            vm->cpu.ip = 0x1A5Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.dx));
            pc = 0x1A5Fu; break;
        case 0x1A5Fu:
            vm->cpu.ip = 0x1A5Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1A62u; break;
        case 0x1A62u:
            vm->cpu.ip = 0x1A62u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x00u));
            pc = 0x1A67u; break;
        case 0x1A67u:
            vm->cpu.ip = 0x1A67u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1A6Au; break;
        case 0x1A6Au:
            vm->cpu.ip = 0x1A6Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1A6Du; break;
        case 0x1A6Du:
            vm->cpu.ip = 0x1A6Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1A70u; break;
        case 0x1A70u:
            vm->cpu.ip = 0x1A70u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1A73u; break;
        case 0x1A73u:
            vm->cpu.ip = 0x1A73u;
            st = pr_vm_call_far(vm, 0x1A78u, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A78u:
            vm->cpu.ip = 0x1A78u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1A7Bu; break;
        case 0x1A7Bu:
            vm->cpu.ip = 0x1A7Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1A7Eu; break;
        case 0x1A7Eu:
            vm->cpu.ip = 0x1A7Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D9Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1A81u; break;
        case 0x1A81u:
            vm->cpu.ip = 0x1A81u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D9Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1A85u; break;
        case 0x1A85u:
            vm->cpu.ip = 0x1A85u;
            pc = 0x1A98u; break;
        case 0x1A87u:
            vm->cpu.ip = 0x1A87u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1A8Au; break;
        case 0x1A8Au:
            vm->cpu.ip = 0x1A8Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1A8Du; break;
        case 0x1A8Du:
            vm->cpu.ip = 0x1A8Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1A90u; break;
        case 0x1A90u:
            vm->cpu.ip = 0x1A90u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1A93u; break;
        case 0x1A93u:
            vm->cpu.ip = 0x1A93u;
            st = pr_vm_call_far(vm, 0x1A98u, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A98u:
            vm->cpu.ip = 0x1A98u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1A9Bu; break;
        case 0x1A9Bu:
            vm->cpu.ip = 0x1A9Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1A9Eu; break;
        case 0x1A9Eu:
            vm->cpu.ip = 0x1A9Eu;
            st = pr_vm_call_far(vm, 0x1AA3u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AA3u:
            vm->cpu.ip = 0x1AA3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1AA6u; break;
        case 0x1AA6u:
            vm->cpu.ip = 0x1AA6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1AA9u; break;
        case 0x1AA9u:
            vm->cpu.ip = 0x1AA9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AACu; break;
        case 0x1AACu:
            vm->cpu.ip = 0x1AACu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1AB0u; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1AB3u; break;
        case 0x1AB3u:
            vm->cpu.ip = 0x1AB3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1AB7u; break;
        case 0x1AB7u:
            vm->cpu.ip = 0x1AB7u;
            pc = pr_cc_e(&vm->cpu) ? 0x1ACAu : 0x1AB9u; break;
        case 0x1AB9u:
            vm->cpu.ip = 0x1AB9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1ABCu; break;
        case 0x1ABCu:
            vm->cpu.ip = 0x1ABCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1ABFu; break;
        case 0x1ABFu:
            vm->cpu.ip = 0x1ABFu;
            st = pr_vm_call_far(vm, 0x1AC4u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AC4u:
            vm->cpu.ip = 0x1AC4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1AC7u; break;
        case 0x1AC7u:
            vm->cpu.ip = 0x1AC7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1ACAu; break;
        case 0x1ACAu:
            vm->cpu.ip = 0x1ACAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1ACDu; break;
        case 0x1ACDu:
            vm->cpu.ip = 0x1ACDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1AD0u; break;
        case 0x1AD0u:
            vm->cpu.ip = 0x1AD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1AD2u; break;
        case 0x1AD2u:
            vm->cpu.ip = 0x1AD2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AD3u; break;
        case 0x1AD3u:
            vm->cpu.ip = 0x1AD3u;
            st = pr_vm_call_far(vm, 0x1AD8u, 0x03E0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AD8u:
            vm->cpu.ip = 0x1AD8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1ADAu; break;
        case 0x1ADAu:
            vm->cpu.ip = 0x1ADAu;
            pc = pr_cc_e(&vm->cpu) ? 0x1B18u : 0x1ADCu; break;
        case 0x1ADCu:
            vm->cpu.ip = 0x1ADCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1ADFu; break;
        case 0x1ADFu:
            vm->cpu.ip = 0x1ADFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1AE2u; break;
        case 0x1AE2u:
            vm->cpu.ip = 0x1AE2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1AEAu; break;
        case 0x1AEAu:
            vm->cpu.ip = 0x1AEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x1AEEu; break;
        case 0x1AEEu:
            vm->cpu.ip = 0x1AEEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AEFu; break;
        case 0x1AEFu:
            vm->cpu.ip = 0x1AEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1AF1u; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AF2u; break;
        case 0x1AF2u:
            vm->cpu.ip = 0x1AF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1AF4u; break;
        case 0x1AF4u:
            vm->cpu.ip = 0x1AF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AF5u; break;
        case 0x1AF5u:
            vm->cpu.ip = 0x1AF5u;
            st = pr_vm_call_far(vm, 0x1AFAu, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1AFDu; break;
        case 0x1AFDu:
            vm->cpu.ip = 0x1AFDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1B00u; break;
        case 0x1B00u:
            vm->cpu.ip = 0x1B00u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1B03u; break;
        case 0x1B03u:
            vm->cpu.ip = 0x1B03u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1B08u; break;
        case 0x1B08u:
            vm->cpu.ip = 0x1B08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x1B0Cu; break;
        case 0x1B0Cu:
            vm->cpu.ip = 0x1B0Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B0Du; break;
        case 0x1B0Du:
            vm->cpu.ip = 0x1B0Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B0Fu; break;
        case 0x1B0Fu:
            vm->cpu.ip = 0x1B0Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B10u; break;
        case 0x1B10u:
            vm->cpu.ip = 0x1B10u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B12u; break;
        case 0x1B12u:
            vm->cpu.ip = 0x1B12u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B13u; break;
        case 0x1B13u:
            vm->cpu.ip = 0x1B13u;
            st = pr_vm_call_far(vm, 0x1B18u, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B18u:
            vm->cpu.ip = 0x1B18u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1B1Au; break;
        case 0x1B1Au:
            vm->cpu.ip = 0x1B1Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1B1Bu; break;
        case 0x1B1Bu:
            vm->cpu.ip = 0x1B1Bu;
            pr_vm_retf(vm, 0x0012u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_1884(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_1884(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
