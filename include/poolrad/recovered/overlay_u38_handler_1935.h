#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1935_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1935_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_1935_DISPATCH_006B = 0x006B,
    PR_U38_1935_FMT_0052 = 0x0052,
    PR_U38_1935_FMT_0025 = 0x0025,
    PR_U38_1935_STRLOAD_0B0B = 0x0B0B,
    PR_U38_1935_DISPLAY_16EC = 0x16EC
} pr_u38_1935_target;

typedef enum {
    PR_U38_1935_OK = 0,
    PR_U38_1935_ARGUMENT,
    PR_U38_1935_CALL_ABORT,
    PR_U38_1935_TRANSFER
} pr_u38_1935_status;

typedef int (*pr_u38_1935_call)(void *context, pr_u38_1935_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_1935_status pr_u38_handler_1935(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1935_call call, void *context);

#endif
