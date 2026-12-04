#ifndef POOLRAD_RECOVERED_OVERLAY_U86_BESTOW_CURSE_2604_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_BESTOW_CURSE_2604_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2604_cpu;

typedef enum {
    PR_U86_2604_RETURNED = 0,
    PR_U86_2604_ARGUMENT,
    PR_U86_2604_CODE,
    PR_U86_2604_HOST_STOP,
    PR_U86_2604_TRANSFER,
    PR_U86_2604_CALLEE_STOP
} pr_u86_2604_status;

/* Called at +08C3 with the pushed +262D return pair, local string pointer,
 * four zero low bytes and the saved spell ID. The host supplies the effects
 * and RETF 0Eh. The caller resumes only when the host returns zero at
 * the expected CS:IP. Stops and transfers preserve the reached state. */
typedef int (*pr_u86_2604_host)(void *context, uint8_t *ram, size_t ram_size,
                                pr_u86_2604_cpu *cpu);

/* U86:2604 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat A20-off
 * RAM, initial SP 002Ah..FFFCh, immutable loaded code and literal.
 * Reached stack frames, including any host-relocated frame, must fit
 * within their SS offset range. CPU and context live outside RAM.
 * Reads live DS:681B. The +2624 binding must name raw StrLoad at :0B0B
 * in the loaded segment. Native dispatch, target effects, interrupts
 * and device state are outside this model. */
pr_u86_2604_status pr_u86_bestow_curse_2604_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2604_cpu *cpu,
    pr_u86_2604_host host, void *context);

#endif
