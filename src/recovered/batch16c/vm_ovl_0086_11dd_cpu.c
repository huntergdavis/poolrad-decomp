#include "poolrad/batch16c_vm.h"

/* OVL_0086_11DD: canonical_seg=0x0086 entry=0x11DD reachable_end=0x1299 (188 code B, 200 bound B) */
pr_vm_status pr_vm_body_ovl_0086_11dd(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x11DDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x11DDu:
            vm->cpu.ip = 0x11DDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x11DEu; break;
        case 0x11DEu:
            vm->cpu.ip = 0x11DEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x11E0u; break;
        case 0x11E0u:
            vm->cpu.ip = 0x11E0u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x11E3u; break;
        case 0x11E3u:
            vm->cpu.ip = 0x11E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x11E6u; break;
        case 0x11E6u:
            vm->cpu.ip = 0x11E6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x11EAu; break;
        case 0x11EAu:
            vm->cpu.ip = 0x11EAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x11F0u; break;
        case 0x11F0u:
            vm->cpu.ip = 0x11F0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x11F3u; break;
        case 0x11F3u:
            vm->cpu.ip = 0x11F3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x009Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x11F9u; break;
        case 0x11F9u:
            vm->cpu.ip = 0x11F9u;
            pc = pr_cc_a(&vm->cpu) ? 0x1205u : 0x11FBu; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x11FEu; break;
        case 0x11FEu:
            vm->cpu.ip = 0x11FEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x006Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1203u; break;
        case 0x1203u:
            vm->cpu.ip = 0x1203u;
            pc = pr_cc_be(&vm->cpu) ? 0x1227u : 0x1205u; break;
        case 0x1205u:
            vm->cpu.ip = 0x1205u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1208u; break;
        case 0x1208u:
            vm->cpu.ip = 0x1208u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x120Bu; break;
        case 0x120Bu:
            vm->cpu.ip = 0x120Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x120Eu; break;
        case 0x120Eu:
            vm->cpu.ip = 0x120Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x120Fu; break;
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1210u; break;
        case 0x1210u:
            vm->cpu.ip = 0x1210u;
            vm->cpu.di = (uint16_t)(0x11C4u);
            pc = 0x1213u; break;
        case 0x1213u:
            vm->cpu.ip = 0x1213u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1214u; break;
        case 0x1214u:
            vm->cpu.ip = 0x1214u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1215u; break;
        case 0x1215u:
            vm->cpu.ip = 0x1215u;
            st = pr_vm_call_far(vm, 0x121Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x121Au:
            vm->cpu.ip = 0x121Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x121Cu; break;
        case 0x121Cu:
            vm->cpu.ip = 0x121Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x121Du; break;
        case 0x121Du:
            vm->cpu.ip = 0x121Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x121Fu; break;
        case 0x121Fu:
            vm->cpu.ip = 0x121Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1220u; break;
        case 0x1220u:
            vm->cpu.ip = 0x1220u;
            st = pr_vm_call_far(vm, 0x1225u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1225u:
            vm->cpu.ip = 0x1225u;
            pc = 0x1295u; break;
        case 0x1227u:
            vm->cpu.ip = 0x1227u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x122Au; break;
        case 0x122Au:
            vm->cpu.ip = 0x122Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Bu; break;
        case 0x122Bu:
            vm->cpu.ip = 0x122Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x122Eu; break;
        case 0x122Eu:
            vm->cpu.ip = 0x122Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Fu; break;
        case 0x122Fu:
            vm->cpu.ip = 0x122Fu;
            st = pr_vm_call_far(vm, 0x1234u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1234u:
            vm->cpu.ip = 0x1234u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1236u; break;
        case 0x1236u:
            vm->cpu.ip = 0x1236u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1238u; break;
        case 0x1238u:
            vm->cpu.ip = 0x1238u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x123Cu; break;
        case 0x123Cu:
            vm->cpu.ip = 0x123Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x1241u; break;
        case 0x1241u:
            vm->cpu.ip = 0x1241u;
            pr_vm_cbw(vm);
            pc = 0x1242u; break;
        case 0x1242u:
            vm->cpu.ip = 0x1242u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1246u; break;
        case 0x1246u:
            vm->cpu.ip = 0x1246u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1248u; break;
        case 0x1248u:
            vm->cpu.ip = 0x1248u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1249u; break;
        case 0x1249u:
            vm->cpu.ip = 0x1249u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x124Bu; break;
        case 0x124Bu:
            vm->cpu.ip = 0x124Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x124Cu; break;
        case 0x124Cu:
            vm->cpu.ip = 0x124Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x124Eu; break;
        case 0x124Eu:
            vm->cpu.ip = 0x124Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x124Fu; break;
        case 0x124Fu:
            vm->cpu.ip = 0x124Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1251u; break;
        case 0x1251u:
            vm->cpu.ip = 0x1251u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1252u; break;
        case 0x1252u:
            vm->cpu.ip = 0x1252u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x1255u; break;
        case 0x1255u:
            vm->cpu.ip = 0x1255u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1256u; break;
        case 0x1256u:
            vm->cpu.ip = 0x1256u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1257u; break;
        case 0x1257u:
            vm->cpu.ip = 0x1257u;
            vm->cpu.di = (uint16_t)(0x11D2u);
            pc = 0x125Au; break;
        case 0x125Au:
            vm->cpu.ip = 0x125Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x125Bu; break;
        case 0x125Bu:
            vm->cpu.ip = 0x125Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x125Cu; break;
        case 0x125Cu:
            vm->cpu.ip = 0x125Cu;
            st = pr_vm_call_far(vm, 0x1261u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1261u:
            vm->cpu.ip = 0x1261u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1262u; break;
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            st = pr_vm_call_near(vm, 0x1265u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1265u:
            vm->cpu.ip = 0x1265u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1268u; break;
        case 0x1268u:
            vm->cpu.ip = 0x1268u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x126Bu; break;
        case 0x126Bu:
            vm->cpu.ip = 0x126Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x126Du; break;
        case 0x126Du:
            vm->cpu.ip = 0x126Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x126Eu; break;
        case 0x126Eu:
            vm->cpu.ip = 0x126Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x1271u; break;
        case 0x1271u:
            vm->cpu.ip = 0x1271u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1272u; break;
        case 0x1272u:
            vm->cpu.ip = 0x1272u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1273u; break;
        case 0x1273u:
            vm->cpu.ip = 0x1273u;
            st = pr_vm_call_far(vm, 0x1278u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1278u:
            vm->cpu.ip = 0x1278u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x127Au; break;
        case 0x127Au:
            vm->cpu.ip = 0x127Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1295u : 0x127Cu; break;
        case 0x127Cu:
            vm->cpu.ip = 0x127Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x127Eu; break;
        case 0x127Eu:
            vm->cpu.ip = 0x127Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x127Fu; break;
        case 0x127Fu:
            vm->cpu.ip = 0x127Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x1283u; break;
        case 0x1283u:
            vm->cpu.ip = 0x1283u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x1287u; break;
        case 0x1287u:
            vm->cpu.ip = 0x1287u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x128Au; break;
        case 0x128Au:
            vm->cpu.ip = 0x128Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x128Du; break;
        case 0x128Du:
            vm->cpu.ip = 0x128Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1290u; break;
        case 0x1290u:
            vm->cpu.ip = 0x1290u;
            st = pr_vm_call_far(vm, 0x1295u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1295u:
            vm->cpu.ip = 0x1295u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1297u; break;
        case 0x1297u:
            vm->cpu.ip = 0x1297u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1298u; break;
        case 0x1298u:
            vm->cpu.ip = 0x1298u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_11dd(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_11dd(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
