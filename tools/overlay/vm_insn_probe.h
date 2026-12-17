/* Test-only shim for tools/overlay/verify_insn_vm.py. Never included by product code.
 *
 * verify_insn_vm.py compiles a COMMITTED lift_unit_vm.py body, unmodified, through a three-line
 * wrapper that includes poolrad/vm.h, then this header, then the body. The macro below replaces the
 * body's own dispatch-loop tick, so the same committed text gains two properties in the probe build:
 *
 *   1. it enters at the injected instruction: on the first tick of a run (steps == 0) the body's
 *      local `pc` is loaded from cpu.ip instead of staying at the entry constant;
 *   2. it publishes where it would go next: when the step budget stops the run, cpu.ip receives
 *      the next instruction's address, so the checker can compare the next CS:IP with the original.
 *
 * Nothing else changes: every instruction case, every helper and pr_vm itself are the product code.
 */
#ifndef POOLRAD_TOOLS_VM_INSN_PROBE_H
#define POOLRAD_TOOLS_VM_INSN_PROBE_H

#include "poolrad/vm.h"

static inline pr_vm_status pr_vm_insn_probe_tick(pr_vm *vm, uint16_t count, uint16_t *pc)
{
    pr_vm_status st;
    if (vm->steps == 0u) {
        *pc = vm->cpu.ip;
    }
    st = pr_vm_tick(vm, count);
    if (st != PR_VM_OK) {
        vm->cpu.ip = *pc;
    }
    return st;
}

/* Defined after the inline above, so the inline still calls the real pr_vm_tick. */
#define pr_vm_tick(vm, count) pr_vm_insn_probe_tick((vm), (count), &pc)

#endif
