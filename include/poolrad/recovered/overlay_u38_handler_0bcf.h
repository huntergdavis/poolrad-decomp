#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_0BCF_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_0BCF_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_0BCF_FMT_0025 = 0x0025
} pr_u38_0bcf_target;

typedef enum {
    PR_U38_0BCF_OK = 0,
    PR_U38_0BCF_ARGUMENT,
    PR_U38_0BCF_CALL_ABORT,
    PR_U38_0BCF_TRANSFER
} pr_u38_0bcf_status;

typedef int (*pr_u38_0bcf_call)(void *context, pr_u38_0bcf_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_0bcf_status pr_u38_handler_0bcf(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_0bcf_call call, void *context);

#endif
