#ifndef POOLRAD_RECOVERED_OVERLAY_U86_STINKING_CLOUD_1B11_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_STINKING_CLOUD_1B11_CPU_H

#include "poolrad/recovered/system_string_leaves_cpu.h"

typedef enum {
    PR_U86_1B11_OK = 0,
    PR_U86_1B11_ARGUMENT,
    PR_U86_1B11_CODE,
    PR_U86_1B11_HOST_STOP,
    PR_U86_1B11_TRANSFER,
    PR_U86_1B11_LIMIT
} pr_u86_1b11_status;

/* For each external call except raw StrLoad, receives the site and the
 * actual relocated far-call state. Return zero with the completed frame
 * for continuation, or nonzero to preserve the reached stop. */
typedef int (*pr_u86_1b11_host)(void *context, uint16_t site,
                               uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu);

/* Post-far-call entry, flat 1 MiB A20-off RAM, immutable loaded code and
 * literal, initial SP 0040h..FFFCh and non-wrapping reached SS frames.
 * Hosted callees own their effects and relocations. max_loopbacks limits
 * taken backward branches across the entire caller. */
pr_u86_1b11_status pr_u86_stinking_cloud_1b11_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, unsigned max_loopbacks,
    pr_u86_1b11_host host, void *context);

#endif
