#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1A4C_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1A4C_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

/* Far host boundaries reached through unit 9Eh's stub paragraph (00B0h). */
typedef enum {
    PR_U38_1A4C_ROLL_004D = 0x004D,  /* U9E entry 9: roll(count, range), 4 arg bytes */
    PR_U38_1A4C_APPLY_007F = 0x007F  /* U9E entry 19 (OVL_009E_1344), 10 arg bytes */
} pr_u38_1a4c_target;

typedef enum {
    PR_U38_1A4C_OK = 0,
    PR_U38_1A4C_ARGUMENT,
    PR_U38_1A4C_CALL_ABORT,
    PR_U38_1A4C_TRANSFER
} pr_u38_1a4c_status;

typedef int (*pr_u38_1a4c_call)(void *context, pr_u38_1a4c_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_1a4c_status pr_u38_handler_1a4c(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1a4c_call call, void *context);

#endif
