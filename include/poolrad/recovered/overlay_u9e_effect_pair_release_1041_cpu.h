#ifndef POOLRAD_RECOVERED_OVERLAY_U9E_EFFECT_PAIR_RELEASE_1041_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U9E_EFFECT_PAIR_RELEASE_1041_CPU_H

#include "poolrad/recovered/overlay_u9e_list_release_0026_cpu.h"

typedef enum {
    PR_U9E_1041_RETURNED = 0,
    PR_U9E_1041_ARGUMENT,
    PR_U9E_1041_CODE,
    PR_U9E_1041_FRAME,
    PR_U9E_1041_CALLEE,
    PR_U9E_1041_PENDING,
    PR_U9E_1041_TRANSFER,
    PR_U9E_1041_LIMIT
} pr_u9e_1041_status;

/* Loaded U009E:1041, flat A20-off RAM, far frame with one member pointer.
 * max_calls bounds reached +0026 calls, including extra iterations from
 * live aliases. Each call has its own inherited list and heap budgets.
 * All reached far frames must be nonwrapping. PENDING retains the nested
 * handler frame before dispatch. Other stops retain the reached state.
 * On a reached +0026 call, optional release_diagnostic receives its state.
 * CPU, limits and diagnostic storage must be separate from RAM and each other.
 */
pr_u9e_1041_status pr_u9e_effect_pair_release_1041_cpu(
    uint8_t *ram, size_t size, pr_u9e_0026_cpu *cpu,
    const pr_u9e_0026_limits *limits, unsigned max_calls,
    pr_u9e_0026_diagnostic *release_diagnostic);

#endif
