#ifndef POOLRAD_RECOVERED_OVERLAY_U86_RESTORATION_2C43_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_RESTORATION_2C43_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2c43_cpu;

typedef enum {
    PR_U86_2C43_RETURNED = 0,
    PR_U86_2C43_ARGUMENT,
    PR_U86_2C43_CODE,
    PR_U86_2C43_HOST_STOP,
    PR_U86_2C43_TRANSFER,
    PR_U86_2C43_CALLEE_STOP,
    PR_U86_2C43_SCAN_LIMIT,
    PR_U86_2C43_FRAME
} pr_u86_2c43_status;

/* Synthetic host effects and cleanup at eligibility +2F57 (RETF 6),
 * refresh stub +0025 (RETF 4), and display +16EC (RETF 0Ch).
 * Resume only at the expected CS:IP. Nonzero stops at reached state. */
typedef int (*pr_u86_2c43_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_2c43_cpu *cpu);

/* U86:2C43 post-far-CALL CPU14, no arguments. Flat 1 MiB A20-off RAM,
 * immutable code and literal, initial SP 0030h..FFFCh, nonwrapping
 * reached frames. CPU and host context live outside RAM. Class scan
 * allows eight iterations, and reads the retained frame index if none
 * qualifies. Uses raw StrLoad. Native activation and host effects
 * are outside the bounded model. */
pr_u86_2c43_status pr_u86_restoration_2c43_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2c43_cpu *cpu,
    pr_u86_2c43_host host, void *context);

#endif
