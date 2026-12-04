#ifndef POOLRAD_RECOVERED_OVERLAY_U86_SHOCKING_GRASP_14C7_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_SHOCKING_GRASP_14C7_CPU_H

#include "poolrad/recovered/overlay_u9e_entry9_roll_latch_0e2e.h"

typedef pr_roll_chain_cpu pr_u86_14c7_cpu;

typedef enum {
    PR_U86_14C7_RETURNED = 0,
    PR_U86_14C7_ARGUMENT,
    PR_U86_14C7_CODE,
    PR_U86_14C7_HOST_STOP,
    PR_U86_14C7_TRANSFER,
    PR_U86_14C7_CALLEE_STOP,
    PR_U86_14C7_LIMIT,
    PR_U86_14C7_PENDING_DISPATCH
} pr_u86_14c7_status;

/* Called at the original +08C3 target-application entry after the
 * +1507 call pushes its return IP. Following the far return pair are
 * the string offset, string segment, flag, 16-bit sum, two zero low
 * bytes and the saved spell ID. Supply the reached effects and RETF 0Eh.
 * Zero resumes only at the expected CS:IP. All stops keep reached state. */
typedef int (*pr_u86_14c7_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_14c7_cpu *cpu);

/* U86:14C7 entered after a far call, no arguments. Exactly 1 MiB flat
 * A20-off RAM, initial SP 0034h..FFFCh; non-wrapping reached stack
 * frames, immutable loaded code and literal, CPU/context outside RAM.
 * Composes raw 26C2, 0E2E and StrLoad. The dice chain uses the live EA
 * binding for +0E2E and its existing SYSTEM profile and call budget.
 * Unresolved dice binding stops at the pushed stub frame. The overlay
 * loader, target application, interrupts and device effects are outside
 * this profile. */
pr_u86_14c7_status pr_u86_shocking_grasp_14c7_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_14c7_cpu *cpu, unsigned max_system_calls,
    pr_u86_14c7_host host, void *context);

#endif
