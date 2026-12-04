#ifndef POOLRAD_RECOVERED_OVERLAY_U86_REDUCE_136E_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_REDUCE_136E_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_136e_cpu;

typedef enum {
    PR_U86_136E_RETURNED = 0,
    PR_U86_136E_ARGUMENT,
    PR_U86_136E_CODE,
    PR_U86_136E_HOST_STOP,
    PR_U86_136E_TRANSFER,
    PR_U86_136E_CALLEE_STOP,
    PR_U86_136E_FRAME
} pr_u86_136e_status;

typedef enum {
    PR_U86_136E_SAVE,
    PR_U86_136E_LOOKUP,
    PR_U86_136E_DISPLAY
} pr_u86_136e_boundary;

/* Supply the reached far-call effects and RETF 8/6/0Ch respectively.
 * A nonzero host result stops with the current CPU and RAM. */
typedef int (*pr_u86_136e_host)(void *context, pr_u86_136e_boundary boundary,
                                uint8_t *ram, size_t size, pr_u86_136e_cpu *cpu);

/* Post-far-CALL CPU14, no explicit args. Flat 1 MiB A20-off RAM, immutable
 * loaded code and literal, initial SP 0028h..FFFCh. Reached lookup needs
 * SP >= 10, reached display preparation needs SP >= 16 and BP >= 17,
 * and the outer return needs BP <= FFFAh. Reached frames use live SS.
 * Native loading, activation, effect removal and display are external. */
pr_u86_136e_status pr_u86_reduce_136e_cpu(
    uint8_t *ram, size_t size, pr_u86_136e_cpu *cpu, pr_u86_136e_host host, void *context);

#endif
