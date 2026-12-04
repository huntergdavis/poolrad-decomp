#ifndef POOLRAD_RECOVERED_OVERLAY_U86_BURNING_HANDS_1190_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_BURNING_HANDS_1190_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_1190_cpu;

typedef enum {
    PR_U86_1190_RETURNED = 0,
    PR_U86_1190_ARGUMENT,
    PR_U86_1190_CODE,
    PR_U86_1190_HOST_STOP,
    PR_U86_1190_TRANSFER,
    PR_U86_1190_CALLEE_STOP
} pr_u86_1190_status;

/* Called at +08c3 with the +11C0 far return pair, local string pointer,
 * flag 9, the class value, two zero low-byte options and the saved spell
 * ID. The host supplies effects and RETF 0Eh. The caller resumes only when the host returns zero
 * at the expected CS:IP. Stops and transfers preserve reached state. */
typedef int (*pr_u86_1190_host)(void *context, uint8_t *ram, size_t ram_size,
                               pr_u86_1190_cpu *cpu);

/* U86:1190 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0020h..FFFCh, immutable code and literal, and
 * nonwrapping reached frames including after host changes. CPU and
 * context live outside RAM. +11A4 and +11B7 name raw :26C2 and :0B0B
 * respectively in their loaded segments. Native dispatch, downstream
 * effect behavior, interrupts and devices are outside this model. */
pr_u86_1190_status pr_u86_burning_hands_1190_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1190_cpu *cpu,
    pr_u86_1190_host host, void *context);

#endif
