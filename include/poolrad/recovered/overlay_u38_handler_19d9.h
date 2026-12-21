#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_19D9_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_19D9_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_19D9_PROBE_008E = 0x008E,
    PR_U38_19D9_GATED_APPEND_001F = 0x001F
} pr_u38_19d9_target;

typedef enum {
    PR_U38_19D9_OK = 0,
    PR_U38_19D9_ARGUMENT,
    PR_U38_19D9_CALL_ABORT,
    PR_U38_19D9_TRANSFER
} pr_u38_19d9_status;

typedef int (*pr_u38_19d9_call)(void *context, pr_u38_19d9_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_19d9_status pr_u38_handler_19d9(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_19d9_call call, void *context);

#endif