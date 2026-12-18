#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1BA8_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1BA8_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_1BA8_DISPATCH_002A = 0x002A,
    PR_U38_1BA8_ZERO_TEST_23B7 = 0x23B7,
    PR_U38_1BA8_ROLL_0043 = 0x0043,
    PR_U38_1BA8_ROLL_0048 = 0x0048,
    PR_U38_1BA8_STRLOAD_0B0B = 0x0B0B,
    PR_U38_1BA8_DISPLAY_0084 = 0x0084
} pr_u38_1ba8_target;

typedef enum {
    PR_U38_1BA8_OK = 0,
    PR_U38_1BA8_ARGUMENT,
    PR_U38_1BA8_CALL_ABORT,
    PR_U38_1BA8_TRANSFER
} pr_u38_1ba8_status;

typedef int (*pr_u38_1ba8_call)(void *context, pr_u38_1ba8_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_1ba8_status pr_u38_handler_1ba8(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1ba8_call call, void *context);

#endif
