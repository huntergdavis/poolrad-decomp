#ifndef POOLRAD_RECOVERED_OVERLAY_U86_CURE_LIGHT_WOUNDS_106B_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_CURE_LIGHT_WOUNDS_106B_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_106b_cpu;

typedef enum {
    PR_U86_106B_RETURNED = 0,
    PR_U86_106B_ARGUMENT,
    PR_U86_106B_CODE,
    PR_U86_106B_HOST_STOP,
    PR_U86_106B_TRANSFER,
    PR_U86_106B_CALLEE_STOP,
    PR_U86_106B_ROLL_LIMIT,
    PR_U86_106B_DISPATCH_STOP,
    PR_U86_106B_FRAME
} pr_u86_106b_status;

/* At +0089, the host supplies U9E +175D effects and RETF 8.
 * At +234A, it supplies resident feedback and RETF 4. Resume only at the
 * expected return CS:IP. A nonzero host result stops at reached state. */
typedef int (*pr_u86_106b_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_106b_cpu *cpu);

/* U86:106B post-far-CALL CPU14 with no explicit args. Flat 1 MiB A20-off
 * RAM, immutable loaded code, initial SP 0028h..FFFCh. CPU and context are
 * outside RAM. Uses live relocated far operands and loaded U9E dice stub.
 * A host may change registers and RAM, including DS, SS and SP. Reached
 * refresh and outer return frames must fit within their SS offset range.
 * The refresh path rereads DS:6C95/97 after the effect host returns.
 * Native loading, activation, healing, feedback and EGA are outside scope. */
pr_u86_106b_status pr_u86_cure_light_wounds_106b_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_106b_cpu *cpu, unsigned max_random_calls,
    pr_u86_106b_host host, void *context);

#endif
