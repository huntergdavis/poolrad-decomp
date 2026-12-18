#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_07E0_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_07E0_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

typedef enum {
    PR_U38_07E0_GETMEM_023F = 0x023F,
    PR_U38_07E0_FILLCHAR_16A8 = 0x16A8,
    PR_U38_07E0_REMOVE_1509 = 0x1509,
    PR_U38_07E0_INSERT_15F7 = 0x15F7,
    PR_U38_07E0_FREEMEM_0254 = 0x0254,
    PR_U38_07E0_STRLOAD_0B0B = 0x0B0B,
    PR_U38_07E0_DISPLAY_16EC = 0x16EC,
    PR_U38_07E0_RECALC_0BB8 = 0x0BB8
} pr_u38_07e0_target;

typedef enum {
    PR_U38_07E0_OK = 0,
    PR_U38_07E0_ARGUMENT,
    PR_U38_07E0_CALL_ABORT,
    PR_U38_07E0_TRANSFER
} pr_u38_07e0_status;

/* The host applies each callee's effects and complete far return, including
 * argument cleanup. The model checks the returned CS:IP, never callee effects. */
typedef int (*pr_u38_07e0_call)(void *context, pr_u38_07e0_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_07e0_status pr_u38_handler_07e0(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_07e0_call call, void *context);

#endif
