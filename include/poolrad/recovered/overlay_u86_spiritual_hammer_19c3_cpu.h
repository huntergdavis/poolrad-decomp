#ifndef POOLRAD_RECOVERED_OVERLAY_U86_SPIRITUAL_HAMMER_19C3_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_SPIRITUAL_HAMMER_19C3_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef pr_system_leaf_cpu pr_u86_19c3_cpu;

typedef enum {
    PR_U86_19C3_RETURNED = 0,
    PR_U86_19C3_ARGUMENT,
    PR_U86_19C3_CODE,
    PR_U86_19C3_HOST_STOP,
    PR_U86_19C3_TRANSFER,
    PR_U86_19C3_CALLEE_STOP
} pr_u86_19c3_status;

/* Called at the reached far frame. Site +19E9 enters shared +08C3
 * (RETF 0Eh); +1A00 enters the effect dispatcher stub with the live
 * target, nil secondary, mode 0 and effect index 17h (RETF 0Ch).
 * Supply reached effects and cleanup. Zero resumes only at the
 * expected CS:IP. Other outcomes preserve reached state. */
typedef int (*pr_u86_19c3_host)(void *context, uint16_t site, uint8_t *ram,
                               size_t ram_size, pr_u86_19c3_cpu *cpu);

/* U86:19C3 post-far-CALL CPU14, no arguments. Exactly 1 MiB flat
 * A20-off RAM. Entry SP is 001Ah..FFFCh, reached stack frames do not
 * wrap their segments, and code and literal are immutable. CPU and
 * host data storage are distinct from RAM. Composes raw +0B0B StrLoad.
 * The target pointer is read from live DS after +08C3 returns, segment
 * before offset. The host supplies both external effects. Native loader
 * and effect execution, interrupts and video are outside this profile. */
pr_u86_19c3_status pr_u86_spiritual_hammer_19c3_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_19c3_cpu *cpu,
    pr_u86_19c3_host host, void *context);

#endif
