#ifndef POOLRAD_RECOVERED_OVERLAY_U86_PRAYER_24D6_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_PRAYER_24D6_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_24d6_cpu;

typedef enum {
    PR_U86_24D6_RETURNED = 0,
    PR_U86_24D6_ARGUMENT,
    PR_U86_24D6_CODE,
    PR_U86_24D6_HOST_STOP,
    PR_U86_24D6_TRANSFER,
    PR_U86_24D6_CALLEE_STOP
} pr_u86_24d6_status;

/* Called at +08C3 with the pushed +251A return pair, local string pointer,
 * three zero low bytes, the computed value and the saved spell ID. The host supplies the effects
 * and RETF 0Eh. The caller resumes only when the host returns zero at
 * the expected CS:IP. Stops and transfers preserve the reached state. */
typedef int (*pr_u86_24d6_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_24d6_cpu *cpu);

/* U86:24D6 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0024h..FFFCh, immutable loaded code and literal.
 * Reached stack frames, including any host-relocated frame, must fit
 * within their SS offset range. CPU and context live outside RAM.
 * Reads live DS:681B twice and composes class-value at +24E4. The +2511 binding must name raw StrLoad at :0B0B
 * in the loaded segment. Native dispatch, target effects, interrupts
 * and device state are outside this model. */
pr_u86_24d6_status pr_u86_prayer_24d6_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_24d6_cpu *cpu,
    pr_u86_24d6_host host, void *context);

#endif
