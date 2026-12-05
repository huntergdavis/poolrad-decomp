#ifndef POOLRAD_RECOVERED_OVERLAY_U86_ENLARGE_12A5_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_ENLARGE_12A5_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_12a5_cpu;

typedef enum {
    PR_U86_12A5_RETURNED = 0,
    PR_U86_12A5_ARGUMENT,
    PR_U86_12A5_CODE,
    PR_U86_12A5_HOST_STOP,
    PR_U86_12A5_TRANSFER,
    PR_U86_12A5_CALLEE_STOP,
    PR_U86_12A5_ROLL_LIMIT,
    PR_U86_12A5_FRAME
} pr_u86_12a5_status;

/* Hooks supply effects and cleanup for +007A pair (RETF 0Ch),
 * +16EC display (RETF 0Ch) and +0052 append (RETF 0Ch). Resume only
 * at the expected return CS:IP. Nonzero stops at reached state. */
typedef int (*pr_u86_12a5_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_12a5_cpu *cpu);

/* U86:12A5 post-far-CALL CPU14, no explicit arguments. Flat 1 MiB A20-off
 * RAM, immutable code and literal, initial SP 0040h..FFFCh. The roll path
 * requires at least 0030h at +1339 after any host changes. Reached SS frames
 * must be nonwrapping. CPU and host context live outside RAM.
 * Uses raw class-value, StrLoad and U86 +07D6 with relocated dependency code. Native C
 * integration, activation, actual pair/display/append effects and EGA are
 * outside the bounded model. */
pr_u86_12a5_status pr_u86_enlarge_12a5_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_12a5_cpu *cpu, unsigned max_random_calls,
    pr_u86_12a5_host host, void *context);

#endif
