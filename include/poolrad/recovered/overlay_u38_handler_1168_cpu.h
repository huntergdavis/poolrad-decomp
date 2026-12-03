#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1168_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1168_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"

typedef enum {
    PR_U38_1168_EFFECT_1344,
    PR_U38_1168_LOAD_PIECES_0767
} pr_u38_1168_target;

typedef struct {
    unsigned heap_steps;
    size_t links;
    unsigned lookup_loopbacks;
    void *context;
    /* Entered with the original far-call frame. Zero means the host
     * applied the callee's effects, RETF and argument cleanup. */
    int (*call)(void *context, pr_u38_1168_target target,
                uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);
} pr_u38_1168_io;

typedef enum {
    PR_U38_1168_RETURNED = 0,
    PR_U38_1168_ARGUMENT,
    PR_U38_1168_CODE,
    PR_U38_1168_CALLEE_STOP,
    PR_U38_1168_TRANSFER
} pr_u38_1168_status;

/* Enter at 1168 after the far call with the five argument words stacked.
 * Flat 1 MiB A20-off RAM, immutable loaded code and nonwrapping callee
 * frames under the +001F contract. Missing or failing host calls leave
 * CPU and RAM at that boundary. CODE stops at an invalid loaded append
 * stub with its argument words on the stack. No state is rolled back. */
pr_u38_1168_status pr_u38_handler_1168_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1168_io *io);

#endif
