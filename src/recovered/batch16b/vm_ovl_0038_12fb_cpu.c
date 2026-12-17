#include "poolrad/batch16b_vm.h"

/* OVL_0038_12FB: canonical_seg=0x0038 entry=0x12FB reachable_end=0x133F (68 code B, 68 bound B) */
pr_vm_status pr_vm_body_ovl_0038_12fb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x12FBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x12FBu:
            vm->cpu.ip = 0x12FBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x12FCu; break;
        case 0x12FCu:
            vm->cpu.ip = 0x12FCu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1301u; break;
        case 0x1301u:
            vm->cpu.ip = 0x1301u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1304u; break;
        case 0x1304u:
            vm->cpu.ip = 0x1304u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x1306u; break;
        case 0x1306u:
            vm->cpu.ip = 0x1306u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1307u; break;
        case 0x1307u:
            vm->cpu.ip = 0x1307u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x130Au; break;
        case 0x130Au:
            vm->cpu.ip = 0x130Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x130Eu; break;
        case 0x130Eu:
            vm->cpu.ip = 0x130Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x130Fu; break;
        case 0x130Fu:
            vm->cpu.ip = 0x130Fu;
            vm->cpu.ax = (uint16_t)(0x3840u);
            pc = 0x1312u; break;
        case 0x1312u:
            vm->cpu.ip = 0x1312u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1313u; break;
        case 0x1313u:
            vm->cpu.ip = 0x1313u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1314u; break;
        case 0x1314u:
            vm->cpu.ip = 0x1314u;
            st = pr_vm_call_near(vm, 0x1317u, 0x001Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1317u:
            vm->cpu.ip = 0x1317u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1319u; break;
        case 0x1319u:
            vm->cpu.ip = 0x1319u;
            pc = pr_cc_e(&vm->cpu) ? 0x133Bu : 0x131Bu; break;
        case 0x131Bu:
            vm->cpu.ip = 0x131Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x131Eu; break;
        case 0x131Eu:
            vm->cpu.ip = 0x131Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1321u; break;
        case 0x1321u:
            vm->cpu.ip = 0x1321u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1324u; break;
        case 0x1324u:
            vm->cpu.ip = 0x1324u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1326u; break;
        case 0x1326u:
            vm->cpu.ip = 0x1326u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1327u; break;
        case 0x1327u:
            vm->cpu.ip = 0x1327u;
            st = pr_vm_call_far(vm, 0x132Cu, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x132Cu:
            vm->cpu.ip = 0x132Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x132Eu; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x133Bu : 0x1330u; break;
        case 0x1330u:
            vm->cpu.ip = 0x1330u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1333u; break;
        case 0x1333u:
            vm->cpu.ip = 0x1333u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1336u; break;
        case 0x1336u:
            vm->cpu.ip = 0x1336u;
            st = pr_vm_call_far(vm, 0x133Bu, 0x00BAu, 0x234Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x133Bu:
            vm->cpu.ip = 0x133Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x133Cu; break;
        case 0x133Cu:
            vm->cpu.ip = 0x133Cu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_12fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_12fb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
