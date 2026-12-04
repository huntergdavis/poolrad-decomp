#ifndef POOLRAD_RECOVERED_OVERLAY_U86_MAGIC_MISSILE_1439_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_MAGIC_MISSILE_1439_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_1439_cpu;

typedef enum {
    PR_U86_1439_RETURNED = 0,
    PR_U86_1439_ARGUMENT,
    PR_U86_1439_CODE,
    PR_U86_1439_HOST_STOP,
    PR_U86_1439_TRANSFER,
    PR_U86_1439_CALLEE_STOP,
    PR_U86_1439_ROLL_LIMIT,
    PR_U86_1439_DISPATCH_STOP,
    PR_U86_1439_FRAME
} pr_u86_1439_status;

/* Synthetic +08C3 effects and RETF 0Eh. Continue only at the expected
 * +1489 return pair. Nonzero hook result stops at the reached state. */
typedef int (*pr_u86_1439_host)(void *context, uint8_t *ram, size_t ram_size,
                              pr_u86_1439_cpu *cpu);

/* U86:1439 post-far-CALL CPU14, no explicit arguments. Flat 1 MiB A20-off
 * RAM, immutable code and literal, initial SP 0034h..FFFCh, nonwrapping
 * reached frames. CPU and context live outside RAM. Composes relocated
 * class-value, latch/dice and StrLoad. Native loader, activation, damage
 * effects and devices are outside the verified scope. */
pr_u86_1439_status pr_u86_magic_missile_1439_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1439_cpu *cpu, unsigned max_random_calls,
    pr_u86_1439_host host, void *context);

#endif
