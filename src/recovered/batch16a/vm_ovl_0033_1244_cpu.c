#include "poolrad/batch16a_vm.h"

/* OVL_0033_1244: canonical_seg=0x0033 entry=0x1244 reachable_end=0x12E1 (157 code B, 157 bound B) */
pr_vm_status pr_vm_body_ovl_0033_1244(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1244u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1245u; break;
        case 0x1245u:
            vm->cpu.ip = 0x1245u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1247u; break;
        case 0x1247u:
            vm->cpu.ip = 0x1247u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x124Au; break;
        case 0x124Au:
            vm->cpu.ip = 0x124Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x124Fu; break;
        case 0x124Fu:
            vm->cpu.ip = 0x124Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x126Du : 0x1251u; break;
        case 0x1251u:
            vm->cpu.ip = 0x1251u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x1254u; break;
        case 0x1254u:
            vm->cpu.ip = 0x1254u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1255u; break;
        case 0x1255u:
            vm->cpu.ip = 0x1255u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1256u; break;
        case 0x1256u:
            vm->cpu.ip = 0x1256u;
            vm->cpu.di = (uint16_t)(0x122Cu);
            pc = 0x1259u; break;
        case 0x1259u:
            vm->cpu.ip = 0x1259u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x125Au; break;
        case 0x125Au:
            vm->cpu.ip = 0x125Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x125Bu; break;
        case 0x125Bu:
            vm->cpu.ip = 0x125Bu;
            st = pr_vm_call_far(vm, 0x1260u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1260u:
            vm->cpu.ip = 0x1260u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1262u; break;
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1263u; break;
        case 0x1263u:
            vm->cpu.ip = 0x1263u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x1265u; break;
        case 0x1265u:
            vm->cpu.ip = 0x1265u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            st = pr_vm_call_far(vm, 0x126Bu, 0x03E9u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x126Bu:
            vm->cpu.ip = 0x126Bu;
            pc = 0x1287u; break;
        case 0x126Du:
            vm->cpu.ip = 0x126Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x1270u; break;
        case 0x1270u:
            vm->cpu.ip = 0x1270u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1271u; break;
        case 0x1271u:
            vm->cpu.ip = 0x1271u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1272u; break;
        case 0x1272u:
            vm->cpu.ip = 0x1272u;
            vm->cpu.di = (uint16_t)(0x1234u);
            pc = 0x1275u; break;
        case 0x1275u:
            vm->cpu.ip = 0x1275u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1276u; break;
        case 0x1276u:
            vm->cpu.ip = 0x1276u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1277u; break;
        case 0x1277u:
            vm->cpu.ip = 0x1277u;
            st = pr_vm_call_far(vm, 0x127Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x127Cu:
            vm->cpu.ip = 0x127Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x127Eu; break;
        case 0x127Eu:
            vm->cpu.ip = 0x127Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x127Fu; break;
        case 0x127Fu:
            vm->cpu.ip = 0x127Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x1281u; break;
        case 0x1281u:
            vm->cpu.ip = 0x1281u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1282u; break;
        case 0x1282u:
            vm->cpu.ip = 0x1282u;
            st = pr_vm_call_far(vm, 0x1287u, 0x03E9u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1287u:
            vm->cpu.ip = 0x1287u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x128Au; break;
        case 0x128Au:
            vm->cpu.ip = 0x128Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x128Bu; break;
        case 0x128Bu:
            vm->cpu.ip = 0x128Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x128Cu; break;
        case 0x128Cu:
            vm->cpu.ip = 0x128Cu;
            vm->cpu.di = (uint16_t)(0x123Cu);
            pc = 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1290u; break;
        case 0x1290u:
            vm->cpu.ip = 0x1290u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1291u; break;
        case 0x1291u:
            vm->cpu.ip = 0x1291u;
            st = pr_vm_call_far(vm, 0x1296u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1296u:
            vm->cpu.ip = 0x1296u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x22u));
            pc = 0x1298u; break;
        case 0x1298u:
            vm->cpu.ip = 0x1298u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1299u; break;
        case 0x1299u:
            vm->cpu.ip = 0x1299u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x129Bu; break;
        case 0x129Bu:
            vm->cpu.ip = 0x129Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x129Cu; break;
        case 0x129Cu:
            vm->cpu.ip = 0x129Cu;
            st = pr_vm_call_far(vm, 0x12A1u, 0x03E9u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12A1u:
            vm->cpu.ip = 0x12A1u;
            vm->cpu.ax = (uint16_t)(0x04E9u);
            pc = 0x12A4u; break;
        case 0x12A4u:
            vm->cpu.ip = 0x12A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12A5u; break;
        case 0x12A5u:
            vm->cpu.ip = 0x12A5u;
            st = pr_vm_call_far(vm, 0x12AAu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12AAu:
            vm->cpu.ip = 0x12AAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6716u), (uint16_t)(vm->cpu.ax));
            pc = 0x12ADu; break;
        case 0x12ADu:
            vm->cpu.ip = 0x12ADu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6718u), (uint16_t)(vm->cpu.dx));
            pc = 0x12B1u; break;
        case 0x12B1u:
            vm->cpu.ip = 0x12B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x12B5u; break;
        case 0x12B5u:
            vm->cpu.ip = 0x12B5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x12BAu; break;
        case 0x12BAu:
            vm->cpu.ip = 0x12BAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x12BEu; break;
        case 0x12BEu:
            vm->cpu.ip = 0x12BEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(0x01u));
            pc = 0x12C3u; break;
        case 0x12C3u:
            vm->cpu.ip = 0x12C3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x12C7u; break;
        case 0x12C7u:
            vm->cpu.ip = 0x12C7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x12CCu; break;
        case 0x12CCu:
            vm->cpu.ip = 0x12CCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x12D1u; break;
        case 0x12D1u:
            vm->cpu.ip = 0x12D1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12D9u : 0x12D3u; break;
        case 0x12D3u:
            vm->cpu.ip = 0x12D3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12D4u; break;
        case 0x12D4u:
            vm->cpu.ip = 0x12D4u;
            st = pr_vm_call_near(vm, 0x12D7u, 0x0810u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12D7u:
            vm->cpu.ip = 0x12D7u;
            pc = 0x12DDu; break;
        case 0x12D9u:
            vm->cpu.ip = 0x12D9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12DAu; break;
        case 0x12DAu:
            vm->cpu.ip = 0x12DAu;
            st = pr_vm_call_near(vm, 0x12DDu, 0x11B4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12DDu:
            vm->cpu.ip = 0x12DDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x12DFu; break;
        case 0x12DFu:
            vm->cpu.ip = 0x12DFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x12E0u; break;
        case 0x12E0u:
            vm->cpu.ip = 0x12E0u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0033_1244(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0033u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0033_1244(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
