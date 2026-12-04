#ifndef POOLRAD_RECOVERED_OVERLAY_U77_TRADE_1734_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U77_TRADE_1734_CPU_H

#include "poolrad/recovered/resident_00ba_character_0bb8_cpu.h"

typedef enum {
    PR_U77_1734_RETURNED = 0,
    PR_U77_1734_ARGUMENT,
    PR_U77_1734_CODE,
    PR_U77_1734_HOST_STOP,
    PR_U77_1734_TRANSFER,
    PR_U77_1734_CALLEE_STOP,
    PR_U77_1734_LIMIT
} pr_u77_1734_status;

/* Reached host entries after the original call frame is pushed:
 * 1747 -> 27D9 (prepare, RETF), 1763 -> 2C48 (recipient, RETF 0Ah),
 * 17A0 -> 1693 (overload notice, RETF 4), 17B3 -> 15F7 (append,
 * RETF 8), and 17C6 -> 1509 (remove, RETF 8). On zero the CPU resumes
 * only at the expected CS:IP. Other returns stop with reached state. */
typedef int (*pr_u77_1734_host)(void *context, uint16_t site, uint8_t *ram,
                                size_t ram_size, pr_res00ba_cpu *cpu);

/* U77:1734 post-CALL CPU14 and exactly 1 MiB flat A20-off RAM. Outer
 * SS:[SP+4]/[SP+6] is the item offset/segment; SS:[SP]/[SP+2] is the
 * return pair. Outer SP is in [0030h,FFF8h]. Code and the two CS literals
 * are immutable, and reached body frames and return pairs do not wrap
 * the 16-bit stack. The actual
 * SP on entry to +275B must be in [0080h,FFF8h], including after host
 * changes. The existing capacity budget applies to its internal
 * resident calls; resident_steps is the fresh budget for the final
 * resident +0BB8. CPU and context live outside RAM. All stops preserve
 * reached CPU/RAM, including completed append/remove effects. */
pr_u77_1734_status pr_u77_trade_1734_cpu(uint8_t *ram, size_t ram_size,
                                        pr_res00ba_cpu *cpu, size_t resident_steps,
                                        pr_u77_1734_host host, void *context);

#endif
