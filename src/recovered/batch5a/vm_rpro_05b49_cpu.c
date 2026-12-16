#include "poolrad/recovered/batch5a_vm.h"

/* RPRO_05B49: canonical_seg=0x0464 entry=0x1509 reachable_end=0x1596 (141 code B, 141 bound B) */
pr_vm_status pr_vm_body_rpro_05b49(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1509u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1509u:
            vm->cpu.ip = 0x1509u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x150Au; break;
        case 0x150Au:
            vm->cpu.ip = 0x150Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x150Cu; break;
        case 0x150Cu:
            vm->cpu.ip = 0x150Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x150Fu; break;
        case 0x150Fu:
            vm->cpu.ip = 0x150Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1512u; break;
        case 0x1512u:
            vm->cpu.ip = 0x1512u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25F3u))));
            pc = 0x1516u; break;
        case 0x1516u:
            vm->cpu.ip = 0x1516u;
            vm->cpu.cx = (uint16_t)(0x000Eu);
            pc = 0x1519u; break;
        case 0x1519u:
            vm->cpu.ip = 0x1519u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x151Bu; break;
        case 0x151Bu:
            vm->cpu.ip = 0x151Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x151Eu; break;
        case 0x151Eu:
            vm->cpu.ip = 0x151Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1521u; break;
        case 0x1521u:
            vm->cpu.ip = 0x1521u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25F1u))));
            pc = 0x1525u; break;
        case 0x1525u:
            vm->cpu.ip = 0x1525u;
            vm->cpu.cx = (uint16_t)(0x000Au);
            pc = 0x1528u; break;
        case 0x1528u:
            vm->cpu.ip = 0x1528u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x152Au; break;
        case 0x152Au:
            vm->cpu.ip = 0x152Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x152Du; break;
        case 0x152Du:
            vm->cpu.ip = 0x152Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1530u; break;
        case 0x1530u:
            vm->cpu.ip = 0x1530u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25EFu))));
            pc = 0x1534u; break;
        case 0x1534u:
            vm->cpu.ip = 0x1534u;
            vm->cpu.cx = (uint16_t)(0x0006u);
            pc = 0x1537u; break;
        case 0x1537u:
            vm->cpu.ip = 0x1537u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1539u; break;
        case 0x1539u:
            vm->cpu.ip = 0x1539u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x153Cu; break;
        case 0x153Cu:
            vm->cpu.ip = 0x153Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x153Fu; break;
        case 0x153Fu:
            vm->cpu.ip = 0x153Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25EDu))));
            pc = 0x1543u; break;
        case 0x1543u:
            vm->cpu.ip = 0x1543u;
            vm->cpu.cx = (uint16_t)(0x0002u);
            pc = 0x1546u; break;
        case 0x1546u:
            vm->cpu.ip = 0x1546u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1548u; break;
        case 0x1548u:
            vm->cpu.ip = 0x1548u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x154Bu; break;
        case 0x154Bu:
            vm->cpu.ip = 0x154Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x154Eu; break;
        case 0x154Eu:
            vm->cpu.ip = 0x154Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25EBu))));
            pc = 0x1552u; break;
        case 0x1552u:
            vm->cpu.ip = 0x1552u;
            vm->cpu.cx = (uint16_t)(0x0002u);
            pc = 0x1555u; break;
        case 0x1555u:
            vm->cpu.ip = 0x1555u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1557u; break;
        case 0x1557u:
            vm->cpu.ip = 0x1557u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x155Au; break;
        case 0x155Au:
            vm->cpu.ip = 0x155Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x155Du; break;
        case 0x155Du:
            vm->cpu.ip = 0x155Du;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25E9u))));
            pc = 0x1561u; break;
        case 0x1561u:
            vm->cpu.ip = 0x1561u;
            vm->cpu.cx = (uint16_t)(0x0006u);
            pc = 0x1564u; break;
        case 0x1564u:
            vm->cpu.ip = 0x1564u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1566u; break;
        case 0x1566u:
            vm->cpu.ip = 0x1566u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1569u; break;
        case 0x1569u:
            vm->cpu.ip = 0x1569u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x156Cu; break;
        case 0x156Cu:
            vm->cpu.ip = 0x156Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25E7u))));
            pc = 0x1570u; break;
        case 0x1570u:
            vm->cpu.ip = 0x1570u;
            vm->cpu.cx = (uint16_t)(0x000Au);
            pc = 0x1573u; break;
        case 0x1573u:
            vm->cpu.ip = 0x1573u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1575u; break;
        case 0x1575u:
            vm->cpu.ip = 0x1575u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1578u; break;
        case 0x1578u:
            vm->cpu.ip = 0x1578u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x157Bu; break;
        case 0x157Bu:
            vm->cpu.ip = 0x157Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x25E5u))));
            pc = 0x157Fu; break;
        case 0x157Fu:
            vm->cpu.ip = 0x157Fu;
            vm->cpu.cx = (uint16_t)(0x000Eu);
            pc = 0x1582u; break;
        case 0x1582u:
            vm->cpu.ip = 0x1582u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1584u; break;
        case 0x1584u:
            vm->cpu.ip = 0x1584u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1587u; break;
        case 0x1587u:
            vm->cpu.ip = 0x1587u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x158Au; break;
        case 0x158Au:
            vm->cpu.ip = 0x158Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x158Du; break;
        case 0x158Du:
            vm->cpu.ip = 0x158Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1590u; break;
        case 0x1590u:
            vm->cpu.ip = 0x1590u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1592u; break;
        case 0x1592u:
            vm->cpu.ip = 0x1592u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1593u; break;
        case 0x1593u:
            vm->cpu.ip = 0x1593u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_rpro_05b49(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_rpro_05b49(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
