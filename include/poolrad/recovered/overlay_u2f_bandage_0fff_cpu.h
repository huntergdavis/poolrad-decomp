#ifndef POOLRAD_RECOVERED_OVERLAY_U2F_BANDAGE_0FFF_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U2F_BANDAGE_0FFF_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

typedef enum {
    PR_U2F_BANDAGE_RETURNED = 0,
    PR_U2F_BANDAGE_ARGUMENT,
    PR_U2F_BANDAGE_CODE,
    PR_U2F_BANDAGE_CALLEE_STOP,
    PR_U2F_BANDAGE_TRANSFER,
    PR_U2F_BANDAGE_LIMIT,
    PR_U2F_BANDAGE_FRAME
} pr_u2f_bandage_status;

typedef int (*pr_u2f_bandage_display)(void *context, uint8_t *ram, size_t size,
                                     pr_system_leaf_cpu *cpu);

/* Loaded +0FFF; far frame with a mode byte in one argument word (RETF 2).
 * Flat A20-off RAM, immutable code and reached nonwrapping frames.
 * The display receives the live relocated :16EC frame. Return zero after
 * effects and RETF 0Ch, or nonzero to stop at the reached state. Null
 * display stops at the same boundary. A changed continuation transfers.
 * max_members stops at +1021 before visiting the next non-null member.
 */
pr_u2f_bandage_status pr_u2f_bandage_0fff_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, size_t max_members,
    pr_u2f_bandage_display display, void *context);

#endif
