#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1AAA_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1AAA_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

/* Far host boundaries; argument bytes are the callee's RETF operand. */
typedef enum {
    PR_U38_1AAA_ZERO_TEST_23B7 = 0x23B7, /* resident 00BA:23B7, RETF 4 */
    PR_U38_1AAA_ROLL_0043 = 0x0043,      /* U9E entry 7 (body 0D63), RETF 8 */
    PR_U38_1AAA_STRLOAD_0B0B = 0x0B0B,   /* SYSTEM StrLoad, RETF 4 */
    PR_U38_1AAA_NOTIFY_0084 = 0x0084     /* U9E entry 20 (body 1656), RETF 14h */
} pr_u38_1aaa_target;

typedef enum {
    PR_U38_1AAA_OK = 0,
    PR_U38_1AAA_ARGUMENT,
    PR_U38_1AAA_CALL_ABORT,
    PR_U38_1AAA_TRANSFER
} pr_u38_1aaa_status;

typedef int (*pr_u38_1aaa_call)(void *context, pr_u38_1aaa_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_1aaa_status pr_u38_handler_1aaa(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1aaa_call call, void *context);

#endif
