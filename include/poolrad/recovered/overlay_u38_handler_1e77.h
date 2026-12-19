#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1E77_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1E77_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

/* Far host boundaries; argument bytes are the callee's RETF operand. */
typedef enum {
    PR_U38_1E77_DISPATCH_0025 = 0x0025,  /* U9E entry 1 (body 0000), RETF 0Ch */
    PR_U38_1E77_LINE_0039 = 0x0039,      /* U3C2 entry 5 (body 0422), RETF 14h */
    PR_U38_1E77_ROLL_0043 = 0x0043,      /* U9E entry 7 (body 0D63), RETF 8 */
    PR_U38_1E77_GATE_0048 = 0x0048,      /* U5E entry 8 (body 1085), RETF 8 */
    PR_U38_1E77_GETTER_005C = 0x005C,    /* U3C6 entry 12 (body 0BE7), RETF 4 */
    PR_U38_1E77_GETTER_0061 = 0x0061,    /* U3C6 entry 13 (body 0C0F), RETF 4 */
    PR_U38_1E77_NOTIFY_0084 = 0x0084,    /* U9E entry 20 (body 1656), RETF 14h */
    PR_U38_1E77_STRLOAD_0B0B = 0x0B0B,   /* SYSTEM StrLoad, RETF 4 */
    PR_U38_1E77_DISPLAY_16EC = 0x16EC,   /* resident 00BA:16EC, RETF 0Ch */
    PR_U38_1E77_RES_19DE = 0x19DE,       /* resident 00BA:19DE, RETF 2 */
    PR_U38_1E77_COMPARE_1A29 = 0x1A29,   /* resident 00BA:1A29, RETF 0Ch */
    PR_U38_1E77_LOOKUP_2199 = 0x2199     /* resident 00BA:2199, RETF 0Ah */
} pr_u38_1e77_target;

typedef enum {
    PR_U38_1E77_OK = 0,
    PR_U38_1E77_ARGUMENT,
    PR_U38_1E77_CALL_ABORT,
    PR_U38_1E77_TRANSFER
} pr_u38_1e77_status;

typedef int (*pr_u38_1e77_call)(void *context, pr_u38_1e77_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_1e77_status pr_u38_handler_1e77(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1e77_call call, void *context);

#endif
