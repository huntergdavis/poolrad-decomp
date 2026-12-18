#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_16BB_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_16BB_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_16BB_CHECK_15EB = 0x15EB
} pr_u38_16bb_target;

typedef enum {
    PR_U38_16BB_OK = 0,
    PR_U38_16BB_ARGUMENT,
    PR_U38_16BB_CALL_ABORT,
    PR_U38_16BB_TRANSFER
} pr_u38_16bb_status;

typedef int (*pr_u38_16bb_call)(void *context, pr_u38_16bb_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_16bb_status pr_u38_handler_16bb(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_16bb_call call, void *context);

#endif
