#ifndef POOLRAD_RECOVERED_OVERLAY_U86_REMOVE_CURSE_2540_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_REMOVE_CURSE_2540_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_2540_cpu;

typedef enum {
    PR_U86_2540_RETURNED = 0,
    PR_U86_2540_ARGUMENT,
    PR_U86_2540_CODE,
    PR_U86_2540_HOST_STOP,
    PR_U86_2540_TRANSFER,
    PR_U86_2540_CALLEE_STOP,
    PR_U86_2540_FRAME,
    PR_U86_2540_ITEM_LIMIT
} pr_u86_2540_status;

typedef enum {
    PR_U86_2540_LOOKUP,
    PR_U86_2540_DISPLAY
} pr_u86_2540_boundary;

/* Supply the reached far-call effects and RETF 6/0Ah respectively.
 * A nonzero host result stops with the current CPU and RAM. */
typedef int (*pr_u86_2540_host)(void *context, pr_u86_2540_boundary boundary,
                                uint8_t *ram, size_t size, pr_u86_2540_cpu *cpu);

/* Post-far-CALL CPU14. Flat 1 MiB A20-off RAM, immutable loaded code and
 * literals, initial SP 002Eh..FFFCh. Stops at +25A1 before processing a
 * non-null item beyond max_items. The reached display needs SP >= 18
 * and a fitting SS:BP local, and outer RETF needs BP <= FFFAh. */
pr_u86_2540_status pr_u86_remove_curse_2540_cpu(
    uint8_t *ram, size_t size, pr_u86_2540_cpu *cpu, unsigned max_items,
    pr_u86_2540_host host, void *context);

#endif
