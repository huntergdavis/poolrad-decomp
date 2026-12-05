#ifndef POOLRAD_RECOVERED_OVERLAY_U86_SNAKE_CHARM_190F_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_SNAKE_CHARM_190F_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_190f_cpu;
typedef enum {
    PR_U86_190F_RETURNED = 0,
    PR_U86_190F_ARGUMENT,
    PR_U86_190F_CODE,
    PR_U86_190F_HOST_STOP,
    PR_U86_190F_TRANSFER,
    PR_U86_190F_CALLEE_STOP,
    PR_U86_190F_FRAME,
    PR_U86_190F_NODE_LIMIT
} pr_u86_190f_status;

/* Supplies the reached +08C3 worker effects and RETF 0Eh. */
typedef int (*pr_u86_190f_host)(void *context, uint8_t *ram, size_t size,
                                pr_u86_190f_cpu *cpu);

/* Flat 1 MiB A20-off RAM, immutable loaded code and literal, initial
 * SP 0028h..FFFCh. Stops at +193B before a non-null node beyond max_nodes.
 * The outer RETF uses the live SS:BP with BP <= FFFAh. */
pr_u86_190f_status pr_u86_snake_charm_190f_cpu(
    uint8_t *ram, size_t size, pr_u86_190f_cpu *cpu, unsigned max_nodes,
    pr_u86_190f_host host, void *context);

#endif
