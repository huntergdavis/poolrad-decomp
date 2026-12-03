#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1399_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_1399_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"

typedef enum {
    PR_U38_1399_WINDOW_16EC,
    PR_U38_1399_MESSAGE_0058
} pr_u38_1399_target;

typedef struct {
    unsigned heap_steps;
    size_t links;
    void *context;
    /* Entered with the original far-call frame. Return zero after
     * applying callee effects, RETF and argument cleanup. */
    int (*call)(void *context, pr_u38_1399_target target,
                uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);
} pr_u38_1399_io;

typedef enum {
    PR_U38_1399_RETURNED = 0,
    PR_U38_1399_ARGUMENT,
    PR_U38_1399_CALLEE_STOP,
    PR_U38_1399_TRANSFER
} pr_u38_1399_status;

/* Enter at IP 1399 with the far return address and five argument words
 * stacked. Uses flat A20-off RAM and immutable relocated code, including
 * the two Pascal literals in the loaded overlay. The +001F frame and
 * budget contract applies. Missing/failing calls and changed return
 * addresses preserve the reached CPU and RAM. */
pr_u38_1399_status pr_u38_handler_1399_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1399_io *io);

typedef struct {
    unsigned heap_steps;
    size_t links;
    void *context;
    /* Entered at relocated U9E stub :008E with the original call frame.
     * Return zero after applying the probe, RETF 6 and its cleanup. */
    int (*probe)(void *context, uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);
} pr_u38_19d9_io;

/* Enter at IP 19D9 after a far call with five argument words. The outer
 * IP/CS pair must fit within SS:0000..FFFF (SP <= FFFC at RETF, after
 * POP BP). On the zero-probe path, a balanced probe return places the
 * +001F entry SP at (outer entry SP - 12h) modulo 64 KiB. The inherited
 * +001F SP range [0040h,FFF2h], frame bounds and budgets apply to its
 * actual entry frame, including after host changes to the stack.
 * Uses flat A20-off RAM and immutable relocated code. Stops and
 * unexpected returns preserve the reached CPU and RAM. */
pr_u38_1399_status pr_u38_handler_19d9_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_19d9_io *io);

#endif
