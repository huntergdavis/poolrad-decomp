#ifndef POOLRAD_RECOVERED_RESIDENT_00BA_GUARD_2686_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_00BA_GUARD_2686_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"
#include "poolrad/recovered/memory_bus.h"

typedef enum {
    PR_RES_2686_RETURNED = 0,
    PR_RES_2686_ARGUMENT,
    PR_RES_2686_CODE,
    PR_RES_2686_CALLEE_STOP,
    PR_RES_2686_TRANSFER
} pr_res_2686_status;

/* A reached far callee owns its effects and return frame. Return zero to
 * resume at the original continuation, or nonzero to stop at the reached state. */
typedef int (*pr_res_2686_call)(void *context, uint16_t site,
                                uint8_t *ram, pr_system_leaf_cpu *cpu);

/* Flat 1 MiB, A20 off. Enter at +2686 after the far call with readable,
 * immutable code slots and a nonwrapping stack frame (SP 0020h..FFF8h).
 * The callback may rebind registers and pointers but must return with a
 * nonwrapping stack for subsequent caller operations. The three call
 * boundaries are +2693 (target reset), +26B0 (StrLoad) and +26B6 (display). */
pr_res_2686_status pr_res_00ba_guard_2686_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
    pr_res_2686_call invoke, void *context);

/* Loaded, synchronous Guard: actual reset, SYSTEM StrLoad and timed display
 * on one EGA bus. Entry S in [017E,FFF8]; CS, DS, SS segment windows and
 * all reached flat character/linked-record and runtime operands must avoid
 * A0000..AFFFF. Immutable code/literal and call bindings, nonwrapping live
 * frames, no interrupts or side effects from observers. Inherits 1693's
 * supported display/device profile. No synthetic callee return values. */
pr_res_2686_status pr_res_00ba_guard_2686_composed(
    pr_bus *bus, size_t size, pr_system_leaf_cpu *cpu);
#endif
