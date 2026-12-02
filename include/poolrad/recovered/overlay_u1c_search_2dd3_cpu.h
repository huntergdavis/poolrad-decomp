#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_SEARCH_2DD3_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_SEARCH_2DD3_CPU_H

#include "poolrad/recovered/overlay_u1c_run_3171_cpu.h"

#define PR_U1C_2DD3_RAM_SIZE (1u << 20)

typedef enum {
    PR_U1C_2DD3_RUN_SCRIPT,
    PR_U1C_2DD3_SEARCH_MENU,
    PR_U1C_2DD3_LOAD_ROUTE,
    PR_U1C_2DD3_REFRESH_VIEW
} pr_u1c_2dd3_target;

typedef struct {
    uint16_t menu_cs; /* loaded selector for original stub 0075:0025 */
    uint16_t load_cs; /* loaded selector for original resident 00BA:27D9 */
    uint16_t view_cs; /* loaded selector for original stub 03CA:0025 */
    void *context;
    /* Entered at the target with a far return frame in shared RAM. Return
     * zero after applying callee effects, including the RETF and any stack
     * cleanup. A nonzero result stops at the state supplied by the callee. */
    int (*call)(void *context, pr_u1c_2dd3_target target,
                uint8_t *ram, size_t ram_size, pr_u1c_3171_cpu *cpu);
} pr_u1c_2dd3_io;

typedef enum {
    PR_U1C_2DD3_RETURNED = 0,
    PR_U1C_2DD3_ARGUMENT,
    PR_U1C_2DD3_CALLEE_STOP,
    PR_U1C_2DD3_TRANSFER
} pr_u1c_2dd3_status;

/* Enter at IP 2DD3 with IP/CS already stacked. All addressing uses one
 * 1 MiB A20-off RAM image. The code span is assumed immutable. A missing
 * callback stops at the first callee entry. A callback returning to a
 * different CS:IP leaves the CPU at that transfer. */
pr_u1c_2dd3_status pr_u1c_search_2dd3_cpu(
    uint8_t *ram, size_t ram_size, pr_u1c_3171_cpu *cpu,
    const pr_u1c_2dd3_io *io);

#endif
