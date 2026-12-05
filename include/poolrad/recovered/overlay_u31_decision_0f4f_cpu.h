#ifndef POOLRAD_RECOVERED_OVERLAY_U31_DECISION_0F4F_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U31_DECISION_0F4F_CPU_H

#include "poolrad/recovered/resident_00ba_helpless_0b73_cpu.h"

typedef enum {
    PR_U31_0F4F_RETURNED = 0,
    PR_U31_0F4F_ARGUMENT,
    PR_U31_0F4F_CODE,
    PR_U31_0F4F_STOP,
    PR_U31_0F4F_TRANSFER
} pr_u31_0f4f_status;

/* The host executes the reached +17E3 screen clear or +2686 Guard
 * closure. Return zero with the reached CPU state, or nonzero to stop. */
typedef int (*pr_u31_0f4f_host)(void *context, uint8_t *ram,
                               pr_res_2199_cpu *cpu);

/* Entry +0F4F, one far character pointer, RETF 4. Flat 1 MiB A20-off
 * RAM, immutable loaded code and nonwrapping stack at entry and after
 * callbacks. Initial SP 0030h..FFF8h. Far data operands must fit
 * within their segment. The lookup cap applies to each +2199 lookup.
 * The host and CPU objects must live outside guest RAM. */
pr_u31_0f4f_status pr_u31_decision_0f4f_cpu(
    uint8_t *ram, size_t size, pr_res_2199_cpu *cpu, unsigned lookup_cap,
    pr_u31_0f4f_host host, void *context);

#endif
