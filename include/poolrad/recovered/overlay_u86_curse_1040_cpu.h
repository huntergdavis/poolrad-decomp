#ifndef POOLRAD_RECOVERED_OVERLAY_U86_CURSE_1040_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_CURSE_1040_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_1040_cpu;

typedef enum {
    PR_U86_1040_RETURNED = 0,
    PR_U86_1040_ARGUMENT,
    PR_U86_1040_CODE,
    PR_U86_1040_HOST_STOP,
    PR_U86_1040_TRANSFER,
    PR_U86_1040_CALLEE_STOP
} pr_u86_1040_status;

/* Called at +0F4F with the +1067 far return pair, local string pointer,
 * and the selector returned by +23B7. The host supplies
 * effects and RETF 6. The caller resumes only when the host returns zero
 * at the expected CS:IP. Stops and transfers preserve reached state. */
typedef int (*pr_u86_1040_host)(void *context, uint8_t *ram, size_t ram_size,
                               pr_u86_1040_cpu *cpu);

/* U86:1040 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0020h..FFFCh, immutable code and literal, and
 * nonwrapping reached frames including after host changes. CPU and
 * context live outside RAM. +104E and +105E name raw :23B7 and :0B0B
 * respectively in their loaded segments. Native dispatch, downstream
 * effect behavior, interrupts and devices are outside this model. */
pr_u86_1040_status pr_u86_curse_1040_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1040_cpu *cpu,
    pr_u86_1040_host host, void *context);

#endif
