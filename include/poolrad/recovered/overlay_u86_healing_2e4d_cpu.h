#ifndef POOLRAD_RECOVERED_OVERLAY_U86_HEALING_2E4D_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_HEALING_2E4D_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2e4d_cpu;

typedef enum {
    PR_U86_2E4D_RETURNED = 0,
    PR_U86_2E4D_ARGUMENT,
    PR_U86_2E4D_CODE,
    PR_U86_2E4D_HOST_STOP,
    PR_U86_2E4D_TRANSFER,
    PR_U86_2E4D_CALLEE_STOP,
    PR_U86_2E4D_ROLL_LIMIT,
    PR_U86_2E4D_DISPATCH_STOP,
    PR_U86_2E4D_FRAME
} pr_u86_2e4d_status;

/* Synthetic host returns at +006B lookup (RETF 6), +002A removal
 * (RETF 0Ah), local +228A disease (plain RETF), +0089 healing (RETF 8),
 * and +1FEB display (RETF 0Ah). Resume only at the expected CS:IP.
 * Nonzero hook result stops at reached state. */
typedef int (*pr_u86_2e4d_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_2e4d_cpu *cpu);

/* U86:2E4D post-far-CALL CPU14, no explicit arguments. Flat 1 MiB A20-off
 * RAM, immutable code and literal, initial SP 0040h..FFFCh. CPU and
 * context live outside RAM. Uses raw relocated dice and StrLoad.
 * Reached SS frames after host changes must be nonwrapping, with SP at
 * least 0028h at +2E91. Native activation and helper effects unverified. */
pr_u86_2e4d_status pr_u86_healing_2e4d_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2e4d_cpu *cpu, unsigned max_random_calls,
    pr_u86_2e4d_host host, void *context);

#endif
