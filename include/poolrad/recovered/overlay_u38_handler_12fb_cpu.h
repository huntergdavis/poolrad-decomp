#ifndef POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_12FB_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U38_HANDLER_12FB_CPU_H

#include "poolrad/recovered/overlay_u38_gated_append_001f_cpu.h"

typedef enum {
    PR_U38_12FB_U9E_175D,
    PR_U38_12FB_RES_234A
} pr_u38_12fb_target;

typedef struct {
    unsigned heap_steps;
    size_t links;
    void *context;
    /* The host receives the original far-call frame. Return zero after
     * applying the callee effects, return address and argument cleanup. */
    int (*call)(void *context, pr_u38_12fb_target target,
                uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu);
} pr_u38_12fb_io;

typedef enum {
    PR_U38_12FB_RETURNED = 0,
    PR_U38_12FB_ARGUMENT,
    PR_U38_12FB_CALLEE_STOP,
    PR_U38_12FB_TRANSFER
} pr_u38_12fb_status;

/* Enter at U38:12FB after the far call with five argument words stacked.
 * The +001F model's flat RAM, immutable relocated code and nonwrapping
 * callee-frame contract apply. A missing/failing host call or an altered
 * callee return leaves CPU and RAM at that boundary. */
pr_u38_12fb_status pr_u38_handler_12fb_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_12fb_io *io);

/* U38:14EB has the same frame, callbacks and statuses. Its gated append
 * passes key 3Eh and payload 003Ch. Enter at IP 14EB. */
pr_u38_12fb_status pr_u38_handler_14eb_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_12fb_io *io);

#endif
