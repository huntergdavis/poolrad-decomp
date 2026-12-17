#include "poolrad/batch16b_vm.h"

/* OVL_0038_23EC: canonical_seg=0x0038 entry=0x23EC reachable_end=0x2490 (164 code B, 164 bound B) */
pr_vm_status pr_vm_body_ovl_0038_23ec(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x23ECu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x23ECu:
            vm->cpu.ip = 0x23ECu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x23EDu; break;
        case 0x23EDu:
            vm->cpu.ip = 0x23EDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x23EFu; break;
        case 0x23EFu:
            vm->cpu.ip = 0x23EFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x23F2u; break;
        case 0x23F2u:
            vm->cpu.ip = 0x23F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x23F5u; break;
        case 0x23F5u:
            vm->cpu.ip = 0x23F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x23FAu; break;
        case 0x23FAu:
            vm->cpu.ip = 0x23FAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x23FEu; break;
        case 0x23FEu:
            vm->cpu.ip = 0x23FEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x2402u; break;
        case 0x2402u:
            vm->cpu.ip = 0x2402u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x2405u; break;
        case 0x2405u:
            vm->cpu.ip = 0x2405u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x2409u; break;
        case 0x2409u:
            vm->cpu.ip = 0x2409u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x240Du; break;
        case 0x240Du:
            vm->cpu.ip = 0x240Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2411u; break;
        case 0x2411u:
            vm->cpu.ip = 0x2411u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x2413u; break;
        case 0x2413u:
            vm->cpu.ip = 0x2413u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2414u; break;
        case 0x2414u:
            vm->cpu.ip = 0x2414u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x2417u; break;
        case 0x2417u:
            vm->cpu.ip = 0x2417u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2418u; break;
        case 0x2418u:
            vm->cpu.ip = 0x2418u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2419u; break;
        case 0x2419u:
            vm->cpu.ip = 0x2419u;
            st = pr_vm_call_far(vm, 0x241Eu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x241Eu:
            vm->cpu.ip = 0x241Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2420u; break;
        case 0x2420u:
            vm->cpu.ip = 0x2420u;
            pc = pr_cc_ne(&vm->cpu) ? 0x248Au : 0x2422u; break;
        case 0x2422u:
            vm->cpu.ip = 0x2422u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x2426u; break;
        case 0x2426u:
            vm->cpu.ip = 0x2426u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x242Au; break;
        case 0x242Au:
            vm->cpu.ip = 0x242Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x242Cu; break;
        case 0x242Cu:
            vm->cpu.ip = 0x242Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x242Du; break;
        case 0x242Du:
            vm->cpu.ip = 0x242Du;
            vm->cpu.ax = (uint16_t)(0x3840u);
            pc = 0x2430u; break;
        case 0x2430u:
            vm->cpu.ip = 0x2430u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2431u; break;
        case 0x2431u:
            vm->cpu.ip = 0x2431u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x2433u; break;
        case 0x2433u:
            vm->cpu.ip = 0x2433u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2434u; break;
        case 0x2434u:
            vm->cpu.ip = 0x2434u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2436u; break;
        case 0x2436u:
            vm->cpu.ip = 0x2436u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2437u; break;
        case 0x2437u:
            vm->cpu.ip = 0x2437u;
            st = pr_vm_call_far(vm, 0x243Cu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x243Cu:
            vm->cpu.ip = 0x243Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x2440u; break;
        case 0x2440u:
            vm->cpu.ip = 0x2440u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2444u; break;
        case 0x2444u:
            vm->cpu.ip = 0x2444u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x39u));
            pc = 0x2446u; break;
        case 0x2446u:
            vm->cpu.ip = 0x2446u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2447u; break;
        case 0x2447u:
            vm->cpu.ip = 0x2447u;
            vm->cpu.ax = (uint16_t)(0xA8C0u);
            pc = 0x244Au; break;
        case 0x244Au:
            vm->cpu.ip = 0x244Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x244Bu; break;
        case 0x244Bu:
            vm->cpu.ip = 0x244Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x244Du; break;
        case 0x244Du:
            vm->cpu.ip = 0x244Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x244Eu; break;
        case 0x244Eu:
            vm->cpu.ip = 0x244Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x2450u; break;
        case 0x2450u:
            vm->cpu.ip = 0x2450u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2451u; break;
        case 0x2451u:
            vm->cpu.ip = 0x2451u;
            st = pr_vm_call_far(vm, 0x2456u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2456u:
            vm->cpu.ip = 0x2456u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2458u; break;
        case 0x2458u:
            vm->cpu.ip = 0x2458u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x245Au; break;
        case 0x245Au:
            vm->cpu.ip = 0x245Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x245Cu; break;
        case 0x245Cu:
            vm->cpu.ip = 0x245Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Fu));
            pc = 0x245Fu; break;
        case 0x245Fu:
            vm->cpu.ip = 0x245Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2460u; break;
        case 0x2460u:
            vm->cpu.ip = 0x2460u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2462u; break;
        case 0x2462u:
            vm->cpu.ip = 0x2462u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2463u; break;
        case 0x2463u:
            vm->cpu.ip = 0x2463u;
            st = pr_vm_call_far(vm, 0x2468u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2468u:
            vm->cpu.ip = 0x2468u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x246Cu; break;
        case 0x246Cu:
            vm->cpu.ip = 0x246Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2470u; break;
        case 0x2470u:
            vm->cpu.ip = 0x2470u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x2473u; break;
        case 0x2473u:
            vm->cpu.ip = 0x2473u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2474u; break;
        case 0x2474u:
            vm->cpu.ip = 0x2474u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2475u; break;
        case 0x2475u:
            vm->cpu.ip = 0x2475u;
            vm->cpu.di = (uint16_t)(0x23E0u);
            pc = 0x2478u; break;
        case 0x2478u:
            vm->cpu.ip = 0x2478u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2479u; break;
        case 0x2479u:
            vm->cpu.ip = 0x2479u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x247Au; break;
        case 0x247Au:
            vm->cpu.ip = 0x247Au;
            st = pr_vm_call_far(vm, 0x247Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x247Fu:
            vm->cpu.ip = 0x247Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2481u; break;
        case 0x2481u:
            vm->cpu.ip = 0x2481u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2482u; break;
        case 0x2482u:
            vm->cpu.ip = 0x2482u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2484u; break;
        case 0x2484u:
            vm->cpu.ip = 0x2484u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2485u; break;
        case 0x2485u:
            vm->cpu.ip = 0x2485u;
            st = pr_vm_call_far(vm, 0x248Au, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x248Au:
            vm->cpu.ip = 0x248Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x248Cu; break;
        case 0x248Cu:
            vm->cpu.ip = 0x248Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x248Du; break;
        case 0x248Du:
            vm->cpu.ip = 0x248Du;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_23ec(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_23ec(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
