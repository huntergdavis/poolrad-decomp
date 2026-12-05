#ifndef POOLRAD_RECOVERED_OVERLAY_U86_SLOW_POISON_185B_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_SLOW_POISON_185B_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_185b_cpu;

typedef enum {
    PR_U86_185B_RETURNED = 0,
    PR_U86_185B_ARGUMENT,
    PR_U86_185B_CODE,
    PR_U86_185B_HOST_STOP,
    PR_U86_185B_TRANSFER,
    PR_U86_185B_CALLEE_STOP,
    PR_U86_185B_FRAME
} pr_u86_185b_status;

typedef enum {
    PR_U86_185B_LOOKUP,
    PR_U86_185B_WORKER,
    PR_U86_185B_DISPATCH,
    PR_U86_185B_APPEND
} pr_u86_185b_boundary;

/* Supply the reached far-call effects and RETF 0Ah/0Eh/0Ch/0Ch respectively.
 * A nonzero host result stops with the current CPU and RAM. */
typedef int (*pr_u86_185b_host)(void *context, pr_u86_185b_boundary boundary,
                                uint8_t *ram, size_t size, pr_u86_185b_cpu *cpu);

/* Post-far-CALL CPU14. Flat 1 MiB A20-off RAM, immutable loaded code and
 * literal, initial SP 002Ch..FFFCh. Reached message setup needs SP >= 22
 * and BP >= 20. Dispatch and append each need SP >= 16 before pushes.
 * The outer RETF uses live SS:BP with BP <= FFFAh. */
pr_u86_185b_status pr_u86_slow_poison_185b_cpu(
    uint8_t *ram, size_t size, pr_u86_185b_cpu *cpu, pr_u86_185b_host host, void *context);

#endif
