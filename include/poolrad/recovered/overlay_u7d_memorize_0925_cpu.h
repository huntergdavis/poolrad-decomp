#ifndef POOLRAD_RECOVERED_OVERLAY_U7D_MEMORIZE_0925_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U7D_MEMORIZE_0925_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u7d_0925_cpu;

typedef enum {
    PR_U7D_0925_RETURNED = 0,
    PR_U7D_0925_ARGUMENT,
    PR_U7D_0925_CODE,
    PR_U7D_0925_HOST_STOP,
    PR_U7D_0925_TRANSFER,
    PR_U7D_0925_CALLEE_STOP,
    PR_U7D_0925_LIMIT
} pr_u7d_0925_status;

/* Called at the reached original far frame: 0993 -> +05F0 (rest
 * redraw, RETF 2), 09BA -> 0096:0048 (announcement, RETF 0Ah).
 * Zero resumes only at the expected CS:IP. Other outcomes leave the
 * reached CPU/RAM. Host mutations to live arguments and locals persist. */
typedef int (*pr_u7d_0925_host)(void *context, uint16_t site, uint8_t *ram,
                               size_t ram_size, pr_u7d_0925_cpu *cpu);

/* Private post-CALL U7D:0925. The far in/out flag pointer is at
 * SS:[SP+4]/[SP+6] (offset/segment), and the member is at [SP+8]/[SP+0Ah].
 * AL is the result of the pending-slot metadata scan. Exactly 1 MiB flat
 * A20-off RAM, initial SP 0040h..FFF4h, immutable loaded code and literal,
 * non-wrapping reached stack frames. CPU and context live outside RAM.
 * slot_limit counts visited slots and stops at +0945 before accessing the
 * next slot, after the live exit tests. Raw StrLoad composes directly.
 * Asynchronous interrupts, EGA and device behavior are outside this profile. */
pr_u7d_0925_status pr_u7d_memorize_0925_cpu(uint8_t *ram, size_t ram_size,
                                           pr_u7d_0925_cpu *cpu, size_t slot_limit,
                                           pr_u7d_0925_host host, void *context);

#endif
