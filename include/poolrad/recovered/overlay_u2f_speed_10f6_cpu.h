#ifndef POOLRAD_RECOVERED_OVERLAY_U2F_SPEED_10F6_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U2F_SPEED_10F6_CPU_H

#include "poolrad/recovered/system_runtime_leaves_cpu.h"

typedef enum {
    PR_U2F_SPEED_RETURNED = 0,
    PR_U2F_SPEED_ARGUMENT,
    PR_U2F_SPEED_CODE,
    PR_U2F_SPEED_CALLEE_STOP,
    PR_U2F_SPEED_TRANSFER,
    PR_U2F_SPEED_LIMIT
} pr_u2f_speed_status;

typedef int (*pr_u2f_speed_pick)(void *context, uint8_t *ram, size_t size,
                                 pr_system_leaf_cpu *cpu);

typedef struct {
    size_t menu_visits;
    pr_u2f_speed_pick pick;
    void *context;
} pr_u2f_speed_io;

/* Enter +10F6 after PUSH CS / CALL with no arguments. Use flat 1 MiB
 * A20-off RAM, immutable loaded code and literals, and stack-contained
 * return pairs. The picker receives the relocated U3B0 :002A entry
 * frame. Return zero after applying effects, result AL, and RETF 16h.
 * The picker may relocate the frame. Missing/refusing pickers and
 * unexpected return addresses preserve reached state. The menu limit
 * stops at +1114 after set membership authorizes another menu visit. */
pr_u2f_speed_status pr_u2f_speed_10f6_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u2f_speed_io *io);

#endif
