#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_23EC_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_23EC_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_23EC_PARSE_2199 = 0x2199,
    PR_U38_23EC_FMT_0052 = 0x0052,
    PR_U38_23EC_ROLL_0048 = 0x0048,
    PR_U38_23EC_STRLOAD_0B0B = 0x0B0B,
    PR_U38_23EC_DISPLAY_16EC = 0x16EC
} pr_u38_23ec_target;

typedef enum {
    PR_U38_23EC_OK = 0,
    PR_U38_23EC_ARGUMENT,
    PR_U38_23EC_CALL_ABORT,
    PR_U38_23EC_TRANSFER
} pr_u38_23ec_status;

typedef int (*pr_u38_23ec_call)(void *context, pr_u38_23ec_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_23ec_status pr_u38_handler_23ec(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_23ec_call call, void *context);

#endif
