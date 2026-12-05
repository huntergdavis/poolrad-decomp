#ifndef POOLRAD_RECOVERED_OVERLAY_U86_CHARM_PERSON_11DD_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_CHARM_PERSON_11DD_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_11dd_cpu;

typedef enum {
    PR_U86_11DD_RETURNED = 0,
    PR_U86_11DD_ARGUMENT,
    PR_U86_11DD_CODE,
    PR_U86_11DD_HOST_STOP,
    PR_U86_11DD_TRANSFER,
    PR_U86_11DD_CALLEE_STOP,
    PR_U86_11DD_FRAME
} pr_u86_11dd_status;

typedef enum {
    PR_U86_11DD_DISPLAY,
    PR_U86_11DD_WORKER,
    PR_U86_11DD_LOOKUP,
    PR_U86_11DD_DISPATCH
} pr_u86_11dd_boundary;

/* Supply the reached far-call effects and RETF 0Ch/0Eh/0Ah/0Ch respectively.
 * A nonzero host result stops with the current CPU and RAM. */
typedef int (*pr_u86_11dd_host)(void *context, pr_u86_11dd_boundary boundary,
                                uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu);

/* Post-far-CALL CPU14, flat 1 MiB A20-off RAM, immutable loaded code
 * and literals, initial SP 0030h..FFFCh. Reached message setup needs
 * SP >= 20 and BP >= 19, lookup SP >= 14 and BP >= 8, dispatch
 * SP >= 16 and BP >= 4. Outer RETF uses live BP <= FFFAh. */
pr_u86_11dd_status pr_u86_charm_person_11dd_cpu(
    uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu, pr_u86_11dd_host host, void *context);

#endif
