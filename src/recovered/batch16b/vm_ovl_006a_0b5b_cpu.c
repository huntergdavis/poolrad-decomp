#include "poolrad/batch16b_vm.h"

/* OVL_006A_0B5B: canonical_seg=0x006A entry=0x0B5B reachable_end=0x0E37 (732 code B, 732 bound B) */
pr_vm_status pr_vm_body_ovl_006a_0b5b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B5Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B5Bu:
            vm->cpu.ip = 0x0B5Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0B5Cu; break;
        case 0x0B5Cu:
            vm->cpu.ip = 0x0B5Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0B5Eu; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0030u));
            pc = 0x0B61u; break;
        case 0x0B61u:
            vm->cpu.ip = 0x0B61u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0B63u; break;
        case 0x0B63u:
            vm->cpu.ip = 0x0B63u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B64u; break;
        case 0x0B64u:
            vm->cpu.ip = 0x0B64u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B65u; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            st = pr_vm_call_near(vm, 0x0B68u, 0x036Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B6Au; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B6Fu : 0x0B6Cu; break;
        case 0x0B6Cu:
            vm->cpu.ip = 0x0B6Cu;
            pc = 0x0E33u; break;
        case 0x0B6Fu:
            vm->cpu.ip = 0x0B6Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(0xFFFFu));
            pc = 0x0B78u; break;
        case 0x0B78u:
            vm->cpu.ip = 0x0B78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x0B7Au; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B7Bu; break;
        case 0x0B7Bu:
            vm->cpu.ip = 0x0B7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B7Eu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x0B81u; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B82u; break;
        case 0x0B82u:
            vm->cpu.ip = 0x0B82u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B83u; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0B86u; break;
        case 0x0B86u:
            vm->cpu.ip = 0x0B86u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B87u; break;
        case 0x0B87u:
            vm->cpu.ip = 0x0B87u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            st = pr_vm_call_far(vm, 0x0B8Du, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B8Du:
            vm->cpu.ip = 0x0B8Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B90u; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0B94u; break;
        case 0x0B94u:
            vm->cpu.ip = 0x0B94u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B98u; break;
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BCFu : 0x0B9Au; break;
        case 0x0B9Au:
            vm->cpu.ip = 0x0B9Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x0B9Du; break;
        case 0x0B9Du:
            vm->cpu.ip = 0x0B9Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B9Fu; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            vm->cpu.di = (uint16_t)(0x0AB9u);
            pc = 0x0BA2u; break;
        case 0x0BA2u:
            vm->cpu.ip = 0x0BA2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            st = pr_vm_call_far(vm, 0x0BA9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BA9u:
            vm->cpu.ip = 0x0BA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BACu; break;
        case 0x0BACu:
            vm->cpu.ip = 0x0BACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BAFu; break;
        case 0x0BAFu:
            vm->cpu.ip = 0x0BAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0BB1u; break;
        case 0x0BB1u:
            vm->cpu.ip = 0x0BB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BB2u; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            st = pr_vm_call_far(vm, 0x0BB7u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x0BB9u; break;
        case 0x0BB9u:
            vm->cpu.ip = 0x0BB9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BC9u : 0x0BBBu; break;
        case 0x0BBBu:
            vm->cpu.ip = 0x0BBBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0BBFu; break;
        case 0x0BBFu:
            vm->cpu.ip = 0x0BBFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0BC3u; break;
        case 0x0BC3u:
            vm->cpu.ip = 0x0BC3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BC4u; break;
        case 0x0BC4u:
            vm->cpu.ip = 0x0BC4u;
            st = pr_vm_call_near(vm, 0x0BC7u, 0x019Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BC7u:
            vm->cpu.ip = 0x0BC7u;
            pc = 0x0BCDu; break;
        case 0x0BC9u:
            vm->cpu.ip = 0x0BC9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0BCDu; break;
        case 0x0BCDu:
            vm->cpu.ip = 0x0BCDu;
            pc = 0x0BD3u; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0BD3u; break;
        case 0x0BD3u:
            vm->cpu.ip = 0x0BD3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(0xFFFFu));
            pc = 0x0BD8u; break;
        case 0x0BD8u:
            vm->cpu.ip = 0x0BD8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BDCu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            pc = pr_cc_e(&vm->cpu) ? 0x0BE1u : 0x0BDEu; break;
        case 0x0BDEu:
            vm->cpu.ip = 0x0BDEu;
            pc = 0x0DD2u; break;
        case 0x0BE1u:
            vm->cpu.ip = 0x0BE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0BE3u; break;
        case 0x0BE3u:
            vm->cpu.ip = 0x0BE3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BE4u; break;
        case 0x0BE4u:
            vm->cpu.ip = 0x0BE4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0BE6u; break;
        case 0x0BE6u:
            vm->cpu.ip = 0x0BE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BE7u; break;
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BEBu; break;
        case 0x0BEBu:
            vm->cpu.ip = 0x0BEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BECu; break;
        case 0x0BECu:
            vm->cpu.ip = 0x0BECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0BEFu; break;
        case 0x0BEFu:
            vm->cpu.ip = 0x0BEFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BF0u; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BF1u; break;
        case 0x0BF1u:
            vm->cpu.ip = 0x0BF1u;
            st = pr_vm_call_far(vm, 0x0BF6u, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BFDu; break;
        case 0x0BFDu:
            vm->cpu.ip = 0x0BFDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C34u : 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0C03u; break;
        case 0x0C03u:
            vm->cpu.ip = 0x0C03u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C07u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C2Du : 0x0C09u; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0C0Du; break;
        case 0x0C0Du:
            vm->cpu.ip = 0x0C0Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0C11u; break;
        case 0x0C11u:
            vm->cpu.ip = 0x0C11u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDBu));
            pc = 0x0C14u; break;
        case 0x0C14u:
            vm->cpu.ip = 0x0C14u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C15u; break;
        case 0x0C15u:
            vm->cpu.ip = 0x0C15u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C16u; break;
        case 0x0C16u:
            vm->cpu.ip = 0x0C16u;
            vm->cpu.di = (uint16_t)(0x0ACFu);
            pc = 0x0C19u; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C1Au; break;
        case 0x0C1Au:
            vm->cpu.ip = 0x0C1Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            st = pr_vm_call_far(vm, 0x0C20u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0C22u; break;
        case 0x0C22u:
            vm->cpu.ip = 0x0C22u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C23u; break;
        case 0x0C23u:
            vm->cpu.ip = 0x0C23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C25u; break;
        case 0x0C25u:
            vm->cpu.ip = 0x0C25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            st = pr_vm_call_far(vm, 0x0C2Bu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C2Bu:
            vm->cpu.ip = 0x0C2Bu;
            pc = 0x0C31u; break;
        case 0x0C2Du:
            vm->cpu.ip = 0x0C2Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0C31u; break;
        case 0x0C31u:
            vm->cpu.ip = 0x0C31u;
            pc = 0x0DCFu; break;
        case 0x0C34u:
            vm->cpu.ip = 0x0C34u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0C3Bu; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C3Du; break;
        case 0x0C3Du:
            vm->cpu.ip = 0x0C3Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0C41u; break;
        case 0x0C41u:
            vm->cpu.ip = 0x0C41u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0C43u; break;
        case 0x0C43u:
            vm->cpu.ip = 0x0C43u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C48u; break;
        case 0x0C48u:
            vm->cpu.ip = 0x0C48u;
            pc = pr_cc_e(&vm->cpu) ? 0x0C61u : 0x0C4Au; break;
        case 0x0C4Au:
            vm->cpu.ip = 0x0C4Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0C4Du; break;
        case 0x0C4Du:
            vm->cpu.ip = 0x0C4Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C4Eu; break;
        case 0x0C4Eu:
            vm->cpu.ip = 0x0C4Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C4Fu; break;
        case 0x0C4Fu:
            vm->cpu.ip = 0x0C4Fu;
            vm->cpu.di = (uint16_t)(0x0AE7u);
            pc = 0x0C52u; break;
        case 0x0C52u:
            vm->cpu.ip = 0x0C52u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C53u; break;
        case 0x0C53u:
            vm->cpu.ip = 0x0C53u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C54u; break;
        case 0x0C54u:
            vm->cpu.ip = 0x0C54u;
            st = pr_vm_call_far(vm, 0x0C59u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C59u:
            vm->cpu.ip = 0x0C59u;
            st = pr_vm_call_far(vm, 0x0C5Eu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            pc = 0x0DCFu; break;
        case 0x0C61u:
            vm->cpu.ip = 0x0C61u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0C65u; break;
        case 0x0C65u:
            vm->cpu.ip = 0x0C65u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0C6Au; break;
        case 0x0C6Au:
            vm->cpu.ip = 0x0C6Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0C6Fu; break;
        case 0x0C6Fu:
            vm->cpu.ip = 0x0C6Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C72u; break;
        case 0x0C72u:
            vm->cpu.ip = 0x0C72u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0C75u; break;
        case 0x0C75u:
            vm->cpu.ip = 0x0C75u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x0C79u; break;
        case 0x0C79u:
            vm->cpu.ip = 0x0C79u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0C7Cu; break;
        case 0x0C7Cu:
            vm->cpu.ip = 0x0C7Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0C7Fu; break;
        case 0x0C7Fu:
            vm->cpu.ip = 0x0C7Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0CF6u : 0x0C81u; break;
        case 0x0C81u:
            vm->cpu.ip = 0x0C81u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C85u; break;
        case 0x0C85u:
            vm->cpu.ip = 0x0C85u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CF6u : 0x0C87u; break;
        case 0x0C87u:
            vm->cpu.ip = 0x0C87u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0C8Du; break;
        case 0x0C8Du:
            vm->cpu.ip = 0x0C8Du;
            st = pr_vm_call_far(vm, 0x0C92u, 0x0096u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C92u:
            vm->cpu.ip = 0x0C92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0C94u; break;
        case 0x0C94u:
            vm->cpu.ip = 0x0C94u;
            pc = pr_cc_e(&vm->cpu) ? 0x0CE3u : 0x0C96u; break;
        case 0x0C96u:
            vm->cpu.ip = 0x0C96u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x0C9Au; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            pc = 0x0C9Fu; break;
        case 0x0C9Cu:
            vm->cpu.ip = 0x0C9Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C9Fu; break;
        case 0x0C9Fu:
            vm->cpu.ip = 0x0C9Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0CA7u; break;
        case 0x0CA7u:
            vm->cpu.ip = 0x0CA7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0CA9u; break;
        case 0x0CA9u:
            vm->cpu.ip = 0x0CA9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0CAEu; break;
        case 0x0CAEu:
            vm->cpu.ip = 0x0CAEu;
            pc = pr_cc_be(&vm->cpu) ? 0x0CDDu : 0x0CB0u; break;
        case 0x0CB0u:
            vm->cpu.ip = 0x0CB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0CB3u; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CB5u; break;
        case 0x0CB5u:
            vm->cpu.ip = 0x0CB5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0CB8u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0CBAu; break;
        case 0x0CBAu:
            vm->cpu.ip = 0x0CBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu))));
            pc = 0x0CBEu; break;
        case 0x0CBEu:
            vm->cpu.ip = 0x0CBEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x0CC0u; break;
        case 0x0CC0u:
            vm->cpu.ip = 0x0CC0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CDDu : 0x0CC5u; break;
        case 0x0CC5u:
            vm->cpu.ip = 0x0CC5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0CC8u; break;
        case 0x0CC8u:
            vm->cpu.ip = 0x0CC8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CC9u; break;
        case 0x0CC9u:
            vm->cpu.ip = 0x0CC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CCAu; break;
        case 0x0CCAu:
            vm->cpu.ip = 0x0CCAu;
            vm->cpu.di = (uint16_t)(0x0B03u);
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CCEu; break;
        case 0x0CCEu:
            vm->cpu.ip = 0x0CCEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            st = pr_vm_call_far(vm, 0x0CD4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CD4u:
            vm->cpu.ip = 0x0CD4u;
            st = pr_vm_call_far(vm, 0x0CD9u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CD9u:
            vm->cpu.ip = 0x0CD9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x01u));
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0CE1u; break;
        case 0x0CE1u:
            vm->cpu.ip = 0x0CE1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C9Cu : 0x0CE3u; break;
        case 0x0CE3u:
            vm->cpu.ip = 0x0CE3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0CEAu; break;
        case 0x0CEAu:
            vm->cpu.ip = 0x0CEAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0CEEu; break;
        case 0x0CEEu:
            vm->cpu.ip = 0x0CEEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0CF4u; break;
        case 0x0CF4u:
            vm->cpu.ip = 0x0CF4u;
            pc = 0x0C79u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CFAu; break;
        case 0x0CFAu:
            vm->cpu.ip = 0x0CFAu;
            pc = pr_cc_e(&vm->cpu) ? 0x0CFFu : 0x0CFCu; break;
        case 0x0CFCu:
            vm->cpu.ip = 0x0CFCu;
            pc = 0x0DCFu; break;
        case 0x0CFFu:
            vm->cpu.ip = 0x0CFFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D04u; break;
        case 0x0D04u:
            vm->cpu.ip = 0x0D04u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D06u; break;
        case 0x0D06u:
            vm->cpu.ip = 0x0D06u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x31FBu))));
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            pr_vm_cbw(vm);
            pc = 0x0D0Fu; break;
        case 0x0D0Fu:
            vm->cpu.ip = 0x0D0Fu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0D14u; break;
        case 0x0D14u:
            vm->cpu.ip = 0x0D14u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D16u; break;
        case 0x0D16u:
            vm->cpu.ip = 0x0D16u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D18u; break;
        case 0x0D18u:
            vm->cpu.ip = 0x0D18u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0D1Au; break;
        case 0x0D1Au:
            vm->cpu.ip = 0x0D1Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0D1Cu; break;
        case 0x0D1Cu:
            vm->cpu.ip = 0x0D1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x31FAu))));
            pc = 0x0D20u; break;
        case 0x0D20u:
            vm->cpu.ip = 0x0D20u;
            pr_vm_cbw(vm);
            pc = 0x0D21u; break;
        case 0x0D21u:
            vm->cpu.ip = 0x0D21u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x0D23u; break;
        case 0x0D23u:
            vm->cpu.ip = 0x0D23u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x0D27u; break;
        case 0x0D27u:
            vm->cpu.ip = 0x0D27u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0D2Fu; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D35u; break;
        case 0x0D35u:
            vm->cpu.ip = 0x0D35u;
            pc = pr_cc_a(&vm->cpu) ? 0x0D3Au : 0x0D37u; break;
        case 0x0D37u:
            vm->cpu.ip = 0x0D37u;
            pc = 0x0DBBu; break;
        case 0x0D3Au:
            vm->cpu.ip = 0x0D3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0D3Eu; break;
        case 0x0D3Eu:
            vm->cpu.ip = 0x0D3Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0D43u; break;
        case 0x0D43u:
            vm->cpu.ip = 0x0D43u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D4Bu; break;
        case 0x0D4Bu:
            vm->cpu.ip = 0x0D4Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0D4Eu; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0D51u; break;
        case 0x0D51u:
            vm->cpu.ip = 0x0D51u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0D54u; break;
        case 0x0D54u:
            vm->cpu.ip = 0x0D54u;
            pc = pr_cc_e(&vm->cpu) ? 0x0DB9u : 0x0D56u; break;
        case 0x0D56u:
            vm->cpu.ip = 0x0D56u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DB9u : 0x0D5Cu; break;
        case 0x0D5Cu:
            vm->cpu.ip = 0x0D5Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x0D60u; break;
        case 0x0D60u:
            vm->cpu.ip = 0x0D60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0D63u; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D65u; break;
        case 0x0D65u:
            vm->cpu.ip = 0x0D65u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0D68u; break;
        case 0x0D68u:
            vm->cpu.ip = 0x0D68u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D6Au; break;
        case 0x0D6Au:
            vm->cpu.ip = 0x0D6Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu))));
            pc = 0x0D6Eu; break;
        case 0x0D6Eu:
            vm->cpu.ip = 0x0D6Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0D71u; break;
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D97u : 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0D76u; break;
        case 0x0D76u:
            vm->cpu.ip = 0x0D76u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D78u; break;
        case 0x0D78u:
            vm->cpu.ip = 0x0D78u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu))));
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), 0x80u)));
            pc = 0x0D83u; break;
        case 0x0D83u:
            vm->cpu.ip = 0x0D83u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D85u; break;
        case 0x0D85u:
            vm->cpu.ip = 0x0D85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0D88u; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D8Au; break;
        case 0x0D8Au:
            vm->cpu.ip = 0x0D8Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0D8Du; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0D8Fu; break;
        case 0x0D8Fu:
            vm->cpu.ip = 0x0D8Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Bu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x01u));
            pc = 0x0D97u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0D9Eu; break;
        case 0x0D9Eu:
            vm->cpu.ip = 0x0D9Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x0DA6u : 0x0DA0u; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DA4u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D60u : 0x0DA6u; break;
        case 0x0DA6u:
            vm->cpu.ip = 0x0DA6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0DA9u; break;
        case 0x0DA9u:
            vm->cpu.ip = 0x0DA9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0DB4u; break;
        case 0x0DB4u:
            vm->cpu.ip = 0x0DB4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            pc = 0x0D4Eu; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            pc = 0x0DCFu; break;
        case 0x0DBBu:
            vm->cpu.ip = 0x0DBBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0DBEu; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DC0u; break;
        case 0x0DC0u:
            vm->cpu.ip = 0x0DC0u;
            vm->cpu.di = (uint16_t)(0x0B26u);
            pc = 0x0DC3u; break;
        case 0x0DC3u:
            vm->cpu.ip = 0x0DC3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DC5u; break;
        case 0x0DC5u:
            vm->cpu.ip = 0x0DC5u;
            st = pr_vm_call_far(vm, 0x0DCAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            st = pr_vm_call_far(vm, 0x0DCFu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DCFu:
            vm->cpu.ip = 0x0DCFu;
            pc = 0x0BD8u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xFFFFu); }
            pc = 0x0DD6u; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E28u : 0x0DD8u; break;
        case 0x0DD8u:
            vm->cpu.ip = 0x0DD8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(0xFFFFu));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DE0u; break;
        case 0x0DE0u:
            vm->cpu.ip = 0x0DE0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DE3u; break;
        case 0x0DE3u:
            vm->cpu.ip = 0x0DE3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x0DE6u; break;
        case 0x0DE6u:
            vm->cpu.ip = 0x0DE6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DE7u; break;
        case 0x0DE7u:
            vm->cpu.ip = 0x0DE7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DE8u; break;
        case 0x0DE8u:
            vm->cpu.ip = 0x0DE8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DECu; break;
        case 0x0DECu:
            vm->cpu.ip = 0x0DECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DEDu; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            st = pr_vm_call_far(vm, 0x0DF2u, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF2u:
            vm->cpu.ip = 0x0DF2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DF5u; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DF9u; break;
        case 0x0DF9u:
            vm->cpu.ip = 0x0DF9u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E28u : 0x0DFBu; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x0DFEu; break;
        case 0x0DFEu:
            vm->cpu.ip = 0x0DFEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DFFu; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            vm->cpu.di = (uint16_t)(0x0B45u);
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E04u; break;
        case 0x0E04u:
            vm->cpu.ip = 0x0E04u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E05u; break;
        case 0x0E05u:
            vm->cpu.ip = 0x0E05u;
            st = pr_vm_call_far(vm, 0x0E0Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0E0Cu; break;
        case 0x0E0Cu:
            vm->cpu.ip = 0x0E0Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E0Du; break;
        case 0x0E0Du:
            vm->cpu.ip = 0x0E0Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0E0Fu; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E10u; break;
        case 0x0E10u:
            vm->cpu.ip = 0x0E10u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E13u; break;
        case 0x0E13u:
            vm->cpu.ip = 0x0E13u;
            st = pr_vm_call_far(vm, 0x0E18u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E28u : 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0E20u; break;
        case 0x0E20u:
            vm->cpu.ip = 0x0E20u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0E24u; break;
        case 0x0E24u:
            vm->cpu.ip = 0x0E24u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E25u; break;
        case 0x0E25u:
            vm->cpu.ip = 0x0E25u;
            st = pr_vm_call_near(vm, 0x0E28u, 0x019Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E2Cu; break;
        case 0x0E2Cu:
            vm->cpu.ip = 0x0E2Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0E33u : 0x0E2Eu; break;
        case 0x0E2Eu:
            vm->cpu.ip = 0x0E2Eu;
            st = pr_vm_call_far(vm, 0x0E33u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E33u:
            vm->cpu.ip = 0x0E33u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0E35u; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0E36u; break;
        case 0x0E36u:
            vm->cpu.ip = 0x0E36u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_0b5b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_0b5b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
