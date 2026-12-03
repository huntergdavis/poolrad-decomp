#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_165D_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_165D_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"

typedef enum {
    PR_U38_165D_RETURNED = 0,
    PR_U38_165D_ARGUMENT,
    PR_U38_165D_CALLEE_STOP,
    PR_U38_165D_TRANSFER
} pr_u38_165d_status;

/* Enter +165D after a far call, with five argument words on SS. The
 * callback receives the live CS:1545 entry, including its return frame,
 * selector and record pointer. Zero means it applied the callee and its
 * RETF 6. Missing/failing callbacks or unexpected returns keep the state
 * at the reached boundary. Uses flat 1 MiB A20-off RAM. */
typedef int (*pr_u38_165d_call)(
    void *context, uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);

pr_u38_165d_status pr_u38_handler_165d_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context);

/* Same frame and callback contract as +165D, with selector four and
 * the +1671 entry and return addresses. Enter at IP 1671. */
pr_u38_165d_status pr_u38_handler_1671_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context);

/* Same frame and callback contract as +165D, with selector two and
 * the +1685 entry and return addresses. Enter at IP 1685. */
pr_u38_165d_status pr_u38_handler_1685_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context);

/* Same frame and callback contract as +165D. Enter at IP 170B with
 * selector FEh forwarded to +1545 and return IP 171B. */
pr_u38_165d_status pr_u38_handler_170b_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context);

#endif
