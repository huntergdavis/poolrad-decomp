#ifndef POOLRAD_RECOVERED_OVERLAY_U25_ITEM_LOSS_1DF0_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U25_ITEM_LOSS_1DF0_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u25_1df0_cpu;
typedef enum {
    PR_U25_1DF0_RETURNED = 0,
    PR_U25_1DF0_ARGUMENT,
    PR_U25_1DF0_CODE,
    PR_U25_1DF0_HOST_STOP,
    PR_U25_1DF0_TRANSFER,
    PR_U25_1DF0_CALLEE_STOP,
    PR_U25_1DF0_ROLL_LIMIT,
    PR_U25_1DF0_DISPATCH_STOP,
    PR_U25_1DF0_FRAME,
    PR_U25_1DF0_ITEM_LIMIT
} pr_u25_1df0_status;

/* Supply the reached :1509 removal effects and RETF 8. */
typedef int (*pr_u25_1df0_host)(void *context, uint8_t *ram, size_t size,
                                pr_u25_1df0_cpu *cpu);

/* Post-far-CALL CPU14, member far pointer then chance byte in a stack word.
 * Flat 1 MiB A20-off RAM, immutable loaded code, initial SP 0034h..FFF6h.
 * Reached dice setup needs SP >= 40, removal needs SP >= 12, and live
 * BP after calls must be 0009h..FFF4h. Stop before a non-null item beyond
 * max_items. The caller composes one raw Random call per percentage roll. */
pr_u25_1df0_status pr_u25_item_loss_1df0_cpu(
    uint8_t *ram, size_t size, pr_u25_1df0_cpu *cpu, unsigned max_items,
    pr_u25_1df0_host host, void *context);

#endif
