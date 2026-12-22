#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_05EB_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_05EB_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_05EB_CHECK_001F = 0x001F,
    PR_U38_05EB_DISPATCH_007F = 0x007F,
    PR_U38_05EB_LOAD_0767 = 0x0767
} pr_u38_05eb_target;

typedef enum {
    PR_U38_05EB_OK = 0,
    PR_U38_05EB_ARGUMENT,
    PR_U38_05EB_CALL_ABORT,
    PR_U38_05EB_TRANSFER
} pr_u38_05eb_status;

typedef int (*pr_u38_05eb_call)(void *context, pr_u38_05eb_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_05eb_status pr_u38_handler_05eb(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_05eb_call call, void *context);

#endif
