#ifndef POOLRAD_RECOVERED_OVERLAY_U86_HEALING_2FD0_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_HEALING_2FD0_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2fd0_cpu;

typedef enum {
    PR_U86_2FD0_RETURNED = 0,
    PR_U86_2FD0_ARGUMENT,
    PR_U86_2FD0_CODE,
    PR_U86_2FD0_HOST_STOP,
    PR_U86_2FD0_TRANSFER,
    PR_U86_2FD0_CALLEE_STOP,
    PR_U86_2FD0_ROLL_LIMIT,
    PR_U86_2FD0_DISPATCH_STOP,
    PR_U86_2FD0_FRAME
} pr_u86_2fd0_status;

/* At +0089 the host supplies U9E +175D effects and RETF 8. At +1FEB
 * it supplies resident display and RETF 0Ah. Resume only at the expected
 * return CS:IP. A nonzero host result stops at reached state. */
typedef int (*pr_u86_2fd0_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_2fd0_cpu *cpu);

/* U86:2FD0 post-far-CALL CPU14, no explicit args. Flat 1 MiB A20-off RAM,
 * immutable loaded code and literal, initial SP 0034h..FFFCh. CPU and
 * context are outside RAM. Compose live relocated dice and StrLoad calls.
 * The effect host may change DS, SS, BP and SP. The success branch rereads
 * DS:6C95/97 and uses the reached SS:BP and SP. Reached stack frames
 * must fit within their SS offset ranges. Native loading, activation,
 * healing, display and EGA are outside scope. */
pr_u86_2fd0_status pr_u86_healing_2fd0_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2fd0_cpu *cpu, unsigned max_random_calls,
    pr_u86_2fd0_host host, void *context);

#endif
