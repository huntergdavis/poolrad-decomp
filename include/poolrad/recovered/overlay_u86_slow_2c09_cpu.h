#ifndef POOLRAD_RECOVERED_OVERLAY_U86_SLOW_2C09_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_SLOW_2C09_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2c09_cpu;

typedef enum {
    PR_U86_2C09_RETURNED = 0,
    PR_U86_2C09_ARGUMENT,
    PR_U86_2C09_CODE,
    PR_U86_2C09_HOST_STOP,
    PR_U86_2C09_TRANSFER,
    PR_U86_2C09_CALLEE_STOP
} pr_u86_2c09_status;

/* Called at +2764 with the +2C33 far return pair, local string pointer,
 * the selector returned by +23B7, and effect key 27h. The host supplies
 * effects and RETF 8. The caller resumes only when the host returns zero
 * at the expected CS:IP. Stops and transfers preserve reached state. */
typedef int (*pr_u86_2c09_host)(void *context, uint8_t *ram, size_t ram_size,
                               pr_u86_2c09_cpu *cpu);

/* U86:2C09 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0020h..FFFCh, immutable code and literal, and
 * nonwrapping reached frames including after host changes. CPU and
 * context live outside RAM. +2C1A and +2C2A name raw :23B7 and :0B0B
 * respectively in their loaded segments. Native dispatch, downstream
 * effect behavior, interrupts and devices are outside this model. */
pr_u86_2c09_status pr_u86_slow_2c09_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2c09_cpu *cpu,
    pr_u86_2c09_host host, void *context);

#endif
