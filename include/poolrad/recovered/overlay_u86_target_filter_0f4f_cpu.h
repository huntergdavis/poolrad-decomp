#ifndef POOLRAD_RECOVERED_OVERLAY_U86_TARGET_FILTER_0F4F_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U86_TARGET_FILTER_0F4F_CPU_H

#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

typedef pr_system_0b25_cpu pr_u86_0f4f_cpu;

typedef enum {
    PR_U86_0F4F_RETURNED = 0,
    PR_U86_0F4F_ARGUMENT,
    PR_U86_0F4F_CODE,
    PR_U86_0F4F_HOST_STOP,
    PR_U86_0F4F_TRANSFER,
    PR_U86_0F4F_CALLEE_STOP,
    PR_U86_0F4F_FRAME,
    PR_U86_0F4F_LIMIT
} pr_u86_0f4f_status;

typedef enum {
    PR_U86_0F4F_PREDICATE,
    PR_U86_0F4F_WORKER
} pr_u86_0f4f_boundary;

/* Supply original far-return cleanup at :2433 and +08C3. */
typedef int (*pr_u86_0f4f_host)(void *context, pr_u86_0f4f_boundary boundary,
                                uint8_t *ram, size_t size, pr_u86_0f4f_cpu *cpu);

/* Post-far-CALL CPU14, with a source far pointer and selector word on the
 * stack. Flat A20-off RAM, immutable code, initial SP 0040h..FFF6h.
 * Predicate entry needs SP >= 10 before argument pushes. Worker entry
 * needs SP >= 18 and BP >= 41. Outer return needs BP <= FFFAh.
 * Stop at +0F82 before processing a slot beyond max_targets. */
pr_u86_0f4f_status pr_u86_target_filter_0f4f_cpu(
    uint8_t *ram, size_t size, pr_u86_0f4f_cpu *cpu, unsigned max_targets,
    pr_u86_0f4f_host host, void *context);

#endif
