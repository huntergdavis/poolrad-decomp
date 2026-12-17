#include "poolrad/batch16c_vm.h"

/* OVL_0086_12A5: canonical_seg=0x0086 entry=0x12A5 reachable_end=0x135D (184 code B, 201 bound B) */
pr_vm_status pr_vm_body_ovl_0086_12a5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x12A5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x12A5u:
            vm->cpu.ip = 0x12A5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x12A6u; break;
        case 0x12A6u:
            vm->cpu.ip = 0x12A6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x12A8u; break;
        case 0x12A8u:
            vm->cpu.ip = 0x12A8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x12ABu; break;
        case 0x12ABu:
            vm->cpu.ip = 0x12ABu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4844u), (uint8_t)(0x12u));
            pc = 0x12B0u; break;
        case 0x12B0u:
            vm->cpu.ip = 0x12B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x12B3u; break;
        case 0x12B3u:
            vm->cpu.ip = 0x12B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12B4u; break;
        case 0x12B4u:
            vm->cpu.ip = 0x12B4u;
            st = pr_vm_call_far(vm, 0x12B9u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12B9u:
            vm->cpu.ip = 0x12B9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x12BBu; break;
        case 0x12BBu:
            vm->cpu.ip = 0x12BBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x12C4u : 0x12BDu; break;
        case 0x12BDu:
            vm->cpu.ip = 0x12BDu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x00u));
            pc = 0x12C2u; break;
        case 0x12C2u:
            vm->cpu.ip = 0x12C2u;
            pc = 0x12F9u; break;
        case 0x12C4u:
            vm->cpu.ip = 0x12C4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x12C6u; break;
        case 0x12C6u:
            vm->cpu.ip = 0x12C6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12CFu : 0x12C8u; break;
        case 0x12C8u:
            vm->cpu.ip = 0x12C8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x01u));
            pc = 0x12CDu; break;
        case 0x12CDu:
            vm->cpu.ip = 0x12CDu;
            pc = 0x12F9u; break;
        case 0x12CFu:
            vm->cpu.ip = 0x12CFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x12D1u; break;
        case 0x12D1u:
            vm->cpu.ip = 0x12D1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12DAu : 0x12D3u; break;
        case 0x12D3u:
            vm->cpu.ip = 0x12D3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x33u));
            pc = 0x12D8u; break;
        case 0x12D8u:
            vm->cpu.ip = 0x12D8u;
            pc = 0x12F9u; break;
        case 0x12DAu:
            vm->cpu.ip = 0x12DAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x12DCu; break;
        case 0x12DCu:
            vm->cpu.ip = 0x12DCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x12E5u : 0x12DEu; break;
        case 0x12DEu:
            vm->cpu.ip = 0x12DEu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x4Cu));
            pc = 0x12E3u; break;
        case 0x12E3u:
            vm->cpu.ip = 0x12E3u;
            pc = 0x12F9u; break;
        case 0x12E5u:
            vm->cpu.ip = 0x12E5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x12E7u; break;
        case 0x12E7u:
            vm->cpu.ip = 0x12E7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12F0u : 0x12E9u; break;
        case 0x12E9u:
            vm->cpu.ip = 0x12E9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x5Bu));
            pc = 0x12EEu; break;
        case 0x12EEu:
            vm->cpu.ip = 0x12EEu;
            pc = 0x12F9u; break;
        case 0x12F0u:
            vm->cpu.ip = 0x12F0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x12F2u; break;
        case 0x12F2u:
            vm->cpu.ip = 0x12F2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12F9u : 0x12F4u; break;
        case 0x12F4u:
            vm->cpu.ip = 0x12F4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x64u));
            pc = 0x12F9u; break;
        case 0x12F9u:
            vm->cpu.ip = 0x12F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x12FDu; break;
        case 0x12FDu:
            vm->cpu.ip = 0x12FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x1301u; break;
        case 0x1301u:
            vm->cpu.ip = 0x1301u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4844u))));
            pc = 0x1304u; break;
        case 0x1304u:
            vm->cpu.ip = 0x1304u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1305u; break;
        case 0x1305u:
            vm->cpu.ip = 0x1305u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4845u))));
            pc = 0x1308u; break;
        case 0x1308u:
            vm->cpu.ip = 0x1308u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1309u; break;
        case 0x1309u:
            vm->cpu.ip = 0x1309u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x130Cu; break;
        case 0x130Cu:
            vm->cpu.ip = 0x130Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x130Du; break;
        case 0x130Du:
            vm->cpu.ip = 0x130Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x130Eu; break;
        case 0x130Eu:
            vm->cpu.ip = 0x130Eu;
            st = pr_vm_call_far(vm, 0x1313u, 0x00B0u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1313u:
            vm->cpu.ip = 0x1313u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1315u; break;
        case 0x1315u:
            vm->cpu.ip = 0x1315u;
            pc = pr_cc_e(&vm->cpu) ? 0x1339u : 0x1317u; break;
        case 0x1317u:
            vm->cpu.ip = 0x1317u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x131Bu; break;
        case 0x131Bu:
            vm->cpu.ip = 0x131Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x131Fu; break;
        case 0x131Fu:
            vm->cpu.ip = 0x131Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x1322u; break;
        case 0x1322u:
            vm->cpu.ip = 0x1322u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1324u; break;
        case 0x1324u:
            vm->cpu.ip = 0x1324u;
            vm->cpu.di = (uint16_t)(0x1299u);
            pc = 0x1327u; break;
        case 0x1327u:
            vm->cpu.ip = 0x1327u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1328u; break;
        case 0x1328u:
            vm->cpu.ip = 0x1328u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1329u; break;
        case 0x1329u:
            vm->cpu.ip = 0x1329u;
            st = pr_vm_call_far(vm, 0x132Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1330u; break;
        case 0x1330u:
            vm->cpu.ip = 0x1330u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1331u; break;
        case 0x1331u:
            vm->cpu.ip = 0x1331u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1333u; break;
        case 0x1333u:
            vm->cpu.ip = 0x1333u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1334u; break;
        case 0x1334u:
            vm->cpu.ip = 0x1334u;
            st = pr_vm_call_far(vm, 0x1339u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1339u:
            vm->cpu.ip = 0x1339u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x133Du; break;
        case 0x133Du:
            vm->cpu.ip = 0x133Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x1341u; break;
        case 0x1341u:
            vm->cpu.ip = 0x1341u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x1343u; break;
        case 0x1343u:
            vm->cpu.ip = 0x1343u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1344u; break;
        case 0x1344u:
            vm->cpu.ip = 0x1344u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1347u; break;
        case 0x1347u:
            vm->cpu.ip = 0x1347u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1348u; break;
        case 0x1348u:
            vm->cpu.ip = 0x1348u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1349u; break;
        case 0x1349u:
            vm->cpu.ip = 0x1349u;
            st = pr_vm_call_near(vm, 0x134Cu, 0x07D6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x134Cu:
            vm->cpu.ip = 0x134Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x134Du; break;
        case 0x134Du:
            vm->cpu.ip = 0x134Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1350u; break;
        case 0x1350u:
            vm->cpu.ip = 0x1350u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1351u; break;
        case 0x1351u:
            vm->cpu.ip = 0x1351u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1353u; break;
        case 0x1353u:
            vm->cpu.ip = 0x1353u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1354u; break;
        case 0x1354u:
            vm->cpu.ip = 0x1354u;
            st = pr_vm_call_far(vm, 0x1359u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1359u:
            vm->cpu.ip = 0x1359u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x135Bu; break;
        case 0x135Bu:
            vm->cpu.ip = 0x135Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x135Cu; break;
        case 0x135Cu:
            vm->cpu.ip = 0x135Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_12a5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_12a5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
