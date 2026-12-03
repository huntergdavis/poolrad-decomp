#ifndef POOLRAD_RECOVERED_OVERLAY_U5E_EFFECT_39D2_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U5E_EFFECT_39D2_CPU_H

#include "poolrad/recovered/resident_00ba_target_reset_2637_cpu.h"

typedef enum {
    PR_U5E_39D2_RETURNED = 0,
    PR_U5E_39D2_ARGUMENT,
    PR_U5E_39D2_CODE,
    PR_U5E_39D2_HOST_STOP,
    PR_U5E_39D2_TRANSFER,
    PR_U5E_39D2_CALLEE_STOP
} pr_u5e_39d2_status;

typedef int (*pr_u5e_39d2_host)(void *context, uint16_t site,
                                uint8_t *ram, size_t size, pr_res_2637_cpu *cpu);

/* Enter at U5E +39D2 with the five original argument words. The actor
 * far pointer is at SP+0Ah. Ordinary return uses the live RETF 0Ah frame.
 * The host receives display at site +3A45 (resident +16EC, RETF 0Ch)
 * and attack at +3A6F (U5E +1884, RETF 12h). It returns zero after
 * applying effects and the actual return, or nonzero to stop there.
 * StrLoad +0B0B and target reset +2637 run as their existing raw models.
 * Each reached +2637 SP must be in 0004h..FFF8h after any host changes.
 * Flat 1 MiB A20-off RAM, immutable loaded code/literal and stack-
 * contained return pairs apply. Far pointer operands are physically
 * contiguous. Stops expose the reached CPU and RAM. */
pr_u5e_39d2_status pr_u5e_effect_39d2_cpu(
    uint8_t *ram, size_t size, pr_res_2637_cpu *cpu, pr_u5e_39d2_host host, void *context);

#endif
