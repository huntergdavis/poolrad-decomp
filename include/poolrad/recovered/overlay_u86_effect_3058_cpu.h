#ifndef POOLRAD_RECOVERED_OVERLAY_U86_EFFECT_3058_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_EFFECT_3058_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_3058_cpu;

typedef enum {
    PR_U86_3058_RETURNED = 0,
    PR_U86_3058_ARGUMENT,
    PR_U86_3058_CODE,
    PR_U86_3058_HOST_STOP,
    PR_U86_3058_TRANSFER,
    PR_U86_3058_CALLEE_STOP,
    PR_U86_3058_ROLL_LIMIT,
    PR_U86_3058_DISPATCH_STOP
} pr_u86_3058_status;

/* The host receives the +08C3 far frame and supplies the worker effects
 * and RETF 0Eh. Zero resumes only at the expected +308E continuation. */
typedef int (*pr_u86_3058_host)(void *context, uint8_t *ram, size_t ram_size,
                               pr_u86_3058_cpu *cpu);

/* U86:3058 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0034h..FFFCh, immutable loaded code and literal,
 * nonwrapping reached frames, including after host changes. CPU/context
 * live outside RAM. The +306E binding must be a loaded JMP at :004D to
 * +0E2E, using the raw dice chain's pinned SYSTEM binding. +3085 names
 * raw StrLoad :0B0B. max_random_calls bounds that dice chain. Native
 * activation, worker effects and devices are outside this model. */
pr_u86_3058_status pr_u86_effect_3058_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_3058_cpu *cpu, unsigned max_random_calls,
    pr_u86_3058_host host, void *context);

#endif
