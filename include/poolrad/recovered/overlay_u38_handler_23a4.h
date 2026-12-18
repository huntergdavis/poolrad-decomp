#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_23A4_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_23A4_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_23A4_HELPER_2122 = 0x2122
} pr_u38_23a4_target;

typedef enum {
    PR_U38_23A4_OK = 0,
    PR_U38_23A4_ARGUMENT,
    PR_U38_23A4_CALL_ABORT,
    PR_U38_23A4_TRANSFER
} pr_u38_23a4_status;

typedef int (*pr_u38_23a4_call)(void *context, pr_u38_23a4_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_23a4_status pr_u38_handler_23a4(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_23a4_call call, void *context);

#endif
