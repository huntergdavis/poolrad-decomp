#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1CAD_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1CAD_H

#include "poolrad/recovered/overlay_u38_target_select_101d.h"

/* Far host boundaries; argument bytes are the callee's RETF operand. */
typedef enum {
    PR_U38_1CAD_NOTICE_0058 = 0x0058,    /* U38 +0058 via PUSH CS; CALL, RETF 0Ah */
    PR_U38_1CAD_ROLL_0043 = 0x0043,      /* U9E entry 7 (body 0D63), RETF 8 */
    PR_U38_1CAD_GETTER_005C = 0x005C,    /* U3C6 entry 12 (body 0BE7), RETF 4 */
    PR_U38_1CAD_GETTER_0061 = 0x0061,    /* U3C6 entry 13 (body 0C0F), RETF 4 */
    PR_U38_1CAD_STRLOAD_0B0B = 0x0B0B,   /* SYSTEM StrLoad, RETF 4 */
    PR_U38_1CAD_DISPLAY_16EC = 0x16EC,   /* resident 00BA:16EC, RETF 0Ch */
    PR_U38_1CAD_RES_19DE = 0x19DE,       /* resident 00BA:19DE, RETF 2 */
    PR_U38_1CAD_COMPARE_1A29 = 0x1A29,   /* resident 00BA:1A29, RETF 0Ch */
    PR_U38_1CAD_LOOKUP_2199 = 0x2199     /* resident 00BA:2199, RETF 0Ah */
} pr_u38_1cad_target;

typedef enum {
    PR_U38_1CAD_OK = 0,
    PR_U38_1CAD_ARGUMENT,
    PR_U38_1CAD_CALL_ABORT,
    PR_U38_1CAD_TRANSFER
} pr_u38_1cad_status;

typedef int (*pr_u38_1cad_call)(void *context, pr_u38_1cad_target target,
                                uint8_t *ram, size_t ram_size,
                                pr_u38_101d_cpu *cpu);

pr_u38_1cad_status pr_u38_handler_1cad(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1cad_call call, void *context);

#endif
