#include "poolrad/batch16b_vm.h"

/* OVL_0038_07E0: canonical_seg=0x0038 entry=0x07E0 reachable_end=0x0918 (312 code B, 312 bound B) */
pr_vm_status pr_vm_body_ovl_0038_07e0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x07E0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x07E1u; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x07E6u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x07E9u; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x07EEu; break;
        case 0x07EEu:
            vm->cpu.ip = 0x07EEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x07F3u; break;
        case 0x07F3u:
            vm->cpu.ip = 0x07F3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x07FDu; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0800u; break;
        case 0x0800u:
            vm->cpu.ip = 0x0800u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            pc = pr_cc_e(&vm->cpu) ? 0x0838u : 0x0805u; break;
        case 0x0805u:
            vm->cpu.ip = 0x0805u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0838u : 0x080Bu; break;
        case 0x080Bu:
            vm->cpu.ip = 0x080Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x080Eu; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0813u; break;
        case 0x0813u:
            vm->cpu.ip = 0x0813u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0825u : 0x0815u; break;
        case 0x0815u:
            vm->cpu.ip = 0x0815u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0818u; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0031u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xF3u); }
            pc = 0x081Du; break;
        case 0x081Du:
            vm->cpu.ip = 0x081Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0825u : 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            pc = 0x0836u; break;
        case 0x0825u:
            vm->cpu.ip = 0x0825u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0828u; break;
        case 0x0828u:
            vm->cpu.ip = 0x0828u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x082Cu; break;
        case 0x082Cu:
            vm->cpu.ip = 0x082Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pc = 0x07FDu; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x083Cu; break;
        case 0x083Cu:
            vm->cpu.ip = 0x083Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0857u : 0x083Eu; break;
        case 0x083Eu:
            vm->cpu.ip = 0x083Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0841u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0844u; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            pc = pr_cc_e(&vm->cpu) ? 0x0857u : 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0849u; break;
        case 0x0849u:
            vm->cpu.ip = 0x0849u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x084Cu; break;
        case 0x084Cu:
            vm->cpu.ip = 0x084Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x084Fu; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            st = pr_vm_call_far(vm, 0x0857u, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0857u:
            vm->cpu.ip = 0x0857u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x085Bu; break;
        case 0x085Bu:
            vm->cpu.ip = 0x085Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0860u : 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            pc = 0x0907u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0864u; break;
        case 0x0864u:
            vm->cpu.ip = 0x0864u;
            pc = pr_cc_e(&vm->cpu) ? 0x0869u : 0x0866u; break;
        case 0x0866u:
            vm->cpu.ip = 0x0866u;
            pc = 0x0907u; break;
        case 0x0869u:
            vm->cpu.ip = 0x0869u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x086Cu; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x10u); }
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            pc = pr_cc_b(&vm->cpu) ? 0x0877u : 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            pc = 0x0907u; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x087Au; break;
        case 0x087Au:
            vm->cpu.ip = 0x087Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            st = pr_vm_call_far(vm, 0x0880u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0883u; break;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0889u; break;
        case 0x0889u:
            vm->cpu.ip = 0x0889u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Fu; break;
        case 0x088Fu:
            vm->cpu.ip = 0x088Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0891u; break;
        case 0x0891u:
            vm->cpu.ip = 0x0891u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0892u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            st = pr_vm_call_far(vm, 0x0897u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0897u:
            vm->cpu.ip = 0x0897u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x089Au; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu), (uint8_t)(0x14u));
            pc = 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint8_t)(0x14u));
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08AAu; break;
        case 0x08AAu:
            vm->cpu.ip = 0x08AAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0031u), (uint8_t)(0xF3u));
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08B2u; break;
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u), (uint8_t)(0x01u));
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08BAu; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du), (uint8_t)(0x17u));
            pc = 0x08BFu; break;
        case 0x08BFu:
            vm->cpu.ip = 0x08BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08C2u; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Eu), (uint8_t)(0x89u));
            pc = 0x08C7u; break;
        case 0x08C7u:
            vm->cpu.ip = 0x08C7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x08CAu; break;
        case 0x08CAu:
            vm->cpu.ip = 0x08CAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08D3u; break;
        case 0x08D3u:
            vm->cpu.ip = 0x08D3u;
            st = pr_vm_call_far(vm, 0x08D8u, 0x00BAu, 0x15F7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08D8u:
            vm->cpu.ip = 0x08D8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x08DEu; break;
        case 0x08DEu:
            vm->cpu.ip = 0x08DEu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            st = pr_vm_call_far(vm, 0x08E7u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E7u:
            vm->cpu.ip = 0x08E7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x08EAu; break;
        case 0x08EAu:
            vm->cpu.ip = 0x08EAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x08EDu; break;
        case 0x08EDu:
            vm->cpu.ip = 0x08EDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08F1u; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08F2u; break;
        case 0x08F2u:
            vm->cpu.ip = 0x08F2u;
            vm->cpu.di = (uint16_t)(0x07D2u);
            pc = 0x08F5u; break;
        case 0x08F5u:
            vm->cpu.ip = 0x08F5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08F6u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            st = pr_vm_call_far(vm, 0x08FCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08FCu:
            vm->cpu.ip = 0x08FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x08FEu; break;
        case 0x08FEu:
            vm->cpu.ip = 0x08FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0901u; break;
        case 0x0901u:
            vm->cpu.ip = 0x0901u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0902u; break;
        case 0x0902u:
            vm->cpu.ip = 0x0902u;
            st = pr_vm_call_far(vm, 0x0907u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0907u:
            vm->cpu.ip = 0x0907u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x090Du; break;
        case 0x090Du:
            vm->cpu.ip = 0x090Du;
            st = pr_vm_call_far(vm, 0x0912u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0912u:
            vm->cpu.ip = 0x0912u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0914u; break;
        case 0x0914u:
            vm->cpu.ip = 0x0914u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0915u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_07e0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_07e0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
