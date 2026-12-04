#ifndef POOLRAD_RECOVERED_OVERLAY_U7D_SCRIBE_09E7_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U7D_SCRIBE_09E7_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u7d_09e7_cpu;

typedef enum {
    PR_U7D_09E7_RETURNED = 0,
    PR_U7D_09E7_ARGUMENT,
    PR_U7D_09E7_CODE,
    PR_U7D_09E7_HOST_STOP,
    PR_U7D_09E7_TRANSFER,
    PR_U7D_09E7_CALLEE_STOP,
    PR_U7D_09E7_LIMIT,
    PR_U7D_09E7_PENDING_DISPATCH
} pr_u7d_09e7_status;

/* Reached original far frames at 0AB0 (consume, 0096:0043, RETF 0Ah),
 * 0AB9 (rest redraw, +05F0, RETF 2), and 0AD5 (announcement,
 * 0096:0048, RETF 0Ah). Zero resumes only at the expected CS:IP.
 * All stops leave reached state. Callback changes to live frame and
 * data operands persist. */
typedef int (*pr_u7d_09e7_host)(void *context, uint16_t site, uint8_t *ram,
                               size_t ram_size, pr_u7d_09e7_cpu *cpu);

/* Private post-CALL U7D:09E7. SS:[SP+4]/[SP+6] is the in/out flag
 * offset/segment, [SP+8]/[SP+0Ah] the member. AL returns the lookup.
 * Exactly 1 MiB flat A20-off RAM, initial SP 0040h..FFF4h, immutable
 * loaded code and literal, non-wrapping reached stack frames. CPU and
 * context live outside RAM. The node and slot budgets stop respectively
 * at 0A18 and 0A40 before the next node or slot's effects.
 * Composes StrLoad and the raw U86 +323D predicate via its live loaded
 * EA stub. An unresolved predicate binding stops at the pushed stub
 * frame (PENDING_DISPATCH). The overlay loader, interrupts and device
 * behavior are outside this profile. */
pr_u7d_09e7_status pr_u7d_scribe_09e7_cpu(uint8_t *ram, size_t ram_size,
                                         pr_u7d_09e7_cpu *cpu, size_t node_limit,
                                         size_t slot_limit, pr_u7d_09e7_host host,
                                         void *context);

#endif
