#ifndef POOLRAD_RECOVERED_OVERLAY_U86_READING_MESSAGE_30A2_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_READING_MESSAGE_30A2_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_30a2_cpu;

typedef enum {
    PR_U86_30A2_RETURNED = 0,
    PR_U86_30A2_ARGUMENT,
    PR_U86_30A2_CODE,
    PR_U86_30A2_HOST_STOP,
    PR_U86_30A2_TRANSFER,
    PR_U86_30A2_CALLEE_STOP
} pr_u86_30a2_status;

/* Called at +08C3 with the pushed +30CB return pair, local string pointer,
 * option low bytes FFh, 1, 0 and 0 in push order, and the saved spell ID.
 * The host supplies the effects and RETF 0Eh. The caller resumes only
 * when the host returns zero at the expected CS:IP. Stops and transfers
 * preserve the reached state. */
typedef int (*pr_u86_30a2_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_30a2_cpu *cpu);

/* U86:30A2 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0024h..FFFCh, immutable loaded code and literal.
 * Reached stack frames, including any host-relocated frame, must fit
 * within their SS offset range. CPU and context live outside RAM.
 * Reads live DS:681B. The +30C2 binding must name raw StrLoad at :0B0B
 * in the loaded segment. Native dispatch, target effects, interrupts
 * and device state are outside this model. */
pr_u86_30a2_status pr_u86_reading_message_30a2_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_30a2_cpu *cpu,
    pr_u86_30a2_host host, void *context);

#endif
