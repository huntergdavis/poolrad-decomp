#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_14EB_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_14EB_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_14EB_CHECK_001F = 0x001F,
    PR_U38_14EB_DISPATCH_0089 = 0x0089,
    PR_U38_14EB_ACTION_234A = 0x234A
} pr_u38_14eb_target;

typedef enum {
    PR_U38_14EB_OK = 0,
    PR_U38_14EB_ARGUMENT,
    PR_U38_14EB_CALL_ABORT,
    PR_U38_14EB_TRANSFER
} pr_u38_14eb_status;

typedef int (*pr_u38_14eb_call)(void *context, pr_u38_14eb_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_14eb_status pr_u38_handler_14eb(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_14eb_call call, void *context);

#endif
