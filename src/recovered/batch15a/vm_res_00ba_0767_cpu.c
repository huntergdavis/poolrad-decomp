#include "poolrad/batch15a_vm.h"

/* RES_00BA_0767: canonical_seg=0x00BA entry=0x0767 reachable_end=0x08ED (390 code B, 392 bound B) */
pr_vm_status pr_vm_body_res_00ba_0767(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0767u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0767u:
            vm->cpu.ip = 0x0767u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0768u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x076Du; break;
        case 0x076Du:
            vm->cpu.ip = 0x076Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            pc = pr_cc_ne(&vm->cpu) ? 0x077Au : 0x0774u; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0778u; break;
        case 0x0778u:
            vm->cpu.ip = 0x0778u;
            pc = 0x077Eu; break;
        case 0x077Au:
            vm->cpu.ip = 0x077Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x11u));
            pc = 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x02u));
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0785u; break;
        case 0x0785u:
            vm->cpu.ip = 0x0785u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0789u; break;
        case 0x0789u:
            vm->cpu.ip = 0x0789u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x078Au; break;
        case 0x078Au:
            vm->cpu.ip = 0x078Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x078Du; break;
        case 0x078Du:
            vm->cpu.ip = 0x078Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0791u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            vm->cpu.di = (uint16_t)(0x075Bu);
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0797u; break;
        case 0x0797u:
            vm->cpu.ip = 0x0797u;
            st = pr_vm_call_far(vm, 0x079Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            st = pr_vm_call_far(vm, 0x07A1u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x07A3u; break;
        case 0x07A3u:
            vm->cpu.ip = 0x07A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07A8u; break;
        case 0x07A8u:
            vm->cpu.ip = 0x07A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x07AAu; break;
        case 0x07AAu:
            vm->cpu.ip = 0x07AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07ABu; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x07AEu; break;
        case 0x07AEu:
            vm->cpu.ip = 0x07AEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            vm->cpu.di = (uint16_t)(0x0760u);
            pc = 0x07B3u; break;
        case 0x07B3u:
            vm->cpu.ip = 0x07B3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07B5u; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            st = pr_vm_call_far(vm, 0x07BAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            st = pr_vm_call_far(vm, 0x07BFu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x07C3u; break;
        case 0x07C3u:
            vm->cpu.ip = 0x07C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x07C6u; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x07CAu; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x07CDu; break;
        case 0x07CDu:
            vm->cpu.ip = 0x07CDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x07D0u; break;
        case 0x07D0u:
            vm->cpu.ip = 0x07D0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x07D6u; break;
        case 0x07D6u:
            vm->cpu.ip = 0x07D6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07DBu : 0x07D8u; break;
        case 0x07D8u:
            vm->cpu.ip = 0x07D8u;
            pc = 0x08D3u; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DFu; break;
        case 0x07DFu:
            vm->cpu.ip = 0x07DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E6u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x07E9u; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07EAu; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            st = pr_vm_call_far(vm, 0x07EFu, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07F2u; break;
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07F8u; break;
        case 0x07F8u:
            vm->cpu.ip = 0x07F8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0816u : 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07FDu; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0816u : 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0806u; break;
        case 0x0806u:
            vm->cpu.ip = 0x0806u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x080Au; break;
        case 0x080Au:
            vm->cpu.ip = 0x080Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x080Du; break;
        case 0x080Du:
            vm->cpu.ip = 0x080Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            st = pr_vm_call_far(vm, 0x0814u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            pc = 0x082Bu; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0826u; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0827u; break;
        case 0x0827u:
            vm->cpu.ip = 0x0827u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            st = pr_vm_call_near(vm, 0x082Bu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x082Bu:
            vm->cpu.ip = 0x082Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x082Eu; break;
        case 0x082Eu:
            vm->cpu.ip = 0x082Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0835u; break;
        case 0x0835u:
            vm->cpu.ip = 0x0835u;
            pc = pr_cc_b(&vm->cpu) ? 0x0841u : 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            pc = pr_cc_a(&vm->cpu) ? 0x0841u : 0x083Bu; break;
        case 0x083Bu:
            vm->cpu.ip = 0x083Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            pc = 0x0861u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x33u);
            pc = 0x0843u; break;
        case 0x0843u:
            vm->cpu.ip = 0x0843u;
            pc = pr_cc_b(&vm->cpu) ? 0x084Fu : 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Cu);
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            pc = pr_cc_a(&vm->cpu) ? 0x084Fu : 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x02u));
            pc = 0x084Du; break;
        case 0x084Du:
            vm->cpu.ip = 0x084Du;
            pc = 0x0861u; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Du);
            pc = 0x0851u; break;
        case 0x0851u:
            vm->cpu.ip = 0x0851u;
            pc = pr_cc_b(&vm->cpu) ? 0x085Du : 0x0853u; break;
        case 0x0853u:
            vm->cpu.ip = 0x0853u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x0855u; break;
        case 0x0855u:
            vm->cpu.ip = 0x0855u;
            pc = pr_cc_a(&vm->cpu) ? 0x085Du : 0x0857u; break;
        case 0x0857u:
            vm->cpu.ip = 0x0857u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            pc = 0x0861u; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x0861u; break;
        case 0x0861u:
            vm->cpu.ip = 0x0861u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0864u; break;
        case 0x0864u:
            vm->cpu.ip = 0x0864u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0867u; break;
        case 0x0867u:
            vm->cpu.ip = 0x0867u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x086Au; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x086Cu; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0020u));
            pc = 0x086Fu; break;
        case 0x086Fu:
            vm->cpu.ip = 0x086Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0870u; break;
        case 0x0870u:
            vm->cpu.ip = 0x0870u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0873u; break;
        case 0x0873u:
            vm->cpu.ip = 0x0873u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0875u; break;
        case 0x0875u:
            vm->cpu.ip = 0x0875u;
            st = pr_vm_call_near(vm, 0x0878u, 0x08EFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0878u:
            vm->cpu.ip = 0x0878u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x0880u; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            pc = pr_cc_b(&vm->cpu) ? 0x088Eu : 0x0884u; break;
        case 0x0884u:
            vm->cpu.ip = 0x0884u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pc = pr_cc_a(&vm->cpu) ? 0x088Eu : 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x02u));
            pc = 0x088Cu; break;
        case 0x088Cu:
            vm->cpu.ip = 0x088Cu;
            pc = 0x08A0u; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            pc = pr_cc_b(&vm->cpu) ? 0x089Cu : 0x0892u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x63u);
            pc = 0x0894u; break;
        case 0x0894u:
            vm->cpu.ip = 0x0894u;
            pc = pr_cc_a(&vm->cpu) ? 0x089Cu : 0x0896u; break;
        case 0x0896u:
            vm->cpu.ip = 0x0896u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x089Au; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            pc = 0x08A0u; break;
        case 0x089Cu:
            vm->cpu.ip = 0x089Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x08A0u; break;
        case 0x08A0u:
            vm->cpu.ip = 0x08A0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08A3u; break;
        case 0x08A3u:
            vm->cpu.ip = 0x08A3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08A6u; break;
        case 0x08A6u:
            vm->cpu.ip = 0x08A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x08A9u; break;
        case 0x08A9u:
            vm->cpu.ip = 0x08A9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0024u));
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x08B2u; break;
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B3u; break;
        case 0x08B3u:
            vm->cpu.ip = 0x08B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B6u; break;
        case 0x08B6u:
            vm->cpu.ip = 0x08B6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            st = pr_vm_call_near(vm, 0x08BAu, 0x0973u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08C0u; break;
        case 0x08C0u:
            vm->cpu.ip = 0x08C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x08C5u; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x08CAu; break;
        case 0x08CAu:
            vm->cpu.ip = 0x08CAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            pc = 0x07D0u; break;
        case 0x08D3u:
            vm->cpu.ip = 0x08D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DEu; break;
        case 0x08DEu:
            vm->cpu.ip = 0x08DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            st = pr_vm_call_far(vm, 0x08E7u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E7u:
            vm->cpu.ip = 0x08E7u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x08EAu; break;
        case 0x08EAu:
            vm->cpu.ip = 0x08EAu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_0767(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_0767(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
