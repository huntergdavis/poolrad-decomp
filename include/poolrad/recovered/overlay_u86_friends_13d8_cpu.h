#ifndef POOLRAD_RECOVERED_OVERLAY_U86_FRIENDS_13D8_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_FRIENDS_13D8_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_13d8_cpu;

typedef enum {
    PR_U86_13D8_RETURNED = 0,
    PR_U86_13D8_ARGUMENT,
    PR_U86_13D8_CODE,
    PR_U86_13D8_HOST_STOP,
    PR_U86_13D8_TRANSFER,
    PR_U86_13D8_CALLEE_STOP,
    PR_U86_13D8_ROLL_LIMIT,
    PR_U86_13D8_DISPATCH_STOP,
    PR_U86_13D8_FRAME
} pr_u86_13d8_status;

/* At +08C3 the host supplies worker effects and RETF 0Eh.
 * A nonzero host result stops at the reached CPU and RAM state. */
typedef int (*pr_u86_13d8_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_13d8_cpu *cpu);

/* U86:13D8 post-far-CALL CPU14, no explicit args. Flat 1 MiB A20-off
 * RAM, immutable loaded code and literal, initial SP 0034h..FFFCh.
 * The outer return uses the live SS:BP (BP <= FFFAh after the host).
 * Native loading, activation, worker effects and display are outside scope. */
pr_u86_13d8_status pr_u86_friends_13d8_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_13d8_cpu *cpu, unsigned max_random_calls,
    pr_u86_13d8_host host, void *context);

#endif
