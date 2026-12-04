#ifndef POOLRAD_RECOVERED_OVERLAY_U86_CAUSE_DISEASE_234C_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_CAUSE_DISEASE_234C_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_234c_cpu;

typedef enum {
    PR_U86_234C_RETURNED = 0,
    PR_U86_234C_ARGUMENT,
    PR_U86_234C_CODE,
    PR_U86_234C_HOST_STOP,
    PR_U86_234C_TRANSFER,
    PR_U86_234C_CALLEE_STOP
} pr_u86_234c_status;

/* Called at +08C3 with the pushed +2375 return pair, local string pointer,
 * option bytes 0, 0, 1, 0 in stack order and the saved spell ID. The host supplies the effects
 * and RETF 0Eh. The caller resumes only when the host returns zero at
 * the expected CS:IP. Stops and transfers preserve the reached state. */
typedef int (*pr_u86_234c_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_234c_cpu *cpu);

/* U86:234C post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 0024h..FFFCh, immutable loaded code and literal.
 * Reached stack frames, including any host-relocated frame, must fit
 * within their SS offset range. CPU and context live outside RAM.
 * Reads live DS:681B. The +236C binding must name raw StrLoad at :0B0B
 * in the loaded segment. Native dispatch, target effects, interrupts
 * and device state are outside this model. */
pr_u86_234c_status pr_u86_cause_disease_234c_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_234c_cpu *cpu,
    pr_u86_234c_host host, void *context);

#endif
