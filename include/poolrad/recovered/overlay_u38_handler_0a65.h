#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_0A65_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_0A65_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_0A65_STRLOAD_0B0B = 0x0B0B,
    PR_U38_0A65_DISPLAY_16EC = 0x16EC,
    PR_U38_0A65_RECALC_0BB8 = 0x0BB8,
    PR_U38_0A65_ACTIVE_09E3 = 0x09E3
} pr_u38_0a65_target;

typedef enum {
    PR_U38_0A65_OK = 0,
    PR_U38_0A65_ARGUMENT,
    PR_U38_0A65_CALL_ABORT,
    PR_U38_0A65_TRANSFER
} pr_u38_0a65_status;

typedef int (*pr_u38_0a65_call)(void *context, pr_u38_0a65_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_0a65_status pr_u38_handler_0a65(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_0a65_call call, void *context);

#endif
