#include "poolrad/recovered/overlay_u25_entry0_2215.h"

pr_vm_status pr_u25_entry0_2215(pr_vm *vm)
{
    const pr_bus *bus = vm ? vm->bus : NULL;
    if (!bus || !bus->ram)
        return PR_VM_ERR_ARG;

    /* Empty Pascal frame, but the PUSH leaves a live word in memory. */
    pr_vm_push16(vm, vm->cpu.bp);
    vm->cpu.bp = vm->cpu.sp;
    vm->cpu.bp = pr_vm_pop16(vm);
    pr_vm_retf(vm, 0);
    return PR_VM_OK;
}
