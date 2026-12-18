#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1086_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1086_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_1086_OK = 0,
    PR_U38_1086_ARGUMENT,
    PR_U38_1086_CALL_ABORT
} pr_u38_1086_status;

/* Enter the distinct +0FAC callee before its instructions with the
 * original PUSH CS/near-CALL frame. On success this model applies RETF 6. */
typedef int (*pr_u38_1086_dispatch)(void *context, uint8_t *ram,
                                    size_t ram_size, pr_u38_101d_cpu *cpu);

/* Complete reachable wrapper at U38 +1086. select_target handles the
 * resident far call made by each composed +101D target-selection call. */
pr_u38_1086_status pr_u38_handler_1086(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_101d_select select_target, pr_u38_1086_dispatch dispatch,
    void *context);

#endif
