#ifndef POOLRAD_RECOVERED_OVERLAY_U86_CAUSE_LIGHT_WOUNDS_10A7_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_CAUSE_LIGHT_WOUNDS_10A7_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_10a7_cpu;

typedef enum {
    PR_U86_10A7_RETURNED = 0,
    PR_U86_10A7_ARGUMENT,
    PR_U86_10A7_CODE,
    PR_U86_10A7_HOST_STOP,
    PR_U86_10A7_TRANSFER,
    PR_U86_10A7_CALLEE_STOP,
    PR_U86_10A7_ROLL_LIMIT,
    PR_U86_10A7_DISPATCH_STOP
} pr_u86_10a7_status;

/* The host receives the +08C3 far frame and supplies the worker effects
 * and RETF 0Eh. Zero resumes only at the expected +10D9 continuation. */
typedef int (*pr_u86_10a7_host)(void *context, uint8_t *ram, size_t ram_size,
                               pr_u86_10a7_cpu *cpu);

/* U86:10a7 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0034h..FFFCh, immutable loaded code and literal,
 * nonwrapping reached frames, including after host changes. CPU/context
 * live outside RAM. The +10BD binding must be a loaded JMP at :004D to
 * +0E2E, using the raw dice chain's pinned SYSTEM binding. +10d0 names
 * raw StrLoad :0B0B. max_random_calls bounds that dice chain. Native
 * activation, worker effects and devices are outside this model. */
pr_u86_10a7_status pr_u86_cause_light_wounds_10a7_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_10a7_cpu *cpu, unsigned max_random_calls,
    pr_u86_10a7_host host, void *context);

#endif
