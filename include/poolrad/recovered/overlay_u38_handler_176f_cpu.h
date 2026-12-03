#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_176F_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_176F_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"

typedef enum {
    PR_U38_176F_RETURNED = 0,
    PR_U38_176F_ARGUMENT,
    PR_U38_176F_CALLEE_STOP,
    PR_U38_176F_TRANSFER
} pr_u38_176f_status;

/* Receives the original far-call entry and return frame. Return zero
 * after applying the callee, including its far return and cleanup. */
typedef int (*pr_u38_176f_call)(void *context, uint16_t call_site,
                               uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);

/* Enter at +176F with the far return and five argument words stacked.
 * Flat 1 MiB A20-off RAM, immutable relocated call sites and literal,
 * nonwrapping far-return frames, and separate CPU/RAM storage. StrLoad
 * and resident +2637 execute through their raw C models. Other callees
 * enter the host or stop at the original frame. Stops preserve effects. */
pr_u38_176f_status pr_u38_handler_176f_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_176f_call call, void *context);

#endif
